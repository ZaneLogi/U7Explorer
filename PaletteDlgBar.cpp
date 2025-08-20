// PaletteDlgBar.cpp : implementation file
//

#include "stdafx.h"
#include "U7Explorer.h"
#include "PaletteDlgBar.h"


// CPaletteDlgBar dialog

IMPLEMENT_DYNAMIC(CPaletteDlgBar, cdxCDynamicBarDlg)
CPaletteDlgBar::CPaletteDlgBar(CWnd* pParent /*=NULL*/)
	: cdxCDynamicBarDlg(CPaletteDlgBar::IDD, pParent)
{
}

CPaletteDlgBar::~CPaletteDlgBar()
{
}

void CPaletteDlgBar::DoDataExchange(CDataExchange* pDX)
{
	cdxCDynamicBarDlg::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST1, m_lbPal);
}


BEGIN_MESSAGE_MAP(CPaletteDlgBar, cdxCDynamicBarDlg)
END_MESSAGE_MAP()

BEGIN_DYNAMIC_MAP(CPaletteDlgBar, cdxCDynamicDialog)
	DYNAMIC_MAP_ENTRY_EX(IDC_LIST1,	 0, 0, 100, 100 )
END_DYNAMIC_MAP()

// CPaletteDlgBar message handlers
void CPaletteDlgBar::UpdateInfo( vector<PAL>* pPals )
{
	m_pPals = pPals;
	for ( unsigned i = 0; i < m_pPals->size(); i++ ) {
		m_lbPal.AddString( (LPCTSTR)&(*m_pPals)[i] );
	}
}
