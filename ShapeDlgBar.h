#pragma once

#include "cdxCDynamicBar.h"
#include "afxwin.h"
#include "afxcmn.h"

#include "ShapeFile.h"
#include "ImageBuffer.h"
#include "structs.h"

class CShapeListBox : public CListBox
{
	BYTE		m_BitmapInfo[sizeof(BITMAPINFOHEADER)+sizeof(RGBQUAD)*256];
	HBITMAP		m_hBmp;
	PBYTE		m_pBits;
	ImageBuffer	m_Screen;
	int			m_nXTile;
	int			m_nYTile;
	int			m_nZTile;

	virtual void MeasureItem( LPMEASUREITEMSTRUCT lpMeasureItemStruct )
	{
		CShapeFrame* pFrame = (CShapeFrame*)lpMeasureItemStruct->itemData;
		BITMAPINFOHEADER* pbih = (BITMAPINFOHEADER*)m_BitmapInfo;

		if ( pbih->biWidth < pFrame->Width() || pbih->biHeight < pFrame->Height() )
		{
			while( pbih->biWidth < pFrame->Width() )
				pbih->biWidth <<= 1;
			while( pbih->biHeight < pFrame->Height() )
				pbih->biHeight <<= 1;

			::DeleteObject(m_hBmp);
			// re-create a new offscreen bitmap
			HDC hScreenDC = ::GetDC(NULL);
			m_hBmp = ::CreateDIBSection( hScreenDC, (BITMAPINFO*)m_BitmapInfo, DIB_RGB_COLORS, (VOID**)&m_pBits, NULL, 0 );
			::ReleaseDC(NULL,hScreenDC);

			ASSERT(m_hBmp != NULL && m_pBits != NULL);

            m_Screen.pbits	= m_pBits + (pbih->biHeight-1) * pbih->biWidth;
			m_Screen.pitch	= -pbih->biWidth;
			m_Screen.width	= pbih->biWidth;
			m_Screen.height	= pbih->biHeight;
		}

		lpMeasureItemStruct->itemHeight = pFrame->Height() >= 16 ? pFrame->Height()+2 : 18;
	}

	virtual void DrawItem( LPDRAWITEMSTRUCT lpdis )
	{
		int nDstX = lpdis->rcItem.left;
		int nDstY = lpdis->rcItem.top;

		COLORREF cr[2] = { 0x00FF8080, 0x00C0C0C0 };
		CDC::FromHandle(lpdis->hDC)->FillSolidRect( &lpdis->rcItem, cr[lpdis->itemID%2] );

		CShapeFrame* pFrame = (CShapeFrame*)lpdis->itemData;

		CString str;
		str.Format( _T("%d"), lpdis->itemID );

		CRect rc( &lpdis->rcItem );
		rc.left += pFrame->Width() + 2;

		CDC::FromHandle(lpdis->hDC)->DrawText( str, &rc, DT_SINGLELINE|DT_VCENTER );

		int w = pFrame->Width();
		int h = pFrame->Height();
		int x = pFrame->HotSpotX();
		int y = pFrame->HotSpotY();

		BITMAPINFOHEADER* pbih = (BITMAPINFOHEADER*)m_BitmapInfo;
		RECT rcClip = { 0, 0, pbih->biWidth, pbih->biHeight };

		HDC hMemDC = ::CreateCompatibleDC(NULL);
		HBITMAP hOldBmp = (HBITMAP)::SelectObject( hMemDC, m_hBmp );
		::PatBlt( hMemDC, 0, 0, pbih->biWidth, pbih->biHeight, BLACKNESS );

		pFrame->Draw( x, y, &m_Screen, &rcClip );

		::BitBlt( lpdis->hDC, nDstX, nDstY, w, h, hMemDC, 0, 0, SRCCOPY );
		::SelectObject( hMemDC, hOldBmp );
		::DeleteDC( hMemDC );

		::SelectObject( lpdis->hDC, ::GetStockObject(WHITE_PEN) );

		::MoveToEx( lpdis->hDC, nDstX, nDstY+y, NULL );
		::LineTo( lpdis->hDC, nDstX+x+3, nDstY+y );

		::MoveToEx( lpdis->hDC, nDstX+x, nDstY, NULL );
		::LineTo( lpdis->hDC, nDstX+x, nDstY+y+3 );

#if 0
		if ( m_nZTile > 0 ) {
			::MoveToEx( lpdis->hDC, nDstX+x, nDstY+y, NULL );
			::LineTo  ( lpdis->hDC, nDstX+x-4*m_nZTile, nDstY+y-4*m_nZTile );
			::LineTo  ( lpdis->hDC, nDstX+x-4*m_nZTile-8*m_nXTile, nDstY+y-4*m_nZTile );
			::LineTo  ( lpdis->hDC, nDstX+x           -8*m_nXTile, nDstY+y );

			::MoveToEx( lpdis->hDC, nDstX+x-4*m_nZTile, nDstY+y-4*m_nZTile, NULL );
			::LineTo  ( lpdis->hDC, nDstX+x-4*m_nZTile, nDstY+y-4*m_nZTile-8*m_nYTile );
			::LineTo  ( lpdis->hDC, nDstX+x           , nDstY+y           -8*m_nYTile );
		}
#endif
	}

public:
	CShapeListBox() : m_hBmp(0), m_pBits(0), m_nXTile(0), m_nYTile(0), m_nZTile(0)
	{
	}

	~CShapeListBox()
	{
		if ( m_hBmp )
			::DeleteObject(m_hBmp);
	}

	void Init(RGBQUAD* prgb)
	{
		memcpy( m_BitmapInfo + sizeof(BITMAPINFOHEADER), prgb, 1024 );
		BITMAPINFOHEADER* pbih = (BITMAPINFOHEADER*)m_BitmapInfo;

		pbih->biSize			= sizeof(BITMAPINFOHEADER);
		pbih->biWidth			= 256;
		pbih->biHeight			= 256;
		pbih->biPlanes			= 1;
		pbih->biBitCount		= 8;
		pbih->biCompression		= BI_RGB;
		pbih->biSizeImage		= 0;
		pbih->biXPelsPerMeter	= 0;
		pbih->biYPelsPerMeter	= 0;
		pbih->biClrUsed			= 0;
		pbih->biClrImportant	= 0;

		HDC hScreenDC = ::GetDC(NULL);
		m_hBmp = ::CreateDIBSection( hScreenDC, (BITMAPINFO*)m_BitmapInfo, DIB_RGB_COLORS, (VOID**)&m_pBits, NULL, 0 );
		::ReleaseDC(NULL,hScreenDC);

		m_Screen.pbits	= m_pBits + 255 * 256;
		m_Screen.pitch	= -256;
		m_Screen.width	= 256;
		m_Screen.height	= 256;
	}

	void SetInfo( int x, int y, int z )
	{
		m_nXTile = x;
		m_nYTile = y;
		m_nZTile = z;
	}
};

// CShapeDlgBar dialog

class CShapeDlgBar : public cdxCDynamicBarDlg
{
	DECLARE_DYNAMIC(CShapeDlgBar)

public:
	CShapeDlgBar(CWnd* pParent = NULL);   // standard constructor
	virtual ~CShapeDlgBar();

// Dialog Data
	enum { IDD = IDD_SHAPE_VIEW };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
	DECLARE_DYNAMIC_MAP()
public:
	CShapeFile*		m_pShapeFile;
	SHPINF*			m_pShapeInfo;
	CComboBox		m_cbGroup;
	CShapeListBox	m_lbShape;

	void UpdateInfo( CShapeFile* pFile, RGBQUAD* prgb, SHPINF* pInfo );
	virtual BOOL OnInitDialog();
	afx_msg void OnCbnSelchangeGroup();
	void SetGroup( int index );

};
