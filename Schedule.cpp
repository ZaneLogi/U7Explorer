#include "StdAfx.h"
#include "Schedule.h"
#include "Character.h"

const char* CScheduleFile::Name[] = 
{
	"COMBAT", "HORIZ_PACE", "VERT_PACE", "TALK", "DANCE", "EAT", "FARM", "TEND_SHOP",
	"MINER", "HOUND", "STAND", "LOITER", "WANDER", "BLACKSMITH", "SLEEP", "WAIT",
	"SIT", "GRAZE", "BAKE", "SEW", "SHY", "LAB", "THIEF", "WAITER", "SEPCIAL",
	"KID_GAMES", "EAT_AT_INN", "DUAL", "PREACH", "PATROL", "DESK_WORK", "FOLLOW_AVATAR",
};

//
// class CScheduleFile
//
CScheduleFile::CScheduleFile() : m_pData(NULL)
{
}

CScheduleFile::~CScheduleFile()
{
	if ( m_pData )
		delete m_pData;
}

bool CScheduleFile::Load()
{
	ifstream ifs( ".\\STATIC\\SCHEDULE.DAT", ios_base::in|ios_base::binary );
	if ( !ifs.is_open() )
		return false;

	ifs.seekg( 0, ios_base::end );
	DWORD fsize = ifs.tellg();

	ifs.seekg(0);

	m_pData = new BYTE[fsize];
	if ( !m_pData )
		throw runtime_error("Out of memory!!!");

	ifs.read( (char*)m_pData, fsize );
	ifs.close();

	m_dwCount = *(DWORD*)m_pData;
	m_pOffsets = (WORD*)(m_pData + sizeof(m_dwCount));

	m_pSchedule = (SCHEDULE*)(m_pData + sizeof(m_dwCount) + m_dwCount * sizeof(WORD));

#if 0
	// debug
	for ( DWORD dw = 0; dw < m_dwCount-1; dw++ ) {
		TRACE( "%3d: %08X %3d - %3d, ", dw,
			(PBYTE)&m_pSchedule[m_pOffsets[dw]]-m_pData,
			m_pOffsets[dw],	m_pOffsets[dw+1]-1 );
		for ( WORD w = m_pOffsets[dw]; w < m_pOffsets[dw+1]; w++ ) {
			TRACE( "(%d %s R%d X%d Y%d) ", m_pSchedule[w].time, CScheduleFile::Name[m_pSchedule[w].activity],
				m_pSchedule[w].region, m_pSchedule[w].x, m_pSchedule[w].y );
		}
		TRACE( "\n" );
	}
#endif

	return true;
}

const SCHEDULE* CScheduleFile::GetSchedule( int npcId, int hour3 )
{
	if ( npcId == 0 )
		return NULL; // the avatar has no schedule

	npcId--; // start from npcId == 1
	if ( (DWORD)npcId >= m_dwCount )
		return NULL;

	// hour3 (0,1,2,3,4,5,6,7 = 0 AM, 3 AM, 6 AM, 9 AM, 0 PM, 3 PM, 6 PM, 9 PM)
	ASSERT( m_pOffsets[npcId+1] - m_pOffsets[npcId] >= 1 || npcId == 68 || npcId == 138 || npcId == 147 );
	ASSERT( 0 <= hour3 && hour3 <= 7 );
	for ( WORD w = m_pOffsets[npcId]; w < m_pOffsets[npcId+1]; w++ ) {
		if ( m_pSchedule[w].time == hour3 )
			return &m_pSchedule[w];
	}
    return NULL;
}

const SCHEDULE* CScheduleFile::FindSchedule( int npcId, int hour3 )
{
	// hour3:		0=midnight, 1=3am, etc.
	const SCHEDULE* p = NULL;
	for ( int i = 0; i < 8; i++ ) {
		if ( p = GetSchedule(npcId,hour3) )
			break;
		hour3 = ((hour3-1)+8)%8;
	}

	return p;
}

//
// class CSchedule
//
CSchedule::~CSchedule(void)
{
}

//
// class CNullSchedule
//
CAction* CNullSchedule::GetAction(CPlayerCharacter& chr)
{
	return new CNullAction;
}

void CNullSchedule::OnDormant()
{
}

void CNullSchedule::NextSchedule(int newtype)
{
}

//
// class CWaitSchedule
//

CAction* CWaitSchedule::GetAction(CPlayerCharacter& chr)
{
	return NULL;
}

//
// class CLoiterSchedule
//
CAction* CLoiterSchedule::GetAction(CPlayerCharacter& chr)
{
    TILE3D from;
	chr.GetTestingPosition(from);
	TILE3D to(from);
	to.x = OFFSET_TILE(from.x,((rand()%11)-5)); // -5 ~ +5
    to.y = OFFSET_TILE(from.y,((rand()%11)-5));
#ifndef _DEBUG
	CPathWalkingAction* pAction = new CPathWalkingAction( chr, from, to );
	return pAction;
#else
#pragma message( "@@@ No Path Finding in debug mode!!!" )
	return NULL;
#endif
}
