#pragma once

#include "ImageBuffer.h"
#include "Gump.h"

class CConversation;

class CWorldView
{
public:
	static CWorldView sm_View;

private:
	POINT	m_ptOrigin;
	SIZE	m_szExtents;

	CSignGump*		m_pSignGump;
	CContainerGump*	m_pContainerGump;

	void PaintMap( ImageBuffer* pib, int nMapOX, int nMapOY, RECT* prcClip );

public:
	CConversation* m_pConversation; // handled by CUsecode, not yet have a good idea

	CWorldView();
	virtual ~CWorldView(void);

	POINT GetViewportOrig();
	void SetViewportOrig( int x, int y );
	void SetViewportOrig( POINT pt );

	SIZE GetViewportExt();
	void SetViewportExt( int cx, int cy );
	void SetViewportExt( SIZE size );

	CSignGump* OpenSignGump( int nShapeType );
	void CloseSignGump();

	CContainerGump* OpenContainerGump( int nShapeType );
	void CloseContainerGump();

	void Paint( ImageBuffer* pib, RECT* prcClip );
};

inline CWorldView& WorldView()
{
	return CWorldView::sm_View;
}

inline POINT CWorldView::GetViewportOrig()
{
	return m_ptOrigin;
}

inline void CWorldView::SetViewportOrig( int x, int y )
{
	m_ptOrigin.x = x;
	m_ptOrigin.y = y;
}

inline void CWorldView::SetViewportOrig( POINT pt )
{
	m_ptOrigin = pt;
}

inline SIZE CWorldView::GetViewportExt()
{
	return m_szExtents;
}

inline void CWorldView::SetViewportExt( int cx, int cy )
{
	m_szExtents.cx = cx;
	m_szExtents.cy = cy;
}

inline void CWorldView::SetViewportExt( SIZE size )
{
	m_szExtents = size;
}

