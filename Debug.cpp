#include "StdAfx.h"
#include "Debug.h"

// HOW TO USE:
// 1. stdafx.cpp modification to let the global variable DEBUG_MODULE_SETTINGS is the first one to initialize.
//    #include "debug.h"
//    std::map<string,bool> DEBUG_MODULE_SETTINGS;
// 2. (module).cpp modification to enable/disable the module debug message output
//    DEBUG_MODULE_INIT(WorldMap,true)
// 3. User-defined Debug System
//    SetDebugSystem(...)
// 4. TRACE
//    Debug().Trace(...)
CDebug CDebug::sm_Debug;
IDebug* UltimaDebug = &CDebug::sm_Debug;

CDebug::CDebug(void)
{
	m_strMyPath = __FILE__;
	int nSlash = (int)m_strMyPath.find_last_of( _T('\\') );
	m_strMyPath.erase( m_strMyPath.begin() + nSlash + 1, m_strMyPath.end() );
}

CDebug::~CDebug(void)
{
}

void CDebug::Trace( int nErrLvl, LPCTSTR pModuleName, int nLineNumber, LPCTSTR lpszFormat, ... )
{
	if ( DEBUG_MODULE_SETTINGS[pModuleName].first == false )
		return;

	if ( !(DEBUG_MODULE_SETTINGS[pModuleName].second & nErrLvl) )
		return;

	static std::vector<TCHAR> Buffer(64);
	static int nBufSize = 64;

	const int MAX_SIZE = 65536;

	if ( 0 == _tcsnicmp( pModuleName, m_strMyPath.c_str(), m_strMyPath.size() ) )
	{
		// the module is under the same root
        //                         8+          38+         10 = 56, limit the size of the output string
		_stprintf( &Buffer[0], _T("EL(%1.1d), MN(%-32.32s), LN(%4.4d): "),
			nErrLvl, pModuleName + m_strMyPath.size(), nLineNumber );
		OutputDebugString( &Buffer[0] );
	}
	else
	{
		// too bad, the module is under the different root
		_stprintf( &Buffer[0], _T("EL(%1.1d), "), nErrLvl );
		OutputDebugString( &Buffer[0] );

		int nPathNameSize = (int)_tcsclen(pModuleName);
		int nSlashPos = (int)(_tcsrchr( pModuleName, _T('\\') ) - pModuleName);
        int nFileNameSize =  nPathNameSize - nSlashPos - 1;

		if ( nPathNameSize <= 32 ) {
			_stprintf( &Buffer[0], _T("MN(%-32.32s), "), pModuleName );
			OutputDebugString( &Buffer[0] );
		}
		else if ( nFileNameSize > 25 ) {
			_stprintf( &Buffer[0], _T("MN(%c:\\...\\%22.22s...), "), *pModuleName, pModuleName+nSlashPos+1 );
			OutputDebugString( &Buffer[0] );
		}
		else {
			OutputDebugString( _T("MN(") );
			_tcsncpy( &Buffer[0], pModuleName, 32-nFileNameSize-4 );
			OutputDebugString( &Buffer[0] );
			_stprintf( &Buffer[0], _T("...\\%s), "), pModuleName+nSlashPos+1 );
			OutputDebugString( &Buffer[0] );
		}

		_stprintf( &Buffer[0], _T("LN(%4.4d): "), nLineNumber );
		OutputDebugString( &Buffer[0] );
	}

	va_list args;
	va_start(args, lpszFormat);

	int nSize = -1;
	while ( 1 )
	{
        Buffer.resize(nBufSize);
		nSize = _vsntprintf( &Buffer[0], nBufSize-1, lpszFormat, args );
		if ( nSize == -1 && nBufSize < MAX_SIZE )
			nBufSize *= 2;
		else
			break;
	}

	va_end(args);

	if ( nSize >= 0 )
	{
        Buffer[nSize] = _T('\0');
		OutputDebugString(&Buffer[0]);
	}
	else
	{
		OutputDebugString(_T("###Cannot create a debugging string###\r\n"));
	}

}
