// U7Explorer.h : main header file for the U7Explorer application
//
#pragma once

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols


// CU7ExplorerApp:
// See U7Explorer.cpp for the implementation of this class
//

class CU7ExplorerApp : public CWinApp
{
public:
	CU7ExplorerApp();


// Overrides
public:
	virtual BOOL InitInstance();

// Implementation
	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()
	virtual BOOL OnIdle(LONG lCount);
};

extern CU7ExplorerApp theApp;