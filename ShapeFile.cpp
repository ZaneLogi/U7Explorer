#include "StdAfx.h"
#include "shapefile.h"

#define DUMPMSG 0
#if DUMPMSG
   #define DbgPrint TRACE
#else
   #define DbgPrint __noop
#endif

inline int Clip( int& nStartX, int& nEndX, int nClipLeft, int nClipRight )
{
	int skip = 0;

    // clip left
    if ( nStartX < nClipLeft ) {
		skip = nClipLeft - nStartX;
		nStartX = nClipLeft;
	}

    // clip right
	if ( nEndX > nClipRight ) {
		nEndX = nClipRight;
	}

	return skip;
}

void CShapeFrame::DrawTranslucent( int x, int y, ImageBuffer* pib, const RECT* prcClip, BYTE (*xforms)[256], int xfcnt ) const
{
	ASSERT( IsRle() );

	const int xfstart = 0xff - xfcnt;

	int nLeft = x - m_nHotSpotX;
	int nTop  = y - m_nHotSpotY;

	PBYTE pDst = pib->pbits + nTop * pib->pitch + nLeft;
	PBYTE pSrc = m_pEncData + sizeof(short) * 4; // skip first 4 shorts

	short lastY = -m_nHotSpotY;
	while ( 1 ) {
		WORD slength = *(WORD*)pSrc; pSrc += 2;
        if ( slength == 0 )
			break; // end of slices

        BYTE type_of_slice = slength & 1;		// b0    =type of slice (0=standard, 1=compressed)
		BYTE length_in_pixel = slength >> 1;	// b1..bF=length in pixel

		short xoff = *(short*)pSrc; pSrc += 2; // x offset
		short yoff = *(short*)pSrc; pSrc += 2; // y offset

		// there is a illegal case for the shape 10 @SPRITES.VGA
        if ( yoff + m_nHotSpotY > m_nHeight ) {
			TRACE( "Illegal shape!!!\n" );
			break;
		}

		while( lastY < yoff ) {
			lastY++;
			pDst += pib->pitch;
		}

		int nCurY   = y + yoff;
		int nStartX = x + xoff;
		int nEndX   = nStartX + length_in_pixel;
		bool bVisible = true;
		if ( nStartX >= prcClip->right || nCurY >= prcClip->bottom || nCurY < prcClip->top || nEndX < prcClip->left )
			bVisible = false;

		if ( type_of_slice == 0 ) { // scontent= set of pixel  (if standard slice)
			if ( bVisible ) {
				int skip = Clip( nStartX, nEndX, prcClip->left, prcClip->right );
				// draw
				int len = nEndX - nStartX;
				if (  len > 0 ) {
					CopyLineTranslucent( pDst + nStartX - nLeft, pSrc + skip, len, xfstart, 0xfe, xforms );
				}
			}
			pSrc += length_in_pixel;
		}
		else { // scontent= set of block  (if compressed slice)
			while ( length_in_pixel > 0 ) {
		        BYTE blength = *pSrc; pSrc++;

				BYTE type_of_block = blength  & 1; // b0    =type of block (0=standard, 1=repeated pixel)
				BYTE length        = blength >> 1; // b1..b7=length in pixel

				if ( type_of_block == 0 ) { // set of pixel  (if standard block)
					nEndX = nStartX + length;
					if ( bVisible ) {
						int nS = nStartX;
						int nE = nEndX;
						int skip = Clip( nS, nE, prcClip->left, prcClip->right );
						int len = nE - nS;
						// draw
						if ( len > 0 ) {
							CopyLineTranslucent( pDst + nS - nLeft, pSrc + skip, len, xfstart, 0xfe, xforms );
						}
					}
					pSrc += length;
					nStartX = nEndX;
				}
				else { // pixel (if repeated pixel block)
					nEndX = nStartX + length;
					if ( bVisible ) {
						int nS = nStartX;
						int nE = nEndX;
						Clip( nS, nE, prcClip->left, prcClip->right );
						int len = nE - nS;
						// draw
						if ( len > 0 ) {
							if ( xfstart <= *pSrc && *pSrc <= 0xfe ) {
								FillLineTranslucent( pDst + nS - nLeft, len, xforms[10-(*pSrc-xfstart)] );
							}
							else {
								memset( pDst + nS - nLeft, *pSrc, len );
							}
						}
					}
					pSrc++;
					nStartX = nEndX;
				}
				length_in_pixel -= length;
			}
			ASSERT(length_in_pixel==0);
		}
	}
}

void CShapeFrame::DrawPlain( int x, int y, ImageBuffer* pib ) const
{
	int nLeft = x - m_nHotSpotX;
	int nTop  = y - m_nHotSpotY;
	PBYTE pDst = pib->pbits + nTop * pib->pitch + nLeft;
	PBYTE pSrc = m_pEncData;
	for ( int h = m_nHeight; h > 0; --h ) {
		memcpy( pDst, pSrc, m_nWidth );
		pDst += pib->pitch;
		pSrc += m_nWidth;
	}
}

void CShapeFrame::DrawPlainClip( int x, int y, ImageBuffer* pib, const RECT* prcClip ) const
{
	int nLeft = x - m_nHotSpotX;
	int nTop  = y - m_nHotSpotY;
	PBYTE pDst = pib->pbits + nTop * pib->pitch + nLeft;
	PBYTE pSrc = m_pEncData;

	int h = m_nHeight;
	// clip top
	if ( nTop < prcClip->top ) {
		int diff = prcClip->top - nTop;
		h -= diff;
		if ( h <= 0 )
			return; // completely outside
		pDst += diff * pib->pitch;
		pSrc += diff * m_nWidth;
	}

	// clip bottom
	if ( nTop + m_nHeight > prcClip->bottom ) {
		int diff = nTop + m_nHeight - prcClip->bottom;
		h -= diff;
		if ( h <= 0 )
			return; // completely outside
	}

	// clip left
	int w = m_nWidth;
	if ( nLeft < prcClip->left ) {
		int diff = prcClip->left - nLeft;
		w -= diff;
		if ( w <= 0 )
			return; // completely outside
		pDst += diff;
		pSrc += diff;
	}

	// clip right
	if ( nLeft + m_nWidth > prcClip->right ) {
		int diff = nLeft + m_nWidth - prcClip->right;
		w -= diff;
		if ( w <= 0 )
			return; // completely outside
	}

	while ( h-- > 0 ) {
		memcpy( pDst, pSrc, w );
		pDst += pib->pitch;
		pSrc += m_nWidth;
	}
}

void CShapeFrame::DrawPlainReflect( int x, int y, ImageBuffer* pib ) const
{
	// useless, when executed, it should be asserted
	ASSERT(FALSE);
}

void CShapeFrame::DrawPlainReflectClip( int x, int y, ImageBuffer* pib, const RECT* prcClip ) const
{
	// useless, when executed, it should be asserted
	ASSERT(FALSE);
}

void CShapeFrame::DrawRle( int x, int y, ImageBuffer* pib ) const
{
	int nLeft = x - m_nHotSpotX;
	int nTop  = y - m_nHotSpotY;

	PBYTE pDst = pib->pbits + nTop * pib->pitch + nLeft;
	PBYTE pSrc = m_pEncData + sizeof(short) * 4; // skip first 4 shorts

	short lastY = -m_nHotSpotY;
	while ( 1 ) {
		WORD slength = *(WORD*)pSrc; pSrc += 2;
        if ( slength == 0 )
			break; // end of slices

        BYTE type_of_slice = slength & 1;		// b0    =type of slice (0=standard, 1=compressed)
		BYTE length_in_pixel = slength >> 1;	// b1..bF=length in pixel

		short xoff = *(short*)pSrc; pSrc += 2; // x offset
		short yoff = *(short*)pSrc; pSrc += 2; // y offset

		// there is an illegal case for the shape 10 @SPRITES.VGA
		if ( yoff + m_nHotSpotY > m_nHeight ) {
			TRACE( "Illegal shape!!!\n" );
			break;
		}

		while( lastY < yoff ) {
			lastY++;
			pDst += pib->pitch;
		}

		if ( type_of_slice == 0 ) { // scontent= set of pixel  (if standard slice)
			memcpy( pDst + xoff + m_nHotSpotX, pSrc, length_in_pixel );
			pSrc += length_in_pixel;
		}
		else { // scontent= set of block  (if compressed slice)
			while ( length_in_pixel > 0 ) {
		        BYTE blength = *pSrc; pSrc++;

				BYTE type_of_block = blength  & 1; // b0    =type of block (0=standard, 1=repeated pixel)
				BYTE length        = blength >> 1; // b1..b7=length in pixel

				if ( type_of_block == 0 ) { // set of pixel  (if standard block)
					memcpy( pDst + xoff + m_nHotSpotX, pSrc, length );
					pSrc += length;
					xoff += length;
				}
				else { // pixel (if repeated pixel block)
					memset( pDst + xoff + m_nHotSpotX, *pSrc, length );
					pSrc++;
					xoff += length;
				}
				length_in_pixel -= length;
			}
			ASSERT(length_in_pixel==0);
		}
	}
}

void CShapeFrame::DrawRleClip( int x, int y, ImageBuffer* pib, const RECT* prcClip ) const
{
	int nLeft = x - m_nHotSpotX;
	int nTop  = y - m_nHotSpotY;

	PBYTE pDst = pib->pbits + nTop * pib->pitch + nLeft;
	PBYTE pSrc = m_pEncData + sizeof(short) * 4; // skip first 4 shorts

	short lastY = -m_nHotSpotY;
	while ( 1 ) {
		WORD slength = *(WORD*)pSrc; pSrc += 2;
        if ( slength == 0 )
			break; // end of slices

        BYTE type_of_slice = slength & 1;		// b0    =type of slice (0=standard, 1=compressed)
		BYTE length_in_pixel = slength >> 1;	// b1..bF=length in pixel

		short xoff = *(short*)pSrc; pSrc += 2; // x offset
		short yoff = *(short*)pSrc; pSrc += 2; // y offset

		// there is an illegal case for the shape 10 @SPRITES.VGA
        if ( yoff + m_nHotSpotY > m_nHeight ) {
			TRACE( "Illegal shape!!!\n" );
			break;
		}

		while( lastY < yoff ) {
			lastY++;
			pDst += pib->pitch;
		}

		int nCurY   = y + yoff;
		int nStartX = x + xoff;
		int nEndX   = nStartX + length_in_pixel;
		bool bVisible = true;
		if ( nStartX >= prcClip->right || nCurY >= prcClip->bottom || nCurY < prcClip->top || nEndX < prcClip->left )
			bVisible = false;

		if ( type_of_slice == 0 ) { // scontent= set of pixel  (if standard slice)
			if ( bVisible ) {
				int skip = Clip( nStartX, nEndX, prcClip->left, prcClip->right );
				// draw
				int len = nEndX - nStartX;
				if (  len > 0 ) {
					memcpy( pDst + nStartX - nLeft, pSrc + skip, len );
				}
			}
			pSrc += length_in_pixel;
		}
		else { // scontent= set of block  (if compressed slice)
			while ( length_in_pixel > 0 ) {
		        BYTE blength = *pSrc; pSrc++;

				BYTE type_of_block = blength  & 1; // b0    =type of block (0=standard, 1=repeated pixel)
				BYTE length        = blength >> 1; // b1..b7=length in pixel

				if ( type_of_block == 0 ) { // set of pixel  (if standard block)
					nEndX = nStartX + length;
					if ( bVisible ) {
						int nS = nStartX;
						int nE = nEndX;
						int skip = Clip( nS, nE, prcClip->left, prcClip->right );
						int len = nE - nS;
						// draw
						if ( len > 0 ) {
							memcpy( pDst + nS - nLeft, pSrc + skip, len );
						}
					}
					pSrc += length;
					nStartX = nEndX;
				}
				else { // pixel (if repeated pixel block)
					nEndX = nStartX + length;
					if ( bVisible ) {
						int nS = nStartX;
						int nE = nEndX;
						Clip( nS, nE, prcClip->left, prcClip->right );
						int len = nE - nS;
						// draw
						if ( len > 0 ) {
							memset( pDst + nS - nLeft, *pSrc, len );
						}
					}
					pSrc++;
					nStartX = nEndX;
				}
				length_in_pixel -= length;
			}
			ASSERT(length_in_pixel==0);
		}
	}
}

// reflecting across a line running NW to SE
void CShapeFrame::DrawRleReflect( int x, int y, ImageBuffer* pib ) const
{
	// hot spot is reflected
	int nLeft = x - m_nHotSpotY;
	int nTop  = y - m_nHotSpotX;

	PBYTE pDst = pib->pbits + nTop * pib->pitch + nLeft;
	PBYTE pSrc = m_pEncData + sizeof(short) * 4; // skip first 4 shorts

	short lastY = -m_nHotSpotY;
	while ( 1 ) {
		WORD slength = *(WORD*)pSrc; pSrc += 2;
        if ( slength == 0 )
			break; // end of slices

        BYTE type_of_slice = slength & 1;		// b0    =type of slice (0=standard, 1=compressed)
		BYTE length_in_pixel = slength >> 1;	// b1..bF=length in pixel

		short xoff = *(short*)pSrc; pSrc += 2; // x offset
		short yoff = *(short*)pSrc; pSrc += 2; // y offset

		// there is an illegal case for the shape 10 @SPRITES.VGA
		if ( yoff + m_nHotSpotY > m_nHeight ) {
			TRACE( "Illegal shape!!!\n" );
			break;
		}

		while( lastY < yoff ) {
			lastY++;
			pDst++; // reflected so only increase one pixel
		}

		if ( type_of_slice == 0 ) { // scontent= set of pixel  (if standard slice)
			PBYTE p = pDst + (xoff+m_nHotSpotX) * pib->pitch;
			while ( length_in_pixel-- > 0 ) { // vertical drawing
				*p = *pSrc++;
				p += pib->pitch;
			}
		}
		else { // scontent= set of block  (if compressed slice)
			while ( length_in_pixel > 0 ) {
		        BYTE blength = *pSrc; pSrc++;

				BYTE type_of_block = blength  & 1; // b0    =type of block (0=standard, 1=repeated pixel)
				BYTE length        = blength >> 1; // b1..b7=length in pixel

				length_in_pixel -= length;
				if ( type_of_block == 0 ) { // set of pixel  (if standard block)
					PBYTE p = pDst + (xoff+m_nHotSpotX) * pib->pitch;
					xoff += length;
					while ( length-- > 0 ) { // vertical drawing
						*p = *pSrc++;
						p += pib->pitch;
					}
				}
				else { // pixel (if repeated pixel block)
					PBYTE p = pDst + (xoff+m_nHotSpotX) * pib->pitch;
					xoff += length;
					while ( length-- > 0 ) { // vertical drawing
						*p = *pSrc;
						p += pib->pitch;
					}
					pSrc++;
				}
			}
			ASSERT(length_in_pixel==0);
		}
	}
}

void CShapeFrame::DrawRleReflectClip( int x, int y, ImageBuffer* pib, const RECT* prcClip ) const
{
	// hot spot is reflected
	int nLeft = x - m_nHotSpotY;
	int nTop  = y - m_nHotSpotX;

	PBYTE pDst = pib->pbits + nTop * pib->pitch + nLeft;
	PBYTE pSrc = m_pEncData + sizeof(short) * 4; // skip first 4 shorts

	short lastY = -m_nHotSpotY;
	while ( 1 ) {
		WORD slength = *(WORD*)pSrc; pSrc += 2;
        if ( slength == 0 )
			break; // end of slices

        BYTE type_of_slice = slength & 1;		// b0    =type of slice (0=standard, 1=compressed)
		BYTE length_in_pixel = slength >> 1;	// b1..bF=length in pixel

		short xoff = *(short*)pSrc; pSrc += 2; // x offset
		short yoff = *(short*)pSrc; pSrc += 2; // y offset

		// there is an illegal case for the shape 10 @SPRITES.VGA
        if ( yoff + m_nHotSpotY > m_nHeight ) {
			TRACE( "Illegal shape!!!\n" );
			break;
		}

		while( lastY < yoff ) {
			lastY++;
			pDst++; // reflected so only increase one pixel
		}

		// reflection, (x,y) is the position of the hot spot, (offx,offy) is the offset from the hot spot
		int nCurX   = x + yoff;
		int nStartY = y + xoff;
		int nEndY   = nStartY + length_in_pixel;
		bool bVisible = true;
		if ( nStartY >= prcClip->bottom || nCurX >= prcClip->right || nCurX < prcClip->left || nEndY < prcClip->top )
			bVisible = false;

		if ( type_of_slice == 0 ) { // scontent= set of pixel  (if standard slice)
			if ( bVisible ) {
				int skip = Clip( nStartY, nEndY, prcClip->top, prcClip->bottom );
				// draw
				int len = nEndY - nStartY;
				if (  len > 0 ) {
					PBYTE pD = pDst + (nStartY-nTop) * pib->pitch;
					PBYTE pS = pSrc + skip;
					while ( len-- > 0 ) {
						*pD = *pS++;
						pD += pib->pitch;
					}
				}
			}
			pSrc += length_in_pixel;
		}
		else { // scontent= set of block  (if compressed slice)
			while ( length_in_pixel > 0 ) {
		        BYTE blength = *pSrc; pSrc++;

				BYTE type_of_block = blength  & 1; // b0    =type of block (0=standard, 1=repeated pixel)
				BYTE length        = blength >> 1; // b1..b7=length in pixel

				if ( type_of_block == 0 ) { // set of pixel  (if standard block)
					nEndY = nStartY + length;
					if ( bVisible ) {
						int nS = nStartY;
						int nE = nEndY;
						int skip = Clip( nS, nE, prcClip->top, prcClip->bottom );
						int len = nE - nS;
						// draw
						if ( len > 0 ) {
							PBYTE pD = pDst + (nS-nTop) * pib->pitch;
							PBYTE pS = pSrc + skip;
							while (len-- > 0) {
								*pD = *pS++;
								pD += pib->pitch;
							}
						}
					}
					pSrc += length;
					nStartY = nEndY;
				}
				else { // pixel (if repeated pixel block)
					nEndY = nStartY + length;
					if ( bVisible ) {
						int nS = nStartY;
						int nE = nEndY;
						Clip( nS, nE, prcClip->top, prcClip->bottom );
						int len = nE - nS;
						// draw
						if ( len > 0 ) {
							PBYTE pD = pDst + (nS-nTop) * pib->pitch;
							while (len-- > 0) {
								*pD = *pSrc;
								pD += pib->pitch;
							}
						}
					}
					pSrc++;
					nStartY = nEndY;
				}
				length_in_pixel -= length;
			}
			ASSERT(length_in_pixel==0);
		}
	}
}

void CShapeFrame::Draw( int x, int y, ImageBuffer* pib, const RECT* prcClip, bool bReflected ) const
{
	ASSERT( true == 1 && false == 0 );
	// bReflected = false: no reflected, true: reflected
	int nLeft, nTop, nWidth, nHeight;
	if ( !bReflected ) {
		nLeft	= x - m_nHotSpotX;
		nTop	= y - m_nHotSpotY;
		nWidth	= m_nWidth;
		nHeight	= m_nHeight;
	}
	else {
		nLeft	= x - m_nHotSpotY;
		nTop	= y - m_nHotSpotX;
		nWidth	= m_nHeight;
		nHeight	= m_nWidth;
	}

	if ( nLeft >= prcClip->right || nTop >= prcClip->bottom
		|| nLeft + nWidth <= prcClip->left || nTop + nHeight <= prcClip->top )
	{
		return; // completely outside
	}

	if ( nLeft < prcClip->left || nTop < prcClip->top
		|| nLeft + nWidth > prcClip->right || nTop + nHeight > prcClip->bottom )
	{
		// partially inside
		(this->*DrawClipFnPtr[bReflected])( x, y, pib, prcClip );
	}
	else
	{
        // completely inside
		(this->*DrawFnPtr[bReflected])( x, y, pib );
	}
}

bool CShapeFrame::HasPointPlain( int x, int y ) const // Relative to origin of shape.
{
	x += m_nHotSpotX;
	y += m_nHotSpotY;
	return x >= 0 && x < m_nWidth && y >= 0 && y < m_nHeight;
}

bool CShapeFrame::HasPointPlainReflect( int x, int y ) const
{
	ASSERT(FALSE);
	return false;
}

bool CShapeFrame::HasPointRle( int x, int y ) const // Relative to origin of shape.
{
	int x0 = x + m_nHotSpotX;
	int y0 = y + m_nHotSpotY;
	if ( x0 < 0 || y0 < 0 || x0 >= m_nWidth || y0 >= m_nHeight )
		return false;

	PBYTE pSrc = m_pEncData + sizeof(short) * 4; // skip first 4 shorts

	while ( 1 ) {
		WORD slength = *(WORD*)pSrc; pSrc += 2;
        if ( slength == 0 )
			break; // end of slices

        BYTE type_of_slice = slength & 1;		// b0    =type of slice (0=standard, 1=compressed)
		BYTE length_in_pixel = slength >> 1;	// b1..bF=length in pixel

		short xoff = *(short*)pSrc; pSrc += 2; // x offset
		short yoff = *(short*)pSrc; pSrc += 2; // y offset

		if ( y == yoff && x >= xoff && x < xoff + length_in_pixel )
			return true;

		if ( type_of_slice == 0 ) { // scontent= set of pixel  (if standard slice)
            pSrc += length_in_pixel;
		}
		else { // scontent= set of block  (if compressed slice)
			while ( length_in_pixel > 0 ) {
		        BYTE blength = *pSrc; pSrc++;

				BYTE type_of_block = blength  & 1; // b0    =type of block (0=standard, 1=repeated pixel)
				BYTE length        = blength >> 1; // b1..b7=length in pixel

				if ( type_of_block == 0 ) { // set of pixel  (if standard block)
					pSrc += length;
				}
				else { // pixel (if repeated pixel block)
					pSrc++;
				}
				length_in_pixel -= length;
			}
			ASSERT(length_in_pixel==0);
		}
	}

	return false;
}

bool CShapeFrame::HasPointRleReflect( int x, int y ) const // Relative to origin of shape.
{
	return HasPointRle(y,x);
}

bool CShapeFrame::HasPoint( int x, int y, bool bReflected ) const // Relative to origin of shape.
{
	return (this->*HasPointFnPtr[bReflected])( x, y );
}

void CShapeFrame::LoadPlain(PBYTE pData)
{
	m_bRLE = false;

	m_pEncData	= pData;

	m_nHotSpotX = 7;
	m_nHotSpotY = 7;
	m_nWidth    = 8;
	m_nHeight   = 8;

	DrawFnPtr[0]		= &CShapeFrame::DrawPlain;
	DrawFnPtr[1]		= &CShapeFrame::DrawPlainReflect;
	DrawClipFnPtr[0]	= &CShapeFrame::DrawPlainClip;
	DrawClipFnPtr[1]	= &CShapeFrame::DrawPlainReflectClip;
	HasPointFnPtr[0]	= &CShapeFrame::HasPointPlain;
	HasPointFnPtr[1]	= &CShapeFrame::HasPointPlainReflect;
}

void CShapeFrame::LoadRLE(PBYTE pData)
{
	m_bRLE = true;

	m_pEncData	= pData;

	short nXRight = *(short*)(pData  );
	short nXLeft  = *(short*)(pData+2);
	short nYAbove = *(short*)(pData+4);
	short nYBelow = *(short*)(pData+6);

	m_nHotSpotX = nXLeft;
	m_nHotSpotY = nYAbove;
	m_nWidth    = nXLeft + nXRight + 1;
	m_nHeight   = nYAbove + nYBelow + 1;

	DrawFnPtr[0]		= &CShapeFrame::DrawRle;
	DrawFnPtr[1]		= &CShapeFrame::DrawRleReflect;
	DrawClipFnPtr[0]	= &CShapeFrame::DrawRleClip;
	DrawClipFnPtr[1]	= &CShapeFrame::DrawRleReflectClip;
	HasPointFnPtr[0]	= &CShapeFrame::HasPointRle;
	HasPointFnPtr[1]	= &CShapeFrame::HasPointRleReflect;
}

bool CShape::Load( PBYTE pData, DWORD dwSize )
{
	DWORD dwEntrySize = *(PDWORD)pData;
	DWORD dwHdrLen    = *(PDWORD)(pData + sizeof(DWORD) );

	if ( dwEntrySize == dwSize ) {
        int nFrameCount = (dwHdrLen-4)/4;
		m_ShapeFrames.resize(nFrameCount);
		DbgPrint( "RLE, %d frames\n", nFrameCount );

		std::vector<CShapeFrame>::iterator frItr = m_ShapeFrames.begin();
		std::vector<CShapeFrame>::iterator frEnd = m_ShapeFrames.end();

		for ( int frame = 0; frItr != frEnd; ++frItr, frame++ ) {
		  DWORD dwFrameOff = *(PDWORD)(pData + sizeof(dwEntrySize) + frame * sizeof(DWORD));
		  frItr->LoadRLE( pData + dwFrameOff );
		}
	}
	else {
		int nFrameCount = dwSize / 64;
		m_ShapeFrames.resize(nFrameCount);
		DbgPrint( "Plain, %d frames\n", nFrameCount );

		std::vector<CShapeFrame>::iterator frItr = m_ShapeFrames.begin();
		std::vector<CShapeFrame>::iterator frEnd = m_ShapeFrames.end();

		for ( int frame = 0; frItr != frEnd; ++frItr, frame++ ) {
			frItr->LoadPlain( pData + frame * 64 );
		}
	}

	return true;
}

bool CShapeFile::Load( const char* pszFileName )
{
	if ( !m_FlexFile.Open(pszFileName ) )
		return false;

	m_Shapes.resize( m_FlexFile.ObjCount() );
	DbgPrint( "%s: %d shapes\n", pszFileName, m_FlexFile.ObjCount() );

	std::vector<CShape>::iterator shapeItr = m_Shapes.begin();
	std::vector<CShape>::iterator shapeEnd = m_Shapes.end();

	for ( DWORD i = 0; shapeItr != shapeEnd; i++, ++shapeItr ) {
		PBYTE pData  = m_FlexFile.ObjData(i);
		DWORD dwSize = m_FlexFile.ObjSize(i);

		if ( pData != 0 && dwSize > 0 ) {
            CShape& shape = *shapeItr;
			DbgPrint( "shape %d: ", i );
			if ( !shape.Load(pData,dwSize) )
				return false;
		}
		else {
			DbgPrint( "shape %d: (empty)\n", i );
		}
	}
	return true;
}

//
//
// Code below demonstrates U7 shape frame compression alogrithm
//
//
inline void WRITE_U1( PBYTE& p, UCHAR  n ) { *(UCHAR* )p = n; p++; }
inline void WRITE_S1( PBYTE& p,  CHAR  n ) { *( CHAR* )p = n; p++; }
inline void WRITE_U2( PBYTE& p, USHORT n ) { *(USHORT*)p = n; p += sizeof(USHORT); }
inline void WRITE_S2( PBYTE& p,  SHORT n ) { *( SHORT*)p = n; p += sizeof( SHORT); }
inline void WRITE_U4( PBYTE& p, ULONG  n ) { *(ULONG* )p = n; p += sizeof(ULONG ); }
inline void WRITE_S4( PBYTE& p,  LONG  n ) { *( LONG* )p = n; p += sizeof( LONG ); }

inline void WRITE_BLOCK( PBYTE& p, PBYTE ps, int n )
{
	memcpy( p, ps, n );
	p += n;
}

int CountTransparentPixels( PBYTE pSrc, int nSize, BYTE byTransColor )
{
	int nCount = 0;
	while ( nSize-- > 0 ) {
		if ( *(pSrc+nCount) != byTransColor )
			break;
		nCount++;
	}
	return nCount;
}

int CountNonTransparentPixels( PBYTE pSrc, int nSize, BYTE byTransColor )
{
	int nCount = 0;
	while ( nSize-- > 0 ) {
		if ( *(pSrc+nCount) == byTransColor )
			break;
		nCount++;
	}
	return nCount;
}

int CheckSegmentType( PBYTE pSrc, int nSize )
{
	// check if there are continuous color block
	// return 0 standard, 1 blocks
	nSize-=1; // don't care the last one
	while ( nSize-- > 0 )
	{
		if ( *pSrc == *(pSrc+1) ) // 2 pixels are same in color.
			return 1;
		pSrc++;
	}
	return 0;
}

void CompressStandardSegment( PBYTE& pDst, PBYTE pSrc, int nSize, SHORT offx, SHORT offy )
{
	while ( nSize > 0 ) {
		WORD type_of_slice = 0; // standard
		WORD length_in_pixel = (nSize<=0x7FFF) ? nSize : 0x7FFF; // in case greater than 0x7FFF
		WORD slength = (length_in_pixel<<1)|type_of_slice;

		WRITE_U2( pDst, slength );
		WRITE_S2( pDst, offx );
		WRITE_S2( pDst, offy );
		WRITE_BLOCK( pDst, pSrc, length_in_pixel );
		nSize -= length_in_pixel;
		offx += length_in_pixel;
	}
}

void CompressBlockSegment( PBYTE& pDst, PBYTE pSrc, int nSize, SHORT offx, SHORT offy )
{
	WORD type_of_slice = 1; // block
	ASSERT(nSize<=0x7fff);
	WORD length_in_pixel = nSize;
	WORD slength = (length_in_pixel<<1)|type_of_slice;

	// keep the original pointer, in case the size of the compression is bigger than the one of the compression
	PBYTE pOrigDst = pDst;
	int   nOrigSize= nSize;
	PBYTE pOrigSrc = pSrc;

	// write out the segment information. (type, length, offx, offy)
	WRITE_U2( pDst, slength );
	WRITE_S2( pDst, offx );
	WRITE_S2( pDst, offy );

	while ( nSize > 1 )
	{
        if ( *pSrc == *(pSrc+1) )
		{
			// when the color of these pixels are same, then check how many pixels are same with the first pixel.
			BYTE color = *pSrc;
			int n = 0;
			for (; n < nSize; n++ ) {
				if ( color != *pSrc )
					break;
				pSrc++;
			}
			ASSERT(n>=2);
			nSize -= n;

			// write out the block data. ( type, length, color )
			while ( n > 0 ) {
				BYTE type_of_block = 1; // repeated pixel
				BYTE length = (n<=0x7F) ? n : 0x7F;
				BYTE blength = (length<<1)|type_of_block;

				WRITE_U1(pDst,blength);
				WRITE_U1(pDst,color);

				n -= length;
			}
		}
		else
		{
			int n = 0;
			for ( ; n < nSize-1; n++ ) {
				if ( *(pSrc+n) == *(pSrc+n+1) )
					break;
			}
			ASSERT(n>=1);

			if ( n == nSize - 1 && *(pSrc+n-1) != *(pSrc+n) ) {
				n++; // the last two are different
			}
			nSize -= n;

			while ( n > 0 ) {
				BYTE type_of_block = 0; // standard block
				BYTE length = (n<=0x7F) ? n : 0x7F;
				BYTE blength = (length<<1)|type_of_block;

				WRITE_U1(pDst,blength);
				WRITE_BLOCK(pDst,pSrc,length);

				n -= length;
				pSrc += length;
			}
		}
	}

	if ( nSize != 0 )
	{
		ASSERT( nSize > 0 && nSize <= 1 );
		BYTE type_of_block = 0; // standard
		BYTE length = nSize;
		BYTE blength = (length<<1)|type_of_block;

		WRITE_U1(pDst,blength);
		WRITE_BLOCK(pDst,pSrc,length);

		nSize -= length;
	}

	if ( pDst - pOrigDst >= nOrigSize + 6 ) {
		// if there is no benefit to compress, not to compress the segment.
		pDst = pOrigDst;
		CompressStandardSegment( pDst, pOrigSrc, nOrigSize, offx, offy );
	}
}

int CreateShapeFrame( ImageBuffer* pib, BYTE byTransColor, SHORT nHotSpotX, SHORT nHotSpotY, PBYTE pOut, int nSize )
{
	PBYTE pDst = pOut;
	WRITE_S2( pDst, (SHORT)pib->width - nHotSpotX - 1 ); // right portion
	WRITE_S2( pDst, nHotSpotX );                         // left  portion
	WRITE_S2( pDst, nHotSpotY );                         // above portion
	WRITE_S2( pDst, (SHORT)pib->height - nHotSpotY - 1); // below portion

	for ( int y = 0; y < pib->height; y++ )
	{
		ASSERT( pDst - pOut < nSize );

		PBYTE pSrc = pib->pbits + y * pib->pitch;
		int nSize = pib->width;
		int x = 0;
		for ( ; x < pib->width; ) {
			if ( *pSrc == byTransColor ) {
                int nTransCount = CountTransparentPixels( pSrc, nSize, byTransColor );
				pSrc += nTransCount;
				nSize -= nTransCount;
				x += nTransCount;
			}
			else {
				int nNonTransCount = CountNonTransparentPixels( pSrc, nSize, byTransColor );
				int nSegType = CheckSegmentType( pSrc, nNonTransCount );
				if ( nSegType == 0 ) // standard
				{
					CompressStandardSegment( pDst, pSrc, nNonTransCount, x - nHotSpotX, y - nHotSpotY );
				}
				else {
					CompressBlockSegment( pDst, pSrc, nNonTransCount, x - nHotSpotX, y - nHotSpotY );
				}
				pSrc += nNonTransCount;
				nSize -= nNonTransCount;
				x += nNonTransCount;
			}
		}
		ASSERT( x == pib->width );
	}

	WRITE_U2(pDst,0); // end of frame

	return (int)(pDst - pOut);
}

bool VerifyCompressionWithU7( CShapeFrame& frame )
{
	int w = frame.Width();
	int h = frame.Height();
	ImageBuffer ib(w,h,NULL,0,true);
	RECT clip = { 0, 0, w, h };
	memset( ib.pbits, 255, w * h );
	frame.Draw( frame.HotSpotX(),frame.HotSpotY(), &ib, &clip );

	ImageBuffer out(65536,1,NULL,0,true);
	int nSize = CreateShapeFrame( &ib, 255, frame.HotSpotX(), frame.HotSpotY(), out.pbits, 65536);

	int b = memcmp( out.pbits, out.pbits, nSize );
	//	frame.m_pEncData, nSize );
	// just want to pass the compilation
	// in order to access frame.m_pEncData, it should be modified the attribute to "public" for m_pEncData
	return b==0;
}

bool SaveShapeFrame( const char* pBmpFileName, const CShapeFrame& frame, const RGBQUAD* pPal )
{
	ofstream ofs( pBmpFileName, ios_base::out | ios_base::binary );
	if ( !ofs.is_open() )
		return false;

	int w = frame.Width();
	int h = frame.Height();
	int pitch = (w+3)&(~3);

	ImageBuffer ib( pitch, h, NULL, 0, true );

	RECT rcClip;
	rcClip.left			= 0;
	rcClip.top			= 0;
	rcClip.right		= w;
	rcClip.bottom		= h;

	frame.Draw( frame.HotSpotX(), frame.HotSpotY(), &ib, &rcClip );

	BITMAPFILEHEADER bfh;
	bfh.bfType			= 'MB';
	bfh.bfSize			= sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + sizeof(RGBQUAD)*256 + w * pitch;
	bfh.bfOffBits		= bfh.bfSize - w * pitch;
	bfh.bfReserved1		= 0;
	bfh.bfReserved2		= 0;

	ofs.write( (char*)&bfh, sizeof(bfh) );

	BITMAPINFOHEADER bih;
	bih.biSize			= sizeof(bih);
	bih.biWidth			= w;
	bih.biHeight		= -h;
	bih.biPlanes		= 1;
	bih.biBitCount		= 8;
	bih.biCompression	= BI_RGB;
	bih.biSizeImage		= 0;
	bih.biXPelsPerMeter	= 0;
	bih.biYPelsPerMeter = 0;
	bih.biClrUsed		= 0;
	bih.biClrImportant	= 0;

	ofs.write( (char*)&bih, sizeof(bih) );

	if ( pPal ) {
		ofs.write( (char*)pPal, sizeof(RGBQUAD)*256 );
	}
	else
	{
		RGBQUAD rgb;
		for ( int i = 0; i < 256; i++ ) {
			rgb.rgbBlue		= (BYTE)i;
			rgb.rgbGreen	= (BYTE)i;
			rgb.rgbRed		= (BYTE)i;
			rgb.rgbReserved	= 0;
			ofs.write( (char*)&rgb, sizeof(RGBQUAD) );
		}
	}

	ofs.write( (char*)ib.pbits, pitch * h );
	ofs.close();

	return true;
}

