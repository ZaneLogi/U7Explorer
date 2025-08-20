// MapDlg.cpp : implementation file
//

#include "stdafx.h"
#include "U7Explorer.h"
#include "MainFrm.h"
#include "U7ExplorerDoc.h"
#include "U7ExplorerView.h"
#include "MapDlg.h"
#include "WorldMap.h"

// CMapDlg dialog

IMPLEMENT_DYNAMIC(CMapDlg, CDialog)
CMapDlg::CMapDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CMapDlg::IDD, pParent)
{
	m_hBmp = NULL;
}

CMapDlg::~CMapDlg()
{
	if ( m_hBmp )
		::DeleteObject(m_hBmp);
}

void CMapDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CMapDlg, CDialog)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, OnBnClickedCancel)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()


// CMapDlg message handlers
void CMapDlg::Init( const CShapeFrame* pShapeFrame, RGBQUAD* prgb )
{
	m_pShapeFrame = pShapeFrame;
	int nW = m_pShapeFrame->Width();
	int nH = m_pShapeFrame->Height();

	BYTE BitmapInfo[sizeof(BITMAPINFOHEADER)+sizeof(RGBQUAD)*256];
	memcpy( BitmapInfo + sizeof(BITMAPINFOHEADER), prgb, 1024 );
	BITMAPINFOHEADER* pbih = (BITMAPINFOHEADER*)BitmapInfo;
    pbih->biSize			= sizeof(BITMAPINFOHEADER);
	pbih->biWidth			= nW;
	pbih->biHeight			= nH;
	pbih->biPlanes			= 1;
	pbih->biBitCount		= 8;
	pbih->biCompression		= BI_RGB;
	pbih->biSizeImage		= 0;
	pbih->biXPelsPerMeter	= 0;
	pbih->biYPelsPerMeter	= 0;
	pbih->biClrUsed			= 0;
	pbih->biClrImportant	= 0;

	ASSERT(m_hBmp == NULL);

	HDC hScreenDC = ::GetDC(NULL);
	m_hBmp = ::CreateDIBSection( hScreenDC, (BITMAPINFO*)BitmapInfo, DIB_RGB_COLORS, (VOID**)&m_pBits, NULL, 0 );
	::ReleaseDC(NULL,hScreenDC);

	ImageBuffer	Screen;
	Screen.pitch	= -((nW+3)&(~3));
	Screen.pbits	= m_pBits - (nH-1) * Screen.pitch;
	Screen.width	= nW;
	Screen.height	= nH;

	RECT rcClip = { 0, 0, nW, nH };

	m_pShapeFrame->Draw( nW/2, nH/2, &Screen, &rcClip );

	CRect rcOk;
	GetDlgItem(IDOK)->GetWindowRect(&rcOk);

	CRect rc( 0, 0, nW, nH + rcOk.Height() );
	AdjustWindowRect( &rc, GetStyle(), FALSE );
	MoveWindow( &rc );

	GetClientRect(&rc);
	GetDlgItem(IDOK)->MoveWindow( rc.Width() - rcOk.Width(), rc.Height() - rcOk.Height(), rcOk.Width(), rcOk.Height() );

    int nMapDlgVisible = AfxGetApp()->GetProfileInt( _T("Settings"), _T("Minimap"), 1 );

	CenterWindow();
	ShowWindow( nMapDlgVisible ? SW_SHOW : SW_HIDE );
}

void CMapDlg::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	//OnOK();
	ShowWindow(SW_HIDE);
}

void CMapDlg::OnBnClickedCancel()
{
	// TODO: Add your control notification handler code here
	//OnCancel();
	ShowWindow(SW_HIDE);
}

void CMapDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here
	// Do not call CDialog::OnPaint() for painting messages
	if ( m_hBmp && m_pShapeFrame )
	{
        HDC hMemDC = ::CreateCompatibleDC(NULL);
		HBITMAP hOldBmp = (HBITMAP)::SelectObject(hMemDC,m_hBmp);
		dc.BitBlt( 0, 0, m_pShapeFrame->Width(), m_pShapeFrame->Height(),
			CDC::FromHandle(hMemDC), 0, 0, SRCCOPY );
		::SelectObject(hMemDC,hOldBmp);
		::DeleteDC(hMemDC);
	}
}

void CMapDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	CDialog::OnLButtonDown(nFlags, point);
	if ( point.x >= 4 && point.x < 196 && point.y >= 4 && point.y < 196 )
	{
		CView* pView = MainFrame()->GetActiveView();
		if ( pView->IsKindOf( RUNTIME_CLASS(CU7ExplorerView) ) )
		{
			CU7ExplorerView* pMyView = (CU7ExplorerView*)pView;
			pMyView->CenterMap( point.x - 4, point.y - 4 );

			ShowMsg( _T("goto %d %d"), point.x - 4, point.y - 4 );
		}
	}
}
