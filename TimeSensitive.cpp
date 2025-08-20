#include "StdAfx.h"
#include "TimeSensitive.h"

CTimeQueue CTimeQueue::sm_TimeQueue;

CTimeSensitive::CTimeSensitive(void)
{
}

CTimeSensitive::~CTimeSensitive(void)
{
}

// class CTimeQueue
void CTimeQueue::Clear()
{
	m_List.clear();
}

void CTimeQueue::Add( DWORD dwTime, CTimeSensitive* pts, DWORD_PTR dwContext )
{
    entry e = { dwTime, pts, dwContext };

	if ( m_List.size() == 0 )
        m_List.push_back(e);
	else
	{
		for ( list<entry>::iterator i = m_List.begin(); i != m_List.end(); ++i )
		{
			if ( dwTime < i->time ) {
				m_List.insert( i, e );
				return;
			}
		}
		m_List.push_back(e);
	}
}

void CTimeQueue::Remove( CTimeSensitive* pts )
{
	list< entry >::iterator i = m_List.begin();
	while ( i != m_List.end() ) {
		if ( i->handler == pts ) {
			m_List.erase(i);
			return;
		}
		++i;
	}
}

void CTimeQueue::Trigger( DWORD dwCurTime )
{
	list< entry >::iterator i = m_List.begin();
	while ( i != m_List.end() && i->time <= dwCurTime ) {
		entry e = *i;
        ++i;
		m_List.pop_front();
		e.handler->HandleEvent( dwCurTime, i->context );
	}
}
