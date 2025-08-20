// ChunkDlgBar.cpp : implementation file
//

#include "stdafx.h"
#include "U7Explorer.h"
#include "ChunkDlgBar.h"
#include ".\chunkdlgbar.h"


// CChunkDlgBar dialog

IMPLEMENT_DYNAMIC(CChunkDlgBar, cdxCDynamicBarDlg)
CChunkDlgBar::CChunkDlgBar(CWnd* pParent /*=NULL*/)
	: cdxCDynamicBarDlg(CChunkDlgBar::IDD, pParent)
{
}

CChunkDlgBar::~CChunkDlgBar()
{
}

void CChunkDlgBar::DoDataExchange(CDataExchange* pDX)
{
	cdxCDynamicBarDlg::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST1, m_lbChunk);
}


BEGIN_MESSAGE_MAP(CChunkDlgBar, cdxCDynamicBarDlg)
	ON_WM_TIMER()
END_MESSAGE_MAP()

BEGIN_DYNAMIC_MAP(CChunkDlgBar, cdxCDynamicDialog)
	DYNAMIC_MAP_ENTRY_EX(IDC_LIST1,	 0, 0, 100, 100 )
END_DYNAMIC_MAP()

// CChunkDlgBar message handlers
void CChunkDlgBar::UpdateInfo( CShapeFile* pFile, RGBQUAD* prgb, PU7CHUNKS pChunks )
{
	m_lbChunk.Init(pFile,prgb);
	m_pChunks = pChunks;

	m_lbChunk.ResetContent();
	SetTimer( 1001, 1000, NULL );
}


void CChunkDlgBar::OnTimer(UINT nIDEvent)
{
	// TODO: Add your message handler code here and/or call default
	cdxCDynamicBarDlg::OnTimer(nIDEvent);

	int nIndex = m_lbChunk.GetCount();
	int nCount = nIndex + 3 * 128;

	while ( nIndex < nCount ) {
        m_lbChunk.AddString( (LPCTSTR)m_pChunks[nIndex++] );
	}

	if ( nCount >= 0xC00 ) {
		KillTimer(1001);
	}
}
