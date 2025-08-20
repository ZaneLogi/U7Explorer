#pragma once

#include "TimeSensitive.h"
#include "MapComponent.h"
#include "Schedule.h"
#include "Action.h"

// A sequence of frames.  Frame 0 is the resting state.
class CFramesSequence : public vector<int>
{
public:
	CFramesSequence( int nFirst, ... )
	{
		int i = nFirst;
		va_list marker;
		va_start( marker, nFirst ); // Initialize variable arguments.
		while ( i != -1 ) {
			push_back(i);
			i = va_arg( marker, int);
		}
		va_end( marker ); // Reset variable arguments.
	}

	int GetRestingFrame() const
	{
		return at(0);
	}

	int GetNextIndex( int nCurIndex ) const
	{
		return (int)(nCurIndex%(size()-1))+1;
	}

	int GetPrevIndex( int nCurIndex ) const
	{
		nCurIndex--;
		if ( nCurIndex > 0 )
			return nCurIndex;
		else
			return (int)size() - 1;
	}

};

//
class CCharacter : public CContainerComponent, public CTimeSensitive
{
public:
	enum FRAMETYPE {
		// Frames 00-15. north
		// Frames 16-31 are the same, only south instead of north.
		// Frames 32-47. west, reflected north
		// Frames 48-63. east, reflected south
		standing			= 0,
		step_right_frame	= 1,
		step_left_frame		= 2,
		ready_frame			= 3,	// Ready to fight?
		raise1_frame		= 4,	// 1-handed strikes.
		reach1_frame		= 5,
		strike1_frame		= 6,
		raise2_frame		= 7,	// 2-handed strikes.
		reach2_frame		= 8,
		strike2_frame		= 9,
		sit_frame			= 10,
		bow_frame			= 11,
		kneel_frame			= 12,
		sleep_frame			= 13,
		up_frame			= 14,	// Both hands reach up.
		out_frame			= 15,	// Both hands reach out.
	};
protected:

public:
	CCharacter( SHAPEID sid, BYTE xchunk, BYTE ychunk, BYTE xtile, BYTE ytile, BYTE lift, DWORD dwClassType = CT_CHARACTER );
	virtual ~CCharacter(void);

	virtual void HandleEvent( DWORD dwCurTime, DWORD_PTR dwContext ) = 0;
};

//
// class CNonPlayerCharacter
// a class represents a character that cannot be manipulated by the users like monster...etc.
class CNonPlayerCharacter : public CCharacter
{
protected:
	const SCHEDULE*	m_pScheduleDat;

public:
	CNonPlayerCharacter( SHAPEID sid, BYTE xchunk, BYTE ychunk, BYTE xtile, BYTE ytile, BYTE lift, DWORD dwClassType = CT_NONPLAYER );
	virtual ~CNonPlayerCharacter();

	virtual void HandleEvent( DWORD dwCurTime, DWORD_PTR dwContext );
	virtual void Paint( int ox, int oy, ImageBuffer* pib, RECT* prcClip, bool bDependent );

	virtual const char* Name() const;
};

inline const char* CNonPlayerCharacter::Name() const
{
	return "UNKNOWN";
}

//
// class CPlayerCharacter
// a class represents a character that has chance to be manipulated by the user or to join the party. (from U7NBUF.DAT)
//
class CPlayerCharacter : public CNonPlayerCharacter
{
private:
	WORD		m_wId;
	int			m_nPartyId; // < 0 : not in party, >= 0 the order in party
	NPCDAT		m_Attrs;

	CSchedule*	m_pSchedule;
	CAction*	m_pAction;
	bool		m_bDormant;

    int			m_nCurFrameIndex;

public:
	CPlayerCharacter( WORD id, int nPartyId, const NPCDAT* pData, SHAPEID sid, BYTE xchunk, BYTE ychunk, BYTE xtile, BYTE ytile, BYTE lift );
	virtual ~CPlayerCharacter();

	void SetAction( CAction* pNewAction );

	void SetDirection( DirectionType dir );
	DirectionType GetDirection();

	CFramesSequence& GetFramesSequence();
	void NextFrame();
	void StopFrame();

	void SetSchedule( CSchedule* pNewSchedule );
	void UpdateSchedule( const SCHEDULE& schedule );

	virtual void HandleEvent( DWORD dwCurTime, DWORD_PTR dwContext );
	virtual void Paint( int ox, int oy, ImageBuffer* pib, RECT* prcClip, bool bDependent );

	virtual const char* Name() const;

	const NPCDAT& Attrs() const { return m_Attrs; }
	NPCDAT&       Attrs()       { return m_Attrs; }
	WORD          ID()    const { return m_wId;   }
};

inline const char* CPlayerCharacter::Name() const
{
	static char name[80];
	sprintf( name, "%s", m_Attrs.name );
	return name;
}

//
// class CParty
//
class CParty
{
	CPlayerCharacter*	m_apMember[8];
	int					m_nCount;
public:
	CParty() : m_nCount(0)
	{
		memset( m_apMember, 0, sizeof(m_apMember) );
	}

	void Add( CPlayerCharacter* pChr )
	{
		m_apMember[m_nCount++] = pChr;
		pChr->Attrs().inparty = 1;
		pChr->Attrs().schedule_type = ST_FOLLOW_AVATAR;
	}

	void Remove( CPlayerCharacter* pChr )
	{
		for ( int i = 0; i < m_nCount; i++ ) {
			if ( m_apMember[i] == pChr ) {
				pChr->Attrs().inparty = 0;
				pChr->Attrs().schedule_type = ST_WANDER;
				if ( i != m_nCount-1 )
					memcpy( &m_apMember[i], &m_apMember[i+1], (m_nCount-i-1)*sizeof(CPlayerCharacter*) );
				m_nCount--;
				m_apMember[m_nCount] = NULL;
				return;
			}
		}
	}

	CPlayerCharacter* Member(int index) { return m_apMember[index]; }
	int Count() { return m_nCount; }
};
