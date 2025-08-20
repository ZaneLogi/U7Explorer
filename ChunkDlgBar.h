#pragma once

#include "cdxCDynamicBar.h"

#include "structs.h"
#include "ShapeFile.h"
#include "ImageBuffer.h"
#include "afxwin.h"

class CChunkListBox : public CListBox
{
	BYTE		m_BitmapInfo[sizeof(BITMAPINFOHEADER)+sizeof(RGBQUAD)*256];
	HBITMAP		m_hBmp;
	PBYTE		m_pBits;
	ImageBuffer	m_Screen;
	CShapeFile* m_pShapeFile;

	virtual void MeasureItem( LPMEASUREITEMSTRUCT lpmis )
	{
		lpmis->itemHeight = c_chunksize + 2;
	}

	virtual void DrawItem( LPDRAWITEMSTRUCT lpdis )
	{
		COLORREF cr[2] = { 0x00FF8080, 0x00C0C0C0 };
		CDC* pDC = CDC::FromHandle(lpdis->hDC);
		pDC->FillSolidRect( &lpdis->rcItem, cr[lpdis->itemID%2] );

		CString str;
		str.Format( _T("%d"), lpdis->itemID );

		CRect rc( &lpdis->rcItem );
		rc.left += c_chunksize + 2;

		pDC->DrawText( str, &rc, DT_SINGLELINE|DT_VCENTER );

		BITMAPINFOHEADER* pbih = (BITMAPINFOHEADER*)m_BitmapInfo;
		RECT rcClip = { 0, 0, pbih->biWidth, pbih->biHeight };

		HDC hMemDC = ::CreateCompatibleDC(NULL);
		HBITMAP hOldBmp = (HBITMAP)::SelectObject( hMemDC, m_hBmp );
		::PatBlt( hMemDC, 0, 0, pbih->biWidth, pbih->biHeight, BLACKNESS );

		PU7CHUNK pChunk = (PU7CHUNK)lpdis->itemData;
		for ( int y = 0, y0 = 7; y < c_tiles_per_chunk; y++, y0 += c_tilesize ) {
			SHAPEID* pID = &pChunk[y][0];
			for ( int x = 0, x0 = 7; x < c_tiles_per_chunk; x++, x0 += c_tilesize ) {
				m_pShapeFile->Draw( pID->type, pID->frame, x0, y0, &m_Screen, &rcClip );
				pID++;
			}
		}

		int nDstX = lpdis->rcItem.left + 1;
		int nDstY = lpdis->rcItem.top + 1;

		::BitBlt( lpdis->hDC, nDstX, nDstY, pbih->biWidth, pbih->biHeight, hMemDC, 0, 0, SRCCOPY );
		::SelectObject( hMemDC, hOldBmp );
		::DeleteDC( hMemDC );
	}

public:
	CChunkListBox() : m_hBmp(0), m_pBits(0)
	{
	}

	~CChunkListBox()
	{
		if ( m_hBmp )
			::DeleteObject(m_hBmp);
	}

	void Init( CShapeFile* pShapeFile, RGBQUAD* prgb )
	{
		m_pShapeFile = pShapeFile;

		memcpy( m_BitmapInfo + sizeof(BITMAPINFOHEADER), prgb, 1024 );
		BITMAPINFOHEADER* pbih = (BITMAPINFOHEADER*)m_BitmapInfo;

		pbih->biSize			= sizeof(BITMAPINFOHEADER);
		pbih->biWidth			= c_chunksize;
		pbih->biHeight			= c_chunksize;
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

		m_Screen.pbits	= m_pBits + (c_chunksize-1) * c_chunksize;
		m_Screen.pitch	= -c_chunksize;
		m_Screen.width	= c_chunksize;
		m_Screen.height	= c_chunksize;
	}

};

// CChunkDlgBar dialog

class CChunkDlgBar : public cdxCDynamicBarDlg
{
	DECLARE_DYNAMIC(CChunkDlgBar)

public:
	CChunkDlgBar(CWnd* pParent = NULL);   // standard constructor
	virtual ~CChunkDlgBar();

// Dialog Data
	enum { IDD = IDD_CHUNK_VIEW };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
	DECLARE_DYNAMIC_MAP()
public:
	CChunkListBox	m_lbChunk;
	PU7CHUNKS		m_pChunks;

	void UpdateInfo( CShapeFile* pFile, RGBQUAD* prgb, PU7CHUNKS pChunks );
	afx_msg void OnTimer(UINT nIDEvent);
};
