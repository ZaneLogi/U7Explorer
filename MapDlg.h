#pragma once

#include "ShapeFile.h"

// CMapDlg dialog

class CMapDlg : public CDialog
{
	DECLARE_DYNAMIC(CMapDlg)

	const CShapeFrame* m_pShapeFrame;

	HBITMAP		m_hBmp;
	PBYTE		m_pBits;

public:
	CMapDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CMapDlg();

	void Init( const CShapeFrame* pShapeFrame, RGBQUAD* prgb );

// Dialog Data
	enum { IDD = IDD_MAP };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
};
