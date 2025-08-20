#include "StdAfx.h"
#include "Character.h"
#include "WorldClock.h"
#include "WorldMap.h"

//	Actor frame to substitute when a frame is empty (as some are):
static BYTE g_VisibleFrames[16] =
{
	CCharacter::standing,			// Standing.
	CCharacter::standing,			// Steps.
	CCharacter::standing,
	CCharacter::standing,			// Ready.
	CCharacter::raise2_frame,		// 1-handed strikes => 2-handed.
	CCharacter::reach2_frame,
	CCharacter::strike2_frame,
	CCharacter::raise1_frame,		// 2-handed => 1-handed.
	CCharacter::reach1_frame,
	CCharacter::strike1_frame,
	CCharacter::standing,			// When you can't sit...
	CCharacter::kneel_frame,		// When you can't bow.
	CCharacter::bow_frame,			// When you can't kneel.
	CCharacter::standing,			// Can't lie.
	CCharacter::strike2_frame,		// Can't raise hands.
	CCharacter::strike2_frame,
};

inline int IsAttackingFrame(int i)
{
	return i == 6 || i == 9;
}

inline int GetDirectionFromFrame(int i)
{
	// i&16, 0, 16, 32, 48 => 0, 16, 0, 16
	// (i&16)/8 => 0, 2, 0, 2
	// i&32, 0, 16, 32, 48 => 0, 0, 32, 32
	// (i&32)/32 => 0, 0, 1, 1
	// (((i&16)/8) - ((i&32)/32)) => 0, 2, -1, 1
	// +4 => 4, 6, 3, 5
	// %4 => 0, 2, 3, 1 => north, south, west, east
	return ((((i&16)/8) - ((i&32)/32)) + 4)%4;
}

static CFramesSequence NpcFrames[4] = {
	CFramesSequence(  0,  1,  0,  2,  0, -1 ), // north 0
	CFramesSequence( 48, 49, 48, 50, 48, -1 ), // east  1
	CFramesSequence( 16, 17, 16, 18, 16, -1 ), // south 2
	CFramesSequence( 32, 33, 32, 34, 32, -1 ), // west  3
};

static CFramesSequence AvatarFrames[4] = {
    CFramesSequence(  0,  1,  2, -1 ),
	CFramesSequence( 48, 49, 50, -1 ),
	CFramesSequence( 16, 17, 18, -1 ),
	CFramesSequence( 32, 33, 34, -1 ),
};

//
// class CCharacter
//
CCharacter::CCharacter( SHAPEID sid, BYTE xchunk, BYTE ychunk, BYTE xtile, BYTE ytile, BYTE lift, DWORD dwClassType )
	: CContainerComponent( sid, xchunk, ychunk, xtile, ytile, lift, dwClassType|CT_CHARACTER )
{
}

CCharacter::~CCharacter(void)
{
}

//
// class CNonPlayerCharacter
//
CNonPlayerCharacter::CNonPlayerCharacter( SHAPEID sid, BYTE xchunk, BYTE ychunk, BYTE xtile, BYTE ytile, BYTE lift, DWORD dwClassType )
	: CCharacter( sid, xchunk, ychunk, xtile, ytile, lift, dwClassType|CT_NONPLAYER )
{
}

CNonPlayerCharacter::~CNonPlayerCharacter(void)
{
}

void CNonPlayerCharacter::HandleEvent( DWORD dwCurTime, DWORD_PTR dwContext )
{

}

void CNonPlayerCharacter::Paint( int ox, int oy, ImageBuffer* pib, RECT* prcClip, bool bDependent )
{
	CCharacter::Paint( ox, oy, pib, prcClip, bDependent );
}

//
// class CPlayerCharacter
//
CPlayerCharacter::CPlayerCharacter( WORD id, int nPartyId, const NPCDAT* pData, SHAPEID sid, BYTE xchunk, BYTE ychunk, BYTE xtile, BYTE ytile, BYTE lift )
	: CNonPlayerCharacter( sid, xchunk, ychunk, xtile, ytile, lift, CT_PLAYER ),
	  m_wId(id), m_nPartyId(nPartyId), m_Attrs(*pData), m_pSchedule(NULL), m_pAction(NULL), m_bDormant(true)
{
    m_pScheduleDat = ScheduleFile().FindSchedule( id, WorldClock().Hour() / 3 );

#pragma message( "@@@It's a nightmare when every npc requests a path finder in debug mode, even only one is slow." )
	if ( m_pScheduleDat ) {
		//m_pSchedule = new CNullSchedule; // for testing
		m_pSchedule = new CLoiterSchedule; // for testing
	}

	m_nCurFrameIndex = 0;
}

CPlayerCharacter::~CPlayerCharacter(void)
{
	if ( m_pSchedule )
		delete m_pSchedule;

	if ( m_pAction )
		delete m_pAction;
}

void CPlayerCharacter::SetAction( CAction* pNewAction )
{
	if ( m_pAction )
		delete m_pAction;
	m_pAction = pNewAction;
}

void CPlayerCharacter::SetDirection( DirectionType dir )
{
	ASSERT( dir >= DT_NORTH && dir <= DT_NORTHWEST );
	// 0: north
	// 1: east
	// 2: south
	// 3: west
	switch ( dir ) {
	case DT_NORTH: case DT_EAST: case DT_SOUTH: case DT_WEST:
		m_Attrs.direction = dir/2;
		break;
	case DT_NORTHWEST:
		{
			switch(m_Attrs.direction) {
			case 1: m_Attrs.direction = 0; break; // facing from east to north
			case 2: m_Attrs.direction = 3; break; // facing from south to west
			} // otherwise, keep it
		}
		break;
	case DT_NORTHEAST:
		{
			switch(m_Attrs.direction) {
			case 3: m_Attrs.direction = 0; break; // facing from west to north
			case 2: m_Attrs.direction = 1; break; // facing from south to east
			}
		}
		break;
	case DT_SOUTHEAST:
		{
			switch(m_Attrs.direction) {
			case 3: m_Attrs.direction = 2; break; // facing from west to south						}
			case 0: m_Attrs.direction = 1; break; // facing from north to east
			}
		}
		break;
	case DT_SOUTHWEST:
		{
			switch(m_Attrs.direction) {
			case 1: m_Attrs.direction = 2; break; // facing from east to south
			case 0: m_Attrs.direction = 3; break; // facing from north to west
			}
		}
		break;
	}
}

DirectionType CPlayerCharacter::GetDirection()
{
	return (DirectionType)(m_Attrs.direction * 2);
}

CFramesSequence& CPlayerCharacter::GetFramesSequence()
{
	if ( m_wId == 0 ) // avatar
		return AvatarFrames[m_Attrs.direction];
	else
		return NpcFrames[m_Attrs.direction];
}

void CPlayerCharacter::NextFrame()
{
	CFramesSequence& seq = GetFramesSequence();
	m_nCurFrameIndex = seq.GetNextIndex(m_nCurFrameIndex);
	int nFrame = seq[m_nCurFrameIndex];
	SetShapeFrame(nFrame);
}

void CPlayerCharacter::StopFrame()
{
    CFramesSequence& seq = GetFramesSequence();
	int nFrame = seq.GetRestingFrame();
	SetShapeFrame(nFrame);
	m_nCurFrameIndex = 0;
}

void CPlayerCharacter::SetSchedule( CSchedule* pNewSchedule )
{

}

void CPlayerCharacter::UpdateSchedule( const SCHEDULE& schedule )
{
	m_pScheduleDat = &schedule;

	m_Attrs.schedule_type  = schedule.activity;
	m_Attrs.schedule_loc_x = (schedule.region%c_num_schunks)*c_tiles_per_schunk + schedule.x;
	m_Attrs.schedule_loc_y = (schedule.region/c_num_schunks)*c_tiles_per_schunk + schedule.y;

	if ( !IsInViewArea() ) {
#pragma message( "@@@ should implement drop to the tile!!!" )
		MoveTo( m_Attrs.schedule_loc_x, m_Attrs.schedule_loc_y, 0 );
	}
}

void CPlayerCharacter::HandleEvent( DWORD dwCurTime, DWORD_PTR dwContext )
{
	// When I have no action, I do the next action if I have a schedule,
	//   otherwise, set me to be dormant.
	// When I am doing an action, let the action handle the event,
	//   then add me to the time queue when the action return a delay,
	//   ie. the action need more processing.
	//   otherwise, set the action to null and do the next one dependent on the schedule if existed.
	if ( !m_pAction ) { // nothing to do
		if ( m_pSchedule ) { // what is the next of the schedule
			SetAction( m_pSchedule->GetAction(*this) );
			m_nCurFrameIndex = 0;
			TimeQueue().Add( dwCurTime + 1000, this, dwContext );
		}
		else { // to be dormant
			m_bDormant = true;
		}
	}
	else { // do what we should
		int delay = m_pAction->HandleEvent(*this);
		if ( delay ) // keep going with the same action
			TimeQueue().Add( dwCurTime + delay, this, dwContext );
		else {
            SetAction(NULL);
			StopFrame();
			if ( m_pSchedule ) {
				if ( m_bDormant ) {
					m_pSchedule->OnDormant();
				}
				else {
					SetAction( m_pSchedule->GetAction(*this) );
					TimeQueue().Add( dwCurTime + 1000, this, dwContext );
				}
			}
			else {
				m_bDormant = true;
			}
		}
	}
}

void CPlayerCharacter::Paint( int ox, int oy, ImageBuffer* pib, RECT* prcClip, bool bDependent )
{
	CCharacter::Paint( ox, oy, pib, prcClip, bDependent );
	if ( m_bDormant && m_pSchedule && m_nPartyId < 0 ) {
		// when I am dormant, I have a schedule and I am not in the party,
		// add me to the time queue to hadle event after 500ms
		m_bDormant = false;
		TimeQueue().Remove(this);
        DWORD dwTime = timeGetTime();
		TimeQueue().Add( dwTime + 500, this, NULL );
	}
}
