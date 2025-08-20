#pragma once

#include <stdexcept>

struct ImageBuffer
{
	int		width;
	int		height;
	int		pitch;
	PBYTE	pbits;
	bool	bAutoDelete;

	ImageBuffer( int w = 0, int h = 0, PBYTE p0 = NULL, int pitch0 = 0, bool del = false )
		: width(w), height(h), pitch(pitch0), pbits(p0), bAutoDelete(del)
	{
		if ( p0 == NULL && del == true && w > 0 && h > 0 ) {
			// want to allocate memory automatically
			pbits = new BYTE[w*h];
			pitch = w; // no padding bytes
			if ( pbits == NULL )
				throw std::runtime_error("Out of memory!!!");
			memset( pbits, 0, w*h );
		}
	}

	~ImageBuffer()
	{
		if ( bAutoDelete && pbits )
			delete pbits;
	}

	void Fill( int x, int y, int w, int h, BYTE color, const RECT* prcClip )
	{
		if ( y < prcClip->top ) {
			int diff = prcClip->top - y;
			y += diff;
			h -= diff;
			if ( h < 0 )
				return;
		}

		if ( y + h > prcClip->bottom ) {
			int diff = y + h - prcClip->bottom;
			h -= diff;
			if ( h < 0 )
				return;
		}

		if ( x < prcClip->left ) {
			int diff = prcClip->left - x;
			x += diff;
			w -= diff;
			if ( w < 0 )
				return;
		}

		if ( x + w > prcClip->right ) {
			int diff = x + w - prcClip->right;
			w -= diff;
			if ( w < 0 )
				return;
		}

		PBYTE pDst = pbits + y * pitch + x;
		while ( h-- > 0 ) {
			memset( pDst, color, w );
			pDst += pitch;
		}
	}

};

// Copy a line into this buffer where some of the colors are translucent.
inline void CopyLineTranslucent(
	PBYTE pDst, PBYTE pSrc, int w, 
	int first_translucent,		// Palette index of 1st trans. color.
	int last_translucent,		// Index of last trans. color.
	BYTE (*xforms)[256]			// Transformers.  Need same # as (last_translucent - first_translucent + 1).
)
{
	while ( w-- > 0 ) {
		BYTE c = *pSrc++;
		if ( c >= first_translucent && c <= last_translucent ) // Use table to shift existing pixel.
		{
			c = xforms[10-(c-first_translucent)][*pDst];
		
		}
		*pDst++ = c;
	}
}

// Apply a translucency table to a line.
inline void FillLineTranslucent( PBYTE pDst, int w, PBYTE pXform )
{
	while ( w-- > 0 ) {
		*pDst = pXform[*pDst];
		++pDst;
	}
}
