#include "StdAfx.h"
#include "WorldClock.h"
#include "WorldMap.h"

CWorldClock::CWorldClock(void) : m_nHours(0), m_nMinutes(0), m_wDays(0), m_wTicks(0)
{
}

CWorldClock::~CWorldClock(void)
{
}

bool CWorldClock::Load()
{
    ifstream ifs( ".\\GAMEDAT\\GAMETIMM.DAT", ios_base::in | ios_base::binary );

	if ( !ifs.is_open() ) {
		AfxMessageBox( _T("Couldn't open source file .\\GAMEDAT\\GAMETIMM.DAT") );
		return false;
	}

	ifs.read( (char*)&m_wTicks, sizeof(m_wTicks) );
	ifs.read( (char*)&m_wDays, sizeof(m_wDays) );

	m_nHours = m_wTicks/25/60;
	m_nMinutes = (m_wTicks/25)%60;

	return true;
}

void CWorldClock::HandleEvent( DWORD dwCurTime, DWORD_PTR dwContext )
{
	m_wTicks++;
	// 1 day  = 24 hrs * 60 mins/hr * 25 ticks/min = 36000 (8CA0h)
	// 1 min  = 25 ticks
	// 1 tick = 240ms
	if ( m_wTicks >= 36000 ) {
		m_wDays++;
		m_wTicks -= 36000;
	}

	m_nHours = m_wTicks/25/60;
	m_nMinutes = (m_wTicks/25)%60;

	if ( (m_nHours%3) == 0 && m_nMinutes == 0 && m_wTicks == 0 )
	{
		// Update NPC schedules.
		for ( int i = 1; i < 256; i++ ) {
			WorldMap().UpdateNpcSchedule(m_nHours/3);
		}
	}

    dwCurTime += 240;
	TimeQueue().Add( dwCurTime, this, dwContext );
}