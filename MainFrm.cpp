// MainFrm.cpp : implementation of the CMainFrame class
//

#include "stdafx.h"
#include "U7Explorer.h"

#include "MainFrm.h"
#include "U7ExplorerDoc.h"
#include "U7ExplorerView.h"
#include "Character.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

void ShowMsg( LPCTSTR lpszFormat, ... )
{
	CMsgToolBar* pBar = &((CMainFrame*)AfxGetMainWnd())->m_wndMsgBar;

    TCHAR buf[256];
    va_list args;
	va_start(args, lpszFormat);

	int nCount = _vsntprintf( buf, sizeof(buf), lpszFormat, args );
	if ( nCount < 0 ) {
		nCount = sizeof(buf);
	}
	buf[nCount] = '\0';
	va_end(args);

	int n = pBar->m_cbMsg.AddString(buf);
	pBar->m_cbMsg.SetCurSel(n);
}

BEGIN_MESSAGE_MAP(CMsgToolBar,CToolBar)
	ON_WM_SIZE()
END_MESSAGE_MAP()

BOOL CMsgToolBar::Init()
{
	//First get the index of the placeholder's position in the toolbar
	int index = 0;
	while ( GetItemID(index) != ID_PLACEHOLDER )
		index++;

    //next convert that button to a seperator and get its position
    SetButtonInfo(index, ID_PLACEHOLDER, TBBS_SEPARATOR, 400 );
	
	CRect rect;
	GetItemRect(index, &rect);
	rect.bottom += 200;

	// then .Create the combo box and show it
    if (!m_cbMsg.Create( CBS_AUTOHSCROLL|CBS_DROPDOWN|WS_CHILD|WS_VISIBLE|WS_VSCROLL, rect, this, ID_PLACEHOLDER))
	{
		TRACE0("Failed to create combo-box\n");
		return FALSE;
	}

	m_cbMsg.SetFont( CFont::FromHandle((HFONT)GetStockObject(ANSI_FIXED_FONT)) );

	return TRUE;
}

void CMsgToolBar::OnSize(UINT nType, int cx, int cy)
{
	if ( m_cbMsg.GetSafeHwnd() )
	{
		CRect rect1;
		GetItemRect(0, &rect1);	
		CRect rect2;
		GetItemRect(2, &rect2);
		m_cbMsg.MoveWindow( rect1.right, 0, cx - rect1.Width() - rect2.Width(), cy+200 );
	}

}

void CMainFrame::OnCloseBar()
{
	m_wndMsgBar.ShowWindow(SW_HIDE);
}

void CMainFrame::OnGo()
{
	CString str;
	m_wndMsgBar.m_cbMsg.GetWindowText(str);
	ShowMsg(str);

    vector< string > tokens;
	Tokenize( tokens, (const char*)str, " " ); 

	ASSERT( GetActiveView()->IsKindOf( RUNTIME_CLASS(CU7ExplorerView) ) );
	CU7ExplorerView* pView = (CU7ExplorerView*)GetActiveView();

	if ( tokens.size() >= 2 && tokens[0] == "search" ) {
		CCharacter* pChr = WorldMap().FindCharacter( tokens[1].c_str() );
		if ( pChr ) {
			pView->CenterMap( pChr->XChunk(), pChr->YChunk() );
		}
		else {
			ShowMsg( "Cannot find %s", tokens[1].c_str() );
		}
	}
	else if ( tokens.size() >= 3 && tokens[0] == "goto"  ) {
		pView->CenterMap( ToInt(tokens[1]), ToInt(tokens[2]) );
	}
	else if ( tokens.size() >= 4 && tokens[0] == "debug" ) {
		int n = (int)tokens[1].size();
		int nLQuote = str.Find( '"' );
		int nRQuote = str.ReverseFind( '"' );
		string module = str.Mid( nLQuote+1, nRQuote-nLQuote-1 );

		Tokenize( tokens, ((const char*)str)+nRQuote+1, " " ); 

		DEBUG_MODULE_SETTINGS[module].first = (tokens[0] == "true");
		char* p;
		DEBUG_MODULE_SETTINGS[module].second= strtoul( tokens[1].c_str(), &p, 16 );
	}
	else {
		ShowMsg( "Unknown command!!!" );
	}
}

// CMainFrame

IMPLEMENT_DYNCREATE(CMainFrame, CFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
	ON_COMMAND_EX(ID_VIEW_PALETTESBAR, OnBarCheck)
	ON_UPDATE_COMMAND_UI(ID_VIEW_PALETTESBAR, OnUpdateControlBarMenu)
	ON_COMMAND_EX(ID_VIEW_SHAPEBAR, OnBarCheck)
	ON_UPDATE_COMMAND_UI(ID_VIEW_SHAPEBAR, OnUpdateControlBarMenu)
	ON_COMMAND_EX(ID_VIEW_FONTBAR, OnBarCheck)
	ON_UPDATE_COMMAND_UI(ID_VIEW_FONTBAR, OnUpdateControlBarMenu)
	ON_COMMAND_EX(ID_VIEW_GUMPSBAR, OnBarCheck)
	ON_UPDATE_COMMAND_UI(ID_VIEW_GUMPSBAR, OnUpdateControlBarMenu)
	ON_COMMAND_EX(ID_VIEW_CHUNKSBAR, OnBarCheck)
	ON_UPDATE_COMMAND_UI(ID_VIEW_CHUNKSBAR, OnUpdateControlBarMenu)	
	ON_COMMAND_EX(ID_VIEW_SPRITESBAR, OnBarCheck)
	ON_UPDATE_COMMAND_UI(ID_VIEW_SPRITESBAR, OnUpdateControlBarMenu)
	ON_COMMAND_EX(ID_VIEW_MESSAGEBAR, OnBarCheck)
	ON_UPDATE_COMMAND_UI(ID_VIEW_MESSAGEBAR, OnUpdateControlBarMenu)
	ON_COMMAND_EX(ID_VIEW_FACESBAR, OnBarCheck)
	ON_UPDATE_COMMAND_UI(ID_VIEW_FACESBAR, OnUpdateControlBarMenu)
	ON_COMMAND(ID_CLOSEBAR, OnCloseBar)
	ON_COMMAND(ID_GO, OnGo)
	ON_WM_CREATE()
	ON_WM_CLOSE()
	ON_COMMAND(ID_VIEW_MINIMAP, OnViewMinimap)
	ON_UPDATE_COMMAND_UI(ID_VIEW_MINIMAP, OnUpdateViewMinimap)
END_MESSAGE_MAP()

static UINT indicators[] =
{
	ID_SEPARATOR,           // status line indicator
	ID_INDICATOR_CAPS,
	ID_INDICATOR_NUM,
	ID_INDICATOR_SCRL,
};


// CMainFrame construction/destruction

CMainFrame::CMainFrame()
{
	// TODO: add member initialization code here
}

CMainFrame::~CMainFrame()
{
}


int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	if (!m_wndMsgBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP
		| CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC, CRect(0,0,0,0), ID_VIEW_MESSAGEBAR) ||
		!m_wndMsgBar.LoadToolBar(IDR_TOOLBAR1) || !m_wndMsgBar.Init() )
	{
		TRACE0("Failed to create msgtoolbar\n");
		return -1;      // fail to create
	}

	if (!m_wndToolBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP
		| CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC) ||
		!m_wndToolBar.LoadToolBar(IDR_MAINFRAME))
	{
		TRACE0("Failed to create toolbar\n");
		return -1;      // fail to create
	}

	if (!m_wndLevelBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP
		| CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC) ||
		!m_wndLevelBar.LoadToolBar(IDR_TOOLBAR2))
	{
		TRACE0("Failed to create level toolbar\n");
		return -1;      // fail to create
	}

	if (!m_wndStatusBar.Create(this) ||
		!m_wndStatusBar.SetIndicators(indicators,
		  sizeof(indicators)/sizeof(UINT)))
	{
		TRACE0("Failed to create status bar\n");
		return -1;      // fail to create
	}

	if (!m_wndPaletteBar.Create(_T("PALETTES.FLX"), this, CSize(128, 256), TRUE, ID_VIEW_PALETTESBAR, WS_CHILD ))
	{ 
		TRACE0("Failed to create palbar\n");
		return -1;      // fail to create
	}
	m_wndPaletteBar.SetBarStyle(m_wndPaletteBar.GetBarStyle() |	CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC);

	if (!m_wndShapeBar.Create(_T("SHAPES.VGA"), this, CSize(128, 256), TRUE, ID_VIEW_SHAPEBAR, WS_CHILD ))
	{ 
		TRACE0("Failed to create shapebar\n");
		return -1;      // fail to create
	}
	m_wndShapeBar.SetBarStyle(m_wndShapeBar.GetBarStyle() |	CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC);

	if (!m_wndFontBar.Create(_T("FONTS.VGA"), this, CSize(128, 256), TRUE, ID_VIEW_FONTBAR, WS_CHILD ))
	{ 
		TRACE0("Failed to create shapebar\n");
		return -1;      // fail to create
	}
	m_wndFontBar.SetBarStyle(m_wndFontBar.GetBarStyle() | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC);

	if (!m_wndGumpBar.Create(_T("GUMPS.VGA"), this, CSize(128, 256), TRUE, ID_VIEW_GUMPSBAR, WS_CHILD ))
	{ 
		TRACE0("Failed to create shapebar\n");
		return -1;      // fail to create
	}
	m_wndGumpBar.SetBarStyle(m_wndGumpBar.GetBarStyle() | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC);

	if (!m_wndSpriteBar.Create(_T("SPRITES.VGA"), this, CSize(128, 256), TRUE, ID_VIEW_SPRITESBAR, WS_CHILD ))
	{ 
		TRACE0("Failed to create shapebar\n");
		return -1;      // fail to create
	}
	m_wndSpriteBar.SetBarStyle(m_wndSpriteBar.GetBarStyle() | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC);

	if (!m_wndFaceBar.Create(_T("FACES.VGA"), this, CSize(128, 256), TRUE, ID_VIEW_FACESBAR, WS_CHILD ))
	{ 
		TRACE0("Failed to create shapebar\n");
		return -1;      // fail to create
	}
	m_wndFaceBar.SetBarStyle(m_wndFaceBar.GetBarStyle() | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC);

	if (!m_wndChunkBar.Create(_T("U7CHUNK"), this, CSize(128, 256), TRUE, ID_VIEW_CHUNKSBAR, WS_CHILD ))
	{ 
		TRACE0("Failed to create chunkbar\n");
		return -1;      // fail to create
	}
	m_wndChunkBar.SetBarStyle(m_wndChunkBar.GetBarStyle() | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC);

	// TODO: Delete these three lines if you don't want the toolbar to be dockable
	EnableDocking(CBRS_ALIGN_ANY);

	m_wndToolBar.EnableDocking(CBRS_ALIGN_ANY);
	m_wndLevelBar.EnableDocking(CBRS_ALIGN_ANY);
	m_wndMsgBar.EnableDocking(CBRS_ALIGN_TOP|CBRS_ALIGN_BOTTOM);

	//DockControlBar(&m_wndToolBar);
	//DockControlBar(&m_wndLevelBar);
	//DockControlBar(&m_wndMsgBar, AFX_IDW_DOCKBAR_TOP );

	CRect rc;
    DockControlBar( &m_wndToolBar, AFX_IDW_DOCKBAR_TOP );
    RecalcLayout(TRUE);
    m_wndToolBar.GetWindowRect(rc);
    rc.OffsetRect(2,0);
    DockControlBar(&m_wndMsgBar, AFX_IDW_DOCKBAR_TOP, rc);
	DockControlBar(&m_wndLevelBar, AFX_IDW_DOCKBAR_TOP );

	m_wndPaletteBar.EnableDocking(CBRS_ALIGN_ANY);
	DockControlBar(&m_wndPaletteBar, AFX_IDW_DOCKBAR_LEFT);
	m_wndShapeBar.EnableDocking(CBRS_ALIGN_ANY);
	DockControlBar(&m_wndShapeBar, AFX_IDW_DOCKBAR_LEFT);
	m_wndFontBar.EnableDocking(CBRS_ALIGN_ANY);
	DockControlBar(&m_wndFontBar, AFX_IDW_DOCKBAR_LEFT);
	m_wndGumpBar.EnableDocking(CBRS_ALIGN_ANY);
	DockControlBar(&m_wndGumpBar, AFX_IDW_DOCKBAR_LEFT);
	m_wndSpriteBar.EnableDocking(CBRS_ALIGN_ANY);
	DockControlBar(&m_wndSpriteBar, AFX_IDW_DOCKBAR_LEFT);
	m_wndFaceBar.EnableDocking(CBRS_ALIGN_ANY);
	DockControlBar(&m_wndFaceBar, AFX_IDW_DOCKBAR_LEFT);
	m_wndChunkBar.EnableDocking(CBRS_ALIGN_ANY);
	DockControlBar(&m_wndChunkBar, AFX_IDW_DOCKBAR_LEFT);

	CSizingControlBar::GlobalLoadState( this, _T("SizingControlBar") );
	//LoadBarState( _T("BarState") ); // marked this line for the fixed positions of ToolBar, LevelBar, and MsgBar

	m_wndMapDlg.Create(IDD_MAP,this);

	return 0;
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	if( !CFrameWnd::PreCreateWindow(cs) )
		return FALSE;
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return TRUE;
}


// CMainFrame diagnostics

#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CFrameWnd::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CFrameWnd::Dump(dc);
}

#endif //_DEBUG


// CMainFrame message handlers


void CMainFrame::OnClose()
{
	// TODO: Add your message handler code here and/or call default
	SaveBarState( _T("BarState") );	
	CSizingControlBar::GlobalSaveState( this, _T("SizingControlBar") );

	AfxGetApp()->WriteProfileInt( _T("Settings"), _T("Minimap"), m_wndMapDlg.IsWindowVisible() ? 1 : 0 );

	CFrameWnd::OnClose();
}

void CMainFrame::OnViewMinimap()
{
	m_wndMapDlg.ShowWindow( m_wndMapDlg.IsWindowVisible() ? SW_HIDE : SW_SHOW );
}

void CMainFrame::OnUpdateViewMinimap(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck( m_wndMapDlg.IsWindowVisible() ? 1 : 0 );
}
