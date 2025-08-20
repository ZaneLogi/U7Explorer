#include "StdAfx.h"
#include "WorldView.h"
#include "WorldMap.h"

CWorldView CWorldView::sm_View;

CWorldView::CWorldView()
{
	m_ptOrigin.x = 0;
	m_ptOrigin.y = 0;

	m_szExtents.cx = 640;
	m_szExtents.cy = 480;

	m_pSignGump = NULL;
	m_pContainerGump = NULL;

	m_pConversation = NULL;
}

CWorldView::~CWorldView(void)
{
	if ( m_pSignGump )
		delete m_pSignGump;
	if ( m_pContainerGump )
		delete m_pContainerGump;

	// closed when in the conversation
	if ( m_pConversation != NULL ) {
		delete m_pConversation;
	}
}

CSignGump* CWorldView::OpenSignGump( int nShapeType )
{
	CloseContainerGump();

    if ( m_pSignGump )
		delete m_pSignGump;
	m_pSignGump = new CSignGump(nShapeType);
	return m_pSignGump;
}

void CWorldView::CloseSignGump()
{
	if ( m_pSignGump ) {
		delete m_pSignGump;
		m_pSignGump = NULL;
	}
}

CContainerGump* CWorldView::OpenContainerGump( int nShapeType )
{
	CloseSignGump();

	if ( m_pContainerGump )
		delete m_pContainerGump;
	m_pContainerGump = new CContainerGump(nShapeType);
	return m_pContainerGump;
}

void CWorldView::CloseContainerGump()
{
	if ( m_pContainerGump ) {
		delete m_pContainerGump;
		m_pContainerGump = NULL;
	}
}

void CWorldView::Paint( ImageBuffer* pib, RECT* prcClip )
{
	PaintMap( pib, m_ptOrigin.x, m_ptOrigin.y, prcClip );

	// clock
	const char* time = WorldClock().Time();
	int len = (int)strlen(time);
	Font(0).Paint( pib, prcClip, 0, 16, time, len );

	// position
	int xc = m_ptOrigin.x + m_szExtents.cx/2;
	int yc = m_ptOrigin.y + m_szExtents.cy/2;
	xc = (xc/8-933)/10;
	yc = (yc/8-1134)/10;
	char tmp[80];
	len = sprintf( tmp, " %d %s %d %s", abs(yc), yc < 0 ? "North" : "South", abs(xc), xc < 0 ? "West" : "East" );
	Font(0).Paint( pib, prcClip, 0, 32, tmp, len );

	if ( m_pSignGump ) {
		m_pSignGump->Paint( pib, prcClip );
	}

	if ( m_pContainerGump ) {
		m_pContainerGump->Paint( pib, prcClip );
	}

	if ( WorldView().m_pConversation ) {
		WorldView().m_pConversation->Paint( pib, prcClip, m_szExtents.cx/2-160, m_szExtents.cy/2-100 );
	}
}

void CWorldView::PaintMap( ImageBuffer* pib, int nMapOX, int nMapOY, RECT* prcClip )
{
	// (nMapOX, nMapOY) is placed at (prcClip->left, prcClip->top)
	int w = prcClip->right - prcClip->left;
	int h = prcClip->bottom - prcClip->top;

	ViewArea().left   = nMapOX;
	ViewArea().top    = nMapOY;
	ViewArea().right  = nMapOX + w;
	ViewArea().bottom = nMapOY + h;

	WorldMap().ReadAreaMap( nMapOX, nMapOY, w, h );

	int nAlignedOriginX = nMapOX - (nMapOX % c_chunksize);
	int nAlignedOriginY = nMapOY - (nMapOY % c_chunksize);

	int nStartChunkX = nAlignedOriginX / c_chunksize;
	int nStartChunkY = nAlignedOriginY / c_chunksize;

	int nChunksW = ((nMapOX - nAlignedOriginX) + (prcClip->right- prcClip->left) + (c_chunksize-1)) / c_chunksize;
	int nChunksH = ((nMapOY - nAlignedOriginY) + (prcClip->bottom- prcClip->top) + (c_chunksize-1)) / c_chunksize;

	int nEndChunkX = (nStartChunkX + (nChunksW + 1) + 1) % c_num_chunks; // wrap?
	int nEndChunkY = (nStartChunkY + (nChunksH + 1) + 1) % c_num_chunks;
    
	NextRenderSequence();

	// Paint all the flat scenery.
	for ( int chky = nStartChunkY, offy = prcClip->top + (nAlignedOriginY-nMapOY);
		chky != nEndChunkY;
		chky = INCR_CHUNK(chky), offy += c_chunksize )
	{
		for ( int chkx = nStartChunkX, offx = prcClip->left + (nAlignedOriginX-nMapOX);
			chkx != nEndChunkX;
			chkx = INCR_CHUNK(chkx), offx += c_chunksize )
		{
			WorldMap().m_pChunks[chky][chkx]->PaintBase( offx, offy, pib, prcClip );
		}
	}

	// Now the flat RLE terrain.
	for ( int chky = nStartChunkY, offy = prcClip->top + (nAlignedOriginY-nMapOY);
		chky != nEndChunkY;
		chky = INCR_CHUNK(chky), offy += c_chunksize )
	{
		for ( int chkx = nStartChunkX, offx = prcClip->left + (nAlignedOriginX-nMapOX);
			chkx != nEndChunkX;
			chkx = INCR_CHUNK(chkx), offx += c_chunksize )
		{
			WorldMap().m_pChunks[chky][chkx]->PaintTerrain( offx, offy, pib, prcClip );
		}
	}

	// Draw the chunks' objects diagonally NE.

	// part 1
	int tmp_stop_y = DECR_CHUNK(nStartChunkY);
	for ( int chky = nStartChunkY, offy = prcClip->top + (nAlignedOriginY-nMapOY);
		chky != nEndChunkY;
		chky = INCR_CHUNK(chky), offy += c_chunksize )
	{
		for ( int chkx = nStartChunkX, dy = chky, offx = prcClip->left + (nAlignedOriginX-nMapOX), y0 = offy;
			chkx != nEndChunkX && dy != tmp_stop_y;
			chkx = INCR_CHUNK(chkx), dy = DECR_CHUNK(dy), offx += c_chunksize, y0 -= c_chunksize )
		{
			WorldMap().m_pChunks[dy][chkx]->PaintComponents( offx, y0, pib, prcClip );
		}
	}

	// part 2
	int bottom_y = prcClip->top + (nAlignedOriginY-nMapOY) + c_chunksize * (nChunksH+1);

	for ( int chkx = INCR_CHUNK(nStartChunkX), offx = prcClip->left + (nAlignedOriginX-nMapOX) + c_chunksize;
		chkx != nEndChunkX;
		chkx = INCR_CHUNK(chkx), offx += c_chunksize )
	{
		for ( int dx = chkx, dy = DECR_CHUNK(nEndChunkY), x0 = offx, y0 = bottom_y;
            dx != nEndChunkX && dy != tmp_stop_y;
			dx = INCR_CHUNK(dx), dy = DECR_CHUNK(dy), x0 += c_chunksize, y0 -= c_chunksize )
		{
			WorldMap().m_pChunks[dy][dx]->PaintComponents( x0, y0, pib, prcClip );
		}
	}

}
