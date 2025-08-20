#pragma once

#include <list>
using namespace std;

class CTimeSensitive
{
public:
	CTimeSensitive(void);
	virtual ~CTimeSensitive(void);

	virtual void HandleEvent( DWORD dwCurTime, DWORD_PTR dwContext ) = 0;
};

class CTimeQueue
{
public:
	static CTimeQueue sm_TimeQueue;

private:
	struct entry{
		DWORD time;
		CTimeSensitive* handler;
		DWORD_PTR context;
	};

	list< entry > m_List;

public:
	CTimeQueue() {}
	~CTimeQueue(){}

	void Clear();
	void Add( DWORD dwTime, CTimeSensitive* pts, DWORD_PTR dwContext );
	void Remove( CTimeSensitive* pts );
	void Trigger( DWORD dwCurTime );

};

inline
CTimeQueue& TimeQueue()
{
	return CTimeQueue::sm_TimeQueue;
}
