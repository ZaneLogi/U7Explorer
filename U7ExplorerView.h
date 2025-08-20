// U7ExplorerView.h : interface of the CU7ExplorerView class
//


#pragma once

#include "ImageBuffer.h"
#include "Gump.h"

class CU7ExplorerView : public CView
{
protected: // create from serialization only
	CU7ExplorerView();
	DECLARE_DYNCREATE(CU7ExplorerView)

// Attributes
public:
	CU7ExplorerDoc* GetDocument() const;

	HBITMAP		m_hOffBmp;
	PBYTE		m_pOffBits;
	ImageBuffer	m_IBuf;
	RECT		m_rcClip;

	bool		m_bCaptured;
	CPoint		m_ptDrag;
	CPoint		m_ptOldOrig;

	BOOL		m_bShowGridLine;

	int			m_nClickedX;
	int			m_nClickedY;
	CString		m_strDisplay;

	RGBQUAD		m_Colors[256];

// Operations
public:
	void CenterMap( int abs_chkx, int abs_chky );

// Overrides
	public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// Implementation
public:
	virtual ~CU7ExplorerView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
public:
	virtual void OnInitialUpdate();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);

	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);

	afx_msg void OnViewGridline();
	afx_msg void OnUpdateViewGridline(CCmdUI *pCmdUI);
	afx_msg void OnViewLevel(UINT nID);
	afx_msg void OnUpdateViewLevel(CCmdUI *pCmdUI);
	afx_msg void OnViewGoto(UINT nID);
	afx_msg void OnDestroy();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
};

#ifndef _DEBUG  // debug version in U7ExplorerView.cpp
inline CU7ExplorerDoc* CU7ExplorerView::GetDocument() const
   { return reinterpret_cast<CU7ExplorerDoc*>(m_pDocument); }
#endif

