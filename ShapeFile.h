#pragma once

#include "FlexFile.h"
#include "ImageBuffer.h"

class CShapeFrame;

int CreateShapeFrame( ImageBuffer* pib, BYTE byTransColor, SHORT nHotSpotX, SHORT nHotSpotY, PBYTE pOut, int nSize );
bool SaveShapeFrame( const char* pBmpFileName, const CShapeFrame& frame, const RGBQUAD* pPal = NULL );

class CShapeFrame
{
	PBYTE	m_pEncData;

	int		m_nHotSpotX;
	int		m_nHotSpotY;
	int		m_nWidth;
	int		m_nHeight;

	bool	m_bRLE;

	typedef void (CShapeFrame::*pfnDraw)( int x, int y, ImageBuffer* pib ) const;
	typedef void (CShapeFrame::*pfnDrawClip)( int x, int y, ImageBuffer* pib, const RECT* prcClip ) const;
	typedef bool (CShapeFrame::*pfnHasPoint)( int x, int y ) const;

	pfnDraw		DrawFnPtr[2];
	pfnDrawClip	DrawClipFnPtr[2];
	pfnHasPoint	HasPointFnPtr[2];

public:
	void DrawPlain( int x, int y, ImageBuffer* pib ) const;
	void DrawPlainClip( int x, int y, ImageBuffer* pib, const RECT* prcClip ) const;
	void DrawPlainReflect( int x, int y, ImageBuffer* pib ) const;
	void DrawPlainReflectClip( int x, int y, ImageBuffer* pib, const RECT* prcClip ) const;

	void DrawRle( int x, int y, ImageBuffer* pib ) const;
	void DrawRleClip( int x, int y, ImageBuffer* pib, const RECT* prcClip ) const;
	void DrawRleReflect( int x, int y, ImageBuffer* pib ) const;
	void DrawRleReflectClip( int x, int y, ImageBuffer* pib, const RECT* prcClip ) const;

	bool HasPointPlain( int x, int y ) const;
	bool HasPointPlainReflect( int x, int y ) const;
	bool HasPointRle( int x, int y ) const;
	bool HasPointRleReflect( int x, int y) const;

public:

	CShapeFrame() {}
	~CShapeFrame(){}

	// available when one of two functions below is called
	void LoadPlain(PBYTE pData);
	void LoadRLE(PBYTE pData);

	void Draw( int x, int y, ImageBuffer* pib, const RECT* prcClip, bool bReflected = false ) const;
	bool HasPoint( int x, int y, bool bReflected = false ) const; // Relative to origin of shape.

	void DrawTranslucent( int x, int y, ImageBuffer* pib, const RECT* prcClip, BYTE (*xforms)[256], int xfcnt ) const;

	int Width()  const   { return m_nWidth; }
	int Height() const   { return m_nHeight; }
	int HotSpotX() const { return m_nHotSpotX; }
	int HotSpotY() const { return m_nHotSpotY; }

	bool IsRle() const   { return m_bRLE; }
};

class CShape
{
	std::vector<CShapeFrame> m_ShapeFrames;

public:
	CShape() {}
	~CShape(){}

	bool Load( PBYTE pData, DWORD dwSize );

	void Draw( unsigned frame, int x, int y, ImageBuffer* pib, const RECT* prcClip, bool bReflected = false )
	{
		ASSERT( frame < m_ShapeFrames.size() );
		m_ShapeFrames[frame].Draw( x, y, pib, prcClip, bReflected );
	}

	const CShapeFrame& Frame(unsigned index) const
	{
		ASSERT( index < m_ShapeFrames.size() );
		// if no fix, need next line. see CMapChunk::FixTerrain( &m_Shapes )
		//index %= m_ShapeFrames.size(); // in case, U7CHUNK 1843, 1844 @(132,95),(132,96), SHAPES.VGA type 48, frame 8?
		return m_ShapeFrames[index];
	}

	int FrameCount() const
	{
		return (int)m_ShapeFrames.size();
	}
};

class CShapeFile
{
	CFlexFile m_FlexFile;
	std::vector<CShape>	m_Shapes;

public:
	CShapeFile(void) {}
	~CShapeFile(void){}

	bool Load( const char* pszFileName );

	void Draw( unsigned type, unsigned frame, int x, int y, ImageBuffer* pib, const RECT* prcClip, bool bReflected = false )
	{
		ASSERT( type < m_Shapes.size() );
		m_Shapes[type].Draw( frame, x, y, pib, prcClip, bReflected );
	}

	const CShape& Shape(unsigned type) const
	{
		ASSERT( type < m_Shapes.size() );
		return m_Shapes[type];
	}

	const CShapeFrame& ShapeFrame( unsigned type, unsigned frame ) const
	{
		ASSERT( type < m_Shapes.size() );
		return m_Shapes[type].Frame(frame);
	}

	int ShapeCount() const
	{
		return (int)m_Shapes.size();
	}

	int ShapeFrameCount( unsigned type ) const
	{
		return m_Shapes[type].FrameCount();
	}
};

