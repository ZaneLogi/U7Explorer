#pragma once

#include "cdxCDynamicBar.h"
#include "afxwin.h"
#include "structs.h"

class CPalListBox : public CListBox
{
	virtual void MeasureItem( LPMEASUREITEMSTRUCT lpmis )
	{
		lpmis->itemHeight = 4 * 16 + 2;
	}

	virtual void DrawItem( LPDRAWITEMSTRUCT lpdis )
	{
		PAL* pPal = (PAL*)lpdis->itemData;

		COLORREF cr[2] = { 0x00FF8080, 0xC0C0C0 };
		int nLeft = lpdis->rcItem.left + 1;
		int nTop  = lpdis->rcItem.top + 1;
		CDC* pDC = CDC::FromHandle(lpdis->hDC);

		pDC->FillSolidRect( &lpdis->rcItem, cr[lpdis->itemID%2] );

        CString str;
		str.Format( _T("%d"), lpdis->itemID );

		CRect rc( &lpdis->rcItem );
		rc.left += 70;

		pDC->DrawText( str, &rc, DT_SINGLELINE|DT_VCENTER );

		if ( pPal->count != 256 )
			return;

		for ( int cy = 0; cy < 16; cy++ ) {
			for ( int cx = 0; cx < 16; cx++ ) {
				RGBQUAD* prgb = &pPal->colors[(cy<<4)+cx];
                pDC->FillSolidRect( nLeft + (cx<<2), nTop + (cy<<2), 4, 4,
					RGB( prgb->rgbRed, prgb->rgbGreen, prgb->rgbBlue ) );
			}
		}
	}
};

// CPaletteDlgBar dialog

class CPaletteDlgBar : public cdxCDynamicBarDlg
{
	DECLARE_DYNAMIC(CPaletteDlgBar)

public:
	CPaletteDlgBar(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPaletteDlgBar();

// Dialog Data
	enum { IDD = IDD_PALETTE_VIEW };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
	DECLARE_DYNAMIC_MAP()
public:
	vector<PAL>*	m_pPals;
	CPalListBox		m_lbPal;

	void CPaletteDlgBar::UpdateInfo( vector<PAL>* pPals );
};
