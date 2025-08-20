// U7ExplorerDoc.cpp : implementation of the CU7ExplorerDoc class
//

#include "stdafx.h"
#include "U7Explorer.h"
#include "MainFrm.h"
#include "U7ExplorerDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CU7ExplorerDoc

IMPLEMENT_DYNCREATE(CU7ExplorerDoc, CDocument)

BEGIN_MESSAGE_MAP(CU7ExplorerDoc, CDocument)
END_MESSAGE_MAP()


// CU7ExplorerDoc construction/destruction

CU7ExplorerDoc::CU7ExplorerDoc()
{
	// TODO: add one-time construction code here

}

CU7ExplorerDoc::~CU7ExplorerDoc()
{
}

void CU7ExplorerDoc::OnCloseDocument()
{
	// TODO: Add your specialized code here and/or call the base class
	//ShapesVgaBar()->m_lbShape.ResetContent();
	//FontsVgaBar()->m_lbShape.ResetContent();
	//GumpsVgaBar()->m_lbShape.ResetContent();
	//SpritesVgaBar()->m_lbShape.ResetContent();
	//ChunkBar()->m_lbChunk.ResetContent();

	CDocument::OnCloseDocument();
}

void CU7ExplorerDoc::DeleteContents()
{
	// TODO: Add your specialized code here and/or call the base class

	CDocument::DeleteContents();
}

BOOL CU7ExplorerDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	CFlexFile flex;
	flex.Open( ".\\STATIC\\U7SPEECH.SPC" );

	try
	{
		if ( !WorldMap().Init() )
			return FALSE;
	}
	catch ( exception& e )
	{
		AfxMessageBox( e.what() );
		return FALSE;
	}

	if ( !LoadPalette() )
		return FALSE;

	if ( !LoadXformTbl() )
		return FALSE;

	TimeQueue().Add( timeGetTime(), &WorldClock(), NULL );
	return TRUE;
}




// CU7ExplorerDoc serialization

void CU7ExplorerDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: add storing code here
	}
	else
	{
		// TODO: add loading code here
	}
}


// CU7ExplorerDoc diagnostics

#ifdef _DEBUG
void CU7ExplorerDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CU7ExplorerDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// CU7ExplorerDoc commands

bool CU7ExplorerDoc::LoadPalette()
{
    // Palette #'s in 'palettes.flx':
    const int PALETTE_DAY = 0;
	const int PALETTE_DUSK = 1;
	const int PALETTE_DAWN = 1;		 // Think this is it.
	const int PALETTE_NIGHT = 2;
	const int PALETTE_INVISIBLE = 3; // When Avatar is invisible.
	const int PALETTE_4 = 4;         // 4 looks just like #1.
	const int PALETTE_HAZE = 5;
	const int PALETTE_6 = 6;         // 6 looks a little brighter than #2.
	const int PALETTE_7 = 7;         // 7 is somewhat warmer.  Torch?
	const int PALETTE_RED = 8;       // Used when hit in combat.
	const int PALETTE_9 = 9;         // 9 has lots of black.
	const int PALETTE_LIGHTNING = 10;

	CFlexFile PalFlx;
	if ( !PalFlx.Open( ".\\STATIC\\PALETTES.FLX" ) ) {
		AfxMessageBox( _T("Couldn't open source file .\\STATIC\\PALETTES.FLX") );
		return false;
	}

	m_Pals.resize( PalFlx.ObjCount() );

	vector<PAL>::iterator palItr = m_Pals.begin(); 
	for ( int i = 0; palItr != m_Pals.end(); ++i, ++palItr )
	{
		if ( PalFlx.ObjSize(i) != 768 ) {
			palItr->count = -(LONG)PalFlx.ObjSize(i);
		}
		else {
			palItr->count = 256;
			BYTE* pby = (BYTE*)PalFlx.ObjData(i);
            for ( int c = 0; c < 256; c++ )	{
				BYTE red   = *pby++;
				BYTE green = *pby++;
				BYTE blue  = *pby++;
				
				if ( red   > 0 ) { red   <<= 2; red   |= 0x03; }
				if ( green > 0 ) { green <<= 2; green |= 0x03; }
				if ( blue  > 0 ) { blue  <<= 2; blue  |= 0x03; }
				
				palItr->colors[c].rgbBlue	= blue;
				palItr->colors[c].rgbGreen	= green;
				palItr->colors[c].rgbRed	= red;
			}
		}
	}

	return true;
}

bool CU7ExplorerDoc::LoadXformTbl()
{
	// XFORM.TBL
	CFlexFile ffXformTbl;
	if ( !ffXformTbl.Open( ".\\STATIC\\XFORM.TBL" ) ) {
		AfxMessageBox( _T("Couldn't open source file .\\STATIC\\XFORM.TBL") );
		return false;
	}

	// Transforms translucent colors 0xf4 through 0xfe.(10..0)
	extern BYTE	g_Xforms[20][256];

	int count = ffXformTbl.ObjCount();
	for ( int i = 0; i < 20; i++ ) {
		PBYTE p = ffXformTbl.ObjData(i);
		int   n = ffXformTbl.ObjSize(i);

		if ( p == NULL || n == 0 ) {
			continue;
		}
		ASSERT(n==256);

        memcpy( g_Xforms[i], p, n );
	}

	return true;
}

BOOL CU7ExplorerDoc::Tick()
{
	//DWORD dwCurTime = timeGetTime();
	//m_TimeQueue.Trigger(dwCurTime);
	return FALSE;
}

