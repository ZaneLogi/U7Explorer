#pragma once

#include "structs.h"
class CPlayerCharacter;
class CAction;

//
class CScheduleFile
{
	// the offsets array begins with NPC 1 (NPC 0, Avatar has no schedule) and has an
	// extra entry at the end (so there are <count> offsets)
	PBYTE		m_pData;
	DWORD		m_dwCount;
	PWORD		m_pOffsets;
	SCHEDULE*	m_pSchedule;

public:
	static const char* Name[];

	CScheduleFile();
	~CScheduleFile();

	bool Load();
	const SCHEDULE* GetSchedule( int npcId, int hour3 );
	const SCHEDULE* FindSchedule( int npcId, int hour3 ); // 0=midnight, 1=3am, etc.
};

//
class CSchedule
{
public:
	virtual ~CSchedule(void);

	virtual CAction* GetAction(CPlayerCharacter&) = 0;		// Npc calls this when it's done with its last task.
	virtual void OnDormant()           {}					// Npc calls this when it goes from being active to dormant.
	virtual void OnEnding(int newtype) {}					// Switching to another schedule.};
};

//
class CNullSchedule : public CSchedule
{
public:
	virtual CAction* GetAction(CPlayerCharacter&);
	virtual void OnDormant();
	virtual void NextSchedule(int newtype);
};

//
class CWaitSchedule : public CSchedule
{
public:
	virtual CAction* GetAction(CPlayerCharacter&);
};

//
class CLoiterSchedule : public CSchedule
{
public:
	virtual CAction* GetAction(CPlayerCharacter&);
};
