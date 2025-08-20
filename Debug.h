#pragma once

#include <tchar.h>
#include <string>
#include <map>

#define DEBUG_MESSAGE        0x01
#define DEBUG_MINOR_ERROR    0x02
#define DEBUG_MAJOR_ERROR    0x04
#define DEBUG_CRITICAL_ERROR 0x08
#define DEBUG_MISC1          0x10
#define DEBUG_MISC2          0x20
#define DEBUG_MISC3          0x40
#define DEBUG_MISC4          0x80
#define DEBUG_ALL_ERROR      0xFF

extern std::map<string,pair<bool,int> > DEBUG_MODULE_SETTINGS;

#define DEBUG_MODULE_INIT(name,bEnable,nLevel) \
class __DebugModule##name \
{ \
public: \
	__DebugModule##name() { DEBUG_MODULE_SETTINGS[__FILE__] = make_pair(bEnable,nLevel); } \
} __DebugModule##nameInstance;

#define DEBUG_MODULE_ENABLE(bEnable) DEBUG_MODULE_SETTINGS[__FILE__].first = bEnable
#define DEBUG_MODULE_LEVEL(nLevel)   DEBUG_MODULE_SETTINGS[__FILE__].second = nLevel


struct IDebug
{
	virtual ~IDebug() {}
	virtual void Trace( int nErrLvl, LPCTSTR pModuleName, int nLineNumber, LPCTSTR lpszFormat, ... ) = 0;
};

extern IDebug* UltimaDebug;

class CDebug : public IDebug
{
	std::basic_string<TCHAR> m_strMyPath;
public:
	static CDebug sm_Debug;

	CDebug(void);
	virtual ~CDebug(void);
	virtual void Trace( int nErrLvl, LPCTSTR pModuleName, int nLineNumber, LPCTSTR lpszFormat, ... );
};

inline IDebug& Debug()
{
	return *UltimaDebug;
}

inline void SetDebugSystem( IDebug* p )
{
	UltimaDebug = p;
}

