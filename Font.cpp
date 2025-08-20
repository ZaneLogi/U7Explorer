#include "StdAfx.h"
#include ".\font.h"

CUltimaFont::CUltimaFont(void)
{
	m_nHeight = 0;
	m_nBaseLine = 0;
}

CUltimaFont::~CUltimaFont(void)
{
}

void CUltimaFont::Init( const CShape& shape )
{
	int nCount = shape.FrameCount();
	for ( int i = 0; i < nCount; i++ ) {
		int h = shape.Frame(i).Height();
		int base = shape.Frame(i).HotSpotY();
		if ( h > m_nHeight )
			m_nHeight = h;
		if ( base > m_nBaseLine )
			m_nBaseLine = base;
	}

	m_pShape = &shape;
}

int CUltimaFont::BaseLine() const
{
	return m_nBaseLine;
}

int CUltimaFont::Height() const
{
	return m_nHeight;
}

int CUltimaFont::Width( int index ) const
{
	const CShapeFrame& frame = m_pShape->Frame(index);
	int w = frame.Width() - 2;
	return w;
}

int CUltimaFont::GetTextExtent( const char* p, int size ) const
{
	int w = 0;
	while ( size-- > 0 ) {
		const CShapeFrame& frame = m_pShape->Frame(*p);
		w += frame.Width() - 2;
		p++;
	}
	return w;
}

void CUltimaFont::Paint( ImageBuffer* pib, const RECT* prcClip, int x, int ybase, const char* pText, int len ) const
{
	while ( len-- > 0 ) {
        const CShapeFrame& frame = m_pShape->Frame(*pText);
		frame.Draw( x, ybase, pib, prcClip );
		x += frame.Width() - 2;
		pText++;
	}
}



