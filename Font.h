#pragma once

#include "ShapeFile.h"

class CUltimaFont
{
private:
	int m_nBaseLine;
	int m_nHeight;
	const CShape* m_pShape;

public:
	CUltimaFont(void);
	~CUltimaFont(void);

	void Init( const CShape& shape );

	int BaseLine() const;
	int Height() const;
	int Width( int index ) const;
	int GetTextExtent( const char* p, int size ) const;

	void Paint( ImageBuffer* pib, const RECT* prcClip, int x, int ybase, const char* pText, int len ) const;
};
