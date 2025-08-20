// U7ExplorerView.cpp : implementation of the CU7ExplorerView class
//

#include "stdafx.h"
#include "U7Explorer.h"
#include "MainFrm.h"
#include "U7ExplorerDoc.h"
#include "U7ExplorerView.h"

#include "Gump.h"
#include "WorldView.h"
#include ".\u7explorerview.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

struct {
	BYTE schkx;
	BYTE schky;
	BYTE chkx;
	BYTE chky;
} WorldCoords[] =
{
	{  3,  4, 10, 12 }, // Britain
	{  6,  7, 12,  6 }, // Buccaneer's Den
	{  5,  5, 15,  1 }, // Cove
	{  0,  0,  0,  0 }, // Isle of the Avatar
	{  2,  9,  2, 10 }, // Jhelom
	{  6,  1,  4,  9 }, // Minoc
	{ 10,  5, 15, 14 }, // Moonglow
	{  0,  0,  0,  0 }, // New Magincia
	{  3,  7, 11,  3 }, // Paws
	{  5, 10, 11, 15 }, // Serpent's Hold
	{  0,  0,  0,  0 }, // Skara Brae
	{  0,  0,  0,  0 }, // Spektran
	{  8, 11,  4,  9 }, // Terfin
	{  3,  8, 14, 10 }, // Trinsic
	{  8,  4,  8,  5 }, // Vesper
	{  0,  0,  0,  0 }, // Yew
	{  2,  7, 11,  3 }, // dungeon of the Destard
};

inline void GetWorldCoordinates( int index, int& abs_chkx, int& abs_chky )
{
	abs_chkx = WorldCoords[index].schkx * c_chunks_per_schunk + WorldCoords[index].chkx;
	abs_chky = WorldCoords[index].schky * c_chunks_per_schunk + WorldCoords[index].chky;
}

void CU7ExplorerView::CenterMap( int abs_chkx, int abs_chky )
{
	POINT pt;
	pt.x = (abs_chkx * c_chunksize) + (c_chunksize/2) - m_IBuf.width/2;
	pt.y = (abs_chky * c_chunksize) + (c_chunksize/2) - m_IBuf.height/2;
	if ( pt.x < 0 ) pt.x += c_num_pixels;
	if ( pt.y < 0 ) pt.y += c_num_pixels;
	if ( pt.x >= c_num_pixels ) pt.x -= c_num_pixels;
	if ( pt.y >= c_num_pixels ) pt.y -= c_num_pixels;
	WorldView().SetViewportOrig(pt);
	Invalidate(FALSE);
}

void CU7ExplorerView::OnViewGoto(UINT nID)
{
	int index = nID - ID_GOTO_BRITAIN;
	int abs_chkx, abs_chky;
	GetWorldCoordinates( index, abs_chkx, abs_chky );
	CenterMap(abs_chkx, abs_chky);
	WorldView().CloseSignGump();
}

// CU7ExplorerView

IMPLEMENT_DYNCREATE(CU7ExplorerView, CView)

BEGIN_MESSAGE_MAP(CU7ExplorerView, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CView::OnFilePrintPreview)
	ON_WM_SIZE()
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()

	ON_COMMAND(ID_VIEW_GRIDLINE, OnViewGridline)
	ON_UPDATE_COMMAND_UI(ID_VIEW_GRIDLINE, OnUpdateViewGridline)
	ON_COMMAND_RANGE(ID_LEVEL_BASE, ID_LEVEL_15, OnViewLevel)
	ON_UPDATE_COMMAND_UI_RANGE(ID_LEVEL_BASE, ID_LEVEL_15, OnUpdateViewLevel)
	ON_COMMAND_RANGE(ID_GOTO_BRITAIN, ID_DUNGEON_DESTARD, OnViewGoto)
	ON_WM_DESTROY()
	ON_WM_TIMER()
	ON_WM_LBUTTONDBLCLK()
END_MESSAGE_MAP()

// CU7ExplorerView construction/destruction

CU7ExplorerView::CU7ExplorerView()
{
	// TODO: add construction code here
	m_hOffBmp = NULL;
	m_pOffBits = NULL;

	m_bCaptured = false;

	m_nClickedX = -9999;

	m_bShowGridLine = AfxGetApp()->GetProfileInt( _T("Settings"), _T("GridLine"), FALSE );

	g_nSkipLift = AfxGetApp()->GetProfileInt( _T("Settings"), _T("SkipLift"), 4 );

	int abs_chkx, abs_chky;
	GetWorldCoordinates( 13, abs_chkx, abs_chky );

	int x, y;
	x = AfxGetApp()->GetProfileInt( _T("Settings"), _T("MapOriginX"), abs_chkx );
	y = AfxGetApp()->GetProfileInt( _T("Settings"), _T("MapOriginY"), abs_chky );
	WorldView().SetViewportOrig(x,y);
}

CU7ExplorerView::~CU7ExplorerView()
{
	if ( m_hOffBmp )
		DeleteObject(m_hOffBmp);

}

BOOL CU7ExplorerView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// CU7ExplorerView drawing

void CU7ExplorerView::OnDraw(CDC* pDC)
{
	CU7ExplorerDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: add draw code for native data here
	m_IBuf.Fill( 0, 0, m_IBuf.width, m_IBuf.height, 0, &m_rcClip );

	WorldView().Paint( &m_IBuf, &m_rcClip );

	int xc = (m_rcClip.right+m_rcClip.left)/2;
	int yc = (m_rcClip.bottom+m_rcClip.top)/2;

	if ( m_nClickedX >= 0 ) {
		Font(0).Paint( &m_IBuf, &m_rcClip, 0, 48, m_strDisplay, m_strDisplay.GetLength() );
	}

	CDC dcMem;
	dcMem.CreateCompatibleDC(pDC);
	CBitmap* pOldBmp = (CBitmap*)dcMem.SelectObject( CBitmap::FromHandle(m_hOffBmp) );

	pDC->BitBlt( 0, 0, m_IBuf.width, m_IBuf.height, &dcMem, 0, 0, SRCCOPY );

	dcMem.SelectObject(pOldBmp);

	if ( m_bShowGridLine ) {
		POINT ptOrigin = WorldView().GetViewportOrig();
		int nAlignedOriginX = ptOrigin.x - (ptOrigin.x % c_chunksize);
		int nAlignedOriginY = ptOrigin.y - (ptOrigin.y % c_chunksize);
		int nStartChunkX = nAlignedOriginX / c_chunksize;
		int nStartChunkY = nAlignedOriginY / c_chunksize;

		pDC->SelectStockObject(WHITE_PEN);
		for ( int offy = nAlignedOriginY - ptOrigin.y; offy < m_IBuf.height; offy += c_chunksize )
		{
			pDC->MoveTo( 0, offy );
			pDC->LineTo( m_IBuf.width, offy );
		}

		for ( int offx = nAlignedOriginX - ptOrigin.x; offx < m_IBuf.width; offx += c_chunksize )
		{
			pDC->MoveTo( offx, 0 );
			pDC->LineTo( offx, m_IBuf.height );
		}

		pDC->SetBkMode(TRANSPARENT);
		pDC->SetTextColor(0x00FFFFFF);
		CString str;
		for ( int offy = nAlignedOriginY - ptOrigin.y, chky = nStartChunkY;
			offy < m_IBuf.height;
			offy += c_chunksize, chky = INCR_CHUNK(chky) )
		{
			for ( int offx = nAlignedOriginX - ptOrigin.x, chkx = nStartChunkX;
				offx < m_IBuf.width;
				offx += c_chunksize, chkx = INCR_CHUNK(chkx) )
			{
				str.Format( _T("%d,%d-%d"), chkx, chky, WorldMap().BaseMap(chkx,chky) );
				pDC->TextOut( offx, offy, str );
			}
		}
	}

}


// CU7ExplorerView printing

BOOL CU7ExplorerView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CU7ExplorerView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CU7ExplorerView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}


// CU7ExplorerView diagnostics

#ifdef _DEBUG
void CU7ExplorerView::AssertValid() const
{
	CView::AssertValid();
}

void CU7ExplorerView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CU7ExplorerDoc* CU7ExplorerView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CU7ExplorerDoc)));
	return (CU7ExplorerDoc*)m_pDocument;
}
#endif //_DEBUG


// CU7ExplorerView message handlers

void CU7ExplorerView::OnInitialUpdate()
{
	CView::OnInitialUpdate();

	// TODO: Add your specialized code here and/or call the base class
	CU7ExplorerDoc* pDoc = GetDocument();

	PaletteBar()->UpdateInfo( &pDoc->m_Pals );
	ShapesVgaBar()->UpdateInfo( &ShapesVga(), pDoc->m_Pals[0].colors, &ShapeInfo() );
	FontsVgaBar()->UpdateInfo( &FontsVga(), pDoc->m_Pals[0].colors, NULL );

	GumpsVgaBar()->UpdateInfo( &GumpsVga(), pDoc->m_Pals[0].colors, NULL );

	SpritesVgaBar()->UpdateInfo( &SpritesVga(), pDoc->m_Pals[0].colors, NULL );
	FacesVgaBar()->UpdateInfo( &FacesVga(), pDoc->m_Pals[0].colors, NULL );
	ChunkBar()->UpdateInfo( &ShapesVga(), pDoc->m_Pals[0].colors, WorldMap().Terrain() );

	MapDlg()->Init( &SpritesVga().ShapeFrame( 22, 0 ), pDoc->m_Pals[0].colors );

	memcpy( m_Colors, pDoc->m_Pals[0].colors, 1024 );
	SetTimer( 50, 50, NULL );

	std::map<string,pair<bool,int> >::iterator d = DEBUG_MODULE_SETTINGS.begin();
	for ( ; d != DEBUG_MODULE_SETTINGS.end(); ++d )
	{
		ShowMsg( _T("debug \"%s\" true/false FF"), d->first.c_str() );
	}

	ShowMsg( _T("Command:") );
	ShowMsg( _T("search [NPC name]") );
	ShowMsg( _T("goto [Chunk X] [Chunk Y]") );
	ShowMsg( _T("Welcome...") );

}

void CU7ExplorerView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	// TODO: Add your message handler code here
	if ( m_hOffBmp ) {
		::DeleteObject(m_hOffBmp);
		m_hOffBmp = NULL;
	}

	if ( cx > 0 && cy > 0 ) {
		BYTE tmp[sizeof(BITMAPINFOHEADER)+sizeof(RGBQUAD)*256];
		BITMAPINFO* pbi = (BITMAPINFO*)tmp;
		pbi->bmiHeader.biSize			= sizeof(BITMAPINFOHEADER);
		pbi->bmiHeader.biWidth			= cx;
		pbi->bmiHeader.biHeight			= cy;
		pbi->bmiHeader.biPlanes			= 1;
		pbi->bmiHeader.biBitCount		= 8;
		pbi->bmiHeader.biCompression	= BI_RGB;
		pbi->bmiHeader.biSizeImage		= 0;
		pbi->bmiHeader.biXPelsPerMeter	= 0;
		pbi->bmiHeader.biYPelsPerMeter	= 0;
		pbi->bmiHeader.biClrUsed		= 0;
		pbi->bmiHeader.biClrImportant	= 0;

		CU7ExplorerDoc* pDoc = GetDocument();
		if ( pDoc->m_Pals.size() > 0 )
			memcpy( pbi->bmiColors, pDoc->m_Pals[0].colors, 1024 );

		HDC hScreenDC = ::GetDC(NULL);
		m_hOffBmp = ::CreateDIBSection( hScreenDC, pbi, DIB_RGB_COLORS, (VOID**)&m_pOffBits, NULL, 0 );
		::ReleaseDC(NULL,hScreenDC);
		
		m_IBuf.width	= cx;
		m_IBuf.height	= cy;
		m_IBuf.pitch	= -((cx+3)&(~3));
		m_IBuf.pbits	= m_pOffBits - m_IBuf.pitch * (m_IBuf.height-1);

		m_rcClip.left	= 0;
		m_rcClip.right	= cx;
		m_rcClip.top	= 0;
		m_rcClip.bottom	= cy;

		WorldView().SetViewportExt(cx,cy);
	}
}

BOOL CU7ExplorerView::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	//return CView::OnEraseBkgnd(pDC);
	return TRUE;
}

void DumpComponent( CMapComponent* pObj, int nLevel = 0 )
{
	char indent[32];
	memset( indent, ' ', sizeof(indent) );
	indent[nLevel*2] = NULL;
	ShowMsg( "%s%s\n", indent, pObj->Name() );

	if ( pObj->IsContainer() ) {
		CContainerComponent* pContainer = (CContainerComponent*)pObj;
		for ( PMapCompLItr i = pContainer->m_Contained.begin(); i != pContainer->m_Contained.end(); ++i ) 
		{
			DumpComponent( *i, nLevel+1 );
		}
	}
}

void CU7ExplorerView::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	CView::OnLButtonDown(nFlags, point);

	CU7ExplorerDoc* pDoc = GetDocument();

	m_nClickedX = point.x + WorldView().GetViewportOrig().x;
	m_nClickedY = point.y + WorldView().GetViewportOrig().y;

	WorldView().CloseSignGump();
	WorldView().CloseContainerGump();

	CMapComponent* pObj = WorldMap().FindObject( m_nClickedX, m_nClickedY );

	if ( WorldView().m_pConversation ) {
		WorldView().m_pConversation->Continue(
			point.x - (WorldView().GetViewportExt().cx/2-160),
			point.y - (WorldView().GetViewportExt().cy/2-100) );
	}
	else if ( pObj && pObj->IsCharacter() ) {
		CPlayerCharacter* pPlayerCharacter = (CPlayerCharacter*)pObj;
		int nRet = Usecode().Execute( pPlayerCharacter->ID() + 0x400, 1, pObj );
	}
	else if ( pObj ) {
		int type = pObj->ShapeID().type;
		int frame = pObj->ShapeID().frame;
		m_strDisplay.Format( "%s, %s",
			pObj->Name(), pObj->GetInfoString() );

		ShowMsg( m_strDisplay );

		ShapesVgaBar()->SetGroup(pObj->ShapeID().type);

		DumpComponent(pObj);

		int nShapeType = pObj->ShapeID().type;
		switch ( nShapeType ) {
		case 379:
		case 820:
			Usecode().Execute( nShapeType, 1, pObj );
            break;
		case 406:
		case 283: case 407:
		case 416: case 679:
		case 798: case 799:
		case 522:
		case 800: case 801: case 802: case 803: case 804: case 819:
			WorldView().OpenContainerGump(nShapeType);
			break;
		}

		Invalidate(FALSE);
		KillTimer(3000);
		SetTimer(3000, 3000, NULL);
	}
	else {
		m_nClickedX = -9999;

        SetCapture();
		m_bCaptured = true;
		m_ptDrag = point;
		m_ptOldOrig = WorldView().GetViewportOrig();
	}
}

void CU7ExplorerView::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	CView::OnLButtonUp(nFlags, point);

	ReleaseCapture();
	m_bCaptured = false;
}

void CU7ExplorerView::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	CView::OnMouseMove(nFlags, point);

	if ( m_bCaptured ) {
		CSize szDiff = m_ptDrag - point;

		POINT ptOrigin;
		ptOrigin = m_ptOldOrig + szDiff;
        if ( ptOrigin.x < 0 ) ptOrigin.x += c_num_pixels;
		if ( ptOrigin.y < 0 ) ptOrigin.y += c_num_pixels;
		if ( ptOrigin.x >= c_num_pixels ) ptOrigin.x -= c_num_pixels;
		if ( ptOrigin.y >= c_num_pixels ) ptOrigin.y -= c_num_pixels;
		WorldView().SetViewportOrig(ptOrigin);

		CClientDC dc(this);
		OnDraw(&dc);
	}
}

void CU7ExplorerView::OnViewGridline()
{
	m_bShowGridLine = !m_bShowGridLine;
	Invalidate(FALSE);
}

void CU7ExplorerView::OnUpdateViewGridline(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_bShowGridLine?1:0);
}

void CU7ExplorerView::OnViewLevel(UINT nID)
{
	g_nSkipLift = (int)nID - ID_LEVEL_BASE - 1;
    AfxGetApp()->WriteProfileInt( _T("Settings"), _T("SkipLift"), g_nSkipLift );
	Invalidate(FALSE);
}

void CU7ExplorerView::OnUpdateViewLevel(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck( g_nSkipLift == pCmdUI->m_nID - ID_LEVEL_BASE - 1 ? 1 : 0 ); 
}
void CU7ExplorerView::OnDestroy()
{
	CView::OnDestroy();

	// TODO: Add your message handler code here
	AfxGetApp()->WriteProfileInt( _T("Settings"), _T("GridLine"), m_bShowGridLine );

	POINT ptOrigin = WorldView().GetViewportOrig();
	AfxGetApp()->WriteProfileInt( _T("Settings"), _T("MapOriginX"), ptOrigin.x );
	AfxGetApp()->WriteProfileInt( _T("Settings"), _T("MapOriginY"), ptOrigin.y );
}

inline void RotateColors( RGBQUAD* prgb, int num )
{
	num--;
	RGBQUAD c = *(prgb+num);
	for ( int i = num-1; i >= 0; i-- )
		*(prgb+i+1) = *(prgb+i);

	*prgb = c;
}

void CU7ExplorerView::OnTimer(UINT nIDEvent)
{
	// TODO: Add your message handler code here and/or call default
	CView::OnTimer(nIDEvent);

	if ( nIDEvent == 3000 )
	{
		m_nClickedX = -9999;
		KillTimer(3000);
		Invalidate(FALSE);

	}
	else if ( nIDEvent == 50 ) {
		TimeQueue().Trigger( timeGetTime() );

		RGBQUAD* p = &m_Colors[0];
		RotateColors( p + 0xfc, 3 );
		RotateColors( p + 0xf8, 4 );
		RotateColors( p + 0xf4, 4 );
		RotateColors( p + 0xf0, 4 );
		RotateColors( p + 0xe8, 8 );
		RotateColors( p + 0xe0, 8 );

		HDC hdc = ::CreateCompatibleDC(NULL);
		HBITMAP hOldBmp = (HBITMAP)::SelectObject( hdc, m_hOffBmp );

		UINT n = ::SetDIBColorTable( hdc, 0, 256, m_Colors );

		::SelectObject( hdc, hOldBmp );
		::DeleteDC(hdc);

		CClientDC dc(this);
		OnDraw(&dc);
	}
}

void CU7ExplorerView::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default

	CView::OnLButtonDblClk(nFlags, point);
}
