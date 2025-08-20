// MainFrm.h : interface of the CMainFrame class
//


#pragma once

#include "PaletteDlgBar.h"
#include "ShapeDlgBar.h"
#include "ChunkDlgBar.h"
#include "MapDlg.h"

void ShowMsg( LPCTSTR lpszFormat, ... );

class CMsgToolBar : public CToolBar 
{
public:
	CComboBox m_cbMsg;

	BOOL Init();
	afx_msg void OnSize(UINT nType, int cx, int cy);

protected:
	DECLARE_MESSAGE_MAP()
};

class CMainFrame : public CFrameWnd
{
	
protected: // create from serialization only
	CMainFrame();
	DECLARE_DYNCREATE(CMainFrame)

// Attributes
public:
	cdxCDynamicBarT<CPaletteDlgBar>		m_wndPaletteBar;
	cdxCDynamicBarT<CShapeDlgBar>		m_wndShapeBar;
	cdxCDynamicBarT<CShapeDlgBar>		m_wndFontBar;
	cdxCDynamicBarT<CShapeDlgBar>		m_wndGumpBar;
	cdxCDynamicBarT<CShapeDlgBar>		m_wndSpriteBar;
	cdxCDynamicBarT<CShapeDlgBar>		m_wndFaceBar;
	cdxCDynamicBarT<CChunkDlgBar>		m_wndChunkBar;

	CMsgToolBar							m_wndMsgBar;
	CMapDlg								m_wndMapDlg;
// Operations
public:

// Overrides
public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

// Implementation
public:
	virtual ~CMainFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:  // control bar embedded members
	CStatusBar  m_wndStatusBar;
	CToolBar    m_wndToolBar;
	CToolBar	m_wndLevelBar;

// Generated message map functions
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnClose();
	afx_msg void OnCloseBar();
	afx_msg void OnGo();
	afx_msg void OnViewMinimap();
	afx_msg void OnUpdateViewMinimap(CCmdUI *pCmdUI);
};

inline CMainFrame* MainFrame()
{
	return (CMainFrame*)AfxGetMainWnd();
}

inline CPaletteDlgBar* PaletteBar()
{
	return &((CMainFrame*)AfxGetMainWnd())->m_wndPaletteBar.m_wndDlg;
}

inline CShapeDlgBar* ShapesVgaBar()
{
	return &((CMainFrame*)AfxGetMainWnd())->m_wndShapeBar.m_wndDlg;
}

inline CShapeDlgBar* FontsVgaBar()
{
	return &((CMainFrame*)AfxGetMainWnd())->m_wndFontBar.m_wndDlg;
}

inline CShapeDlgBar* GumpsVgaBar()
{
	return &((CMainFrame*)AfxGetMainWnd())->m_wndGumpBar.m_wndDlg;
}

inline CShapeDlgBar* SpritesVgaBar()
{
	return &((CMainFrame*)AfxGetMainWnd())->m_wndSpriteBar.m_wndDlg;
}

inline CShapeDlgBar* FacesVgaBar()
{
	return &((CMainFrame*)AfxGetMainWnd())->m_wndFaceBar.m_wndDlg;
}

inline CChunkDlgBar* ChunkBar()
{
	return &((CMainFrame*)AfxGetMainWnd())->m_wndChunkBar.m_wndDlg;
}

inline CMapDlg* MapDlg()
{
	return &((CMainFrame*)AfxGetMainWnd())->m_wndMapDlg;
}


