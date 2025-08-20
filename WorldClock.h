#pragma once

#include "TimeSensitive.h"

//
// Time passes 10 times faster in game than in real-life, so
// 6 seconds in real life = 1 min in game life
// every 240ms, increase m_wTicks by 1
//
class CWorldClock : public CTimeSensitive
{
private:
	int		m_nHours;		// Time (0-23).
	int		m_nMinutes;		// Time (0-59).
	WORD	m_wDays;		// Keep track of days played.
	WORD	m_wTicks;

public:
	CWorldClock(void);
	~CWorldClock(void);

	bool Load();

	virtual void HandleEvent( DWORD dwCurTime, DWORD_PTR dwContext );

	int Hour() const   { return m_nHours; }
	int Minute() const { return m_nMinutes; }
	int Day() const    { return m_wDays; }

	const char* Time()
	{
		static char time[8];
		sprintf( time, "%2d:%2d", m_nHours, m_nMinutes );
		return time;
	}
};
