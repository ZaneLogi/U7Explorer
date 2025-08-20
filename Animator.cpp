#include "StdAfx.h"
#include "animator.h"
#include "WorldMap.h"

//
// class CAnimator
//
CAnimator* CAnimator::Create(CMapComponent* pObj)
{
	int shnum = pObj->ShapeID().type;
	int frames = ShapesVga().ShapeFrameCount(shnum);

	CAnimator* pAnimtor = NULL;

	if ( !ShapeInfo().tfas[shnum].is_animated ) { // Assume it's just SFX.
		ASSERT(FALSE);
	}
	else if ( frames > 1 ) {
		pAnimtor = new CFrameAnimator(pObj);
	}
	else {
#pragma message( "@@@ CWiggleAnimator not yet found in U7 Black Gate!!!" )
		pAnimtor = new CWiggleAnimator(pObj);
	}

	return pAnimtor;
}

CAnimator::CAnimator(CMapComponent* pObj) : m_pTarget(pObj), m_bStarting(false)
{
}

CAnimator::~CAnimator(void)
{
	TimeQueue().Remove(this);
}

void CAnimator::RequestAnimation()
{
	if ( !m_bStarting ) {
		StartAnimation();
	}
}

void CAnimator::StartAnimation()
{
	TimeQueue().Remove(this);
	TimeQueue().Add( timeGetTime() + 20, this, NULL );
	m_bStarting = true;
}

//
// class CFrameAnimator
//
CFrameAnimator::CFrameAnimator(CMapComponent* pObj) : CAnimator(pObj)
{
	m_nFirstFrame = 0;
	m_nCreated    = 0;
	m_nDelay      = 100;
	m_nType       = FA_LOOPING;

	m_nLastShape = pObj->ShapeID().type;
	m_nLastFrame = pObj->ShapeID().frame;
	m_nFrames    = ShapesVga().Shape(m_nLastShape).FrameCount();

	switch ( m_nLastShape ) {
	case 284:
		{
			// Sundial is a special case.
			m_nType = FA_SUNDIAL;
		}
		break;
	case 768:
		{
			// Energy field.  Stop at top.
			m_nType = FA_ENERGY_FIELD;
			m_nCreated = timeGetTime();
			m_nFirstFrame = m_nLastFrame;

			m_nFrames = m_nFrames -1;
			m_nFirstFrame = 1;
		}
		break;
	// First frame isn't animated
	case 862:		// Shafts
	case 880:
	case 933:		// Millsaw
		if ( m_nLastFrame == 0 ) {
			m_nFirstFrame = 0;
			m_nFrames = 1;
		}
		else {
			m_nFrames = m_nFrames -1;
			m_nFirstFrame = 1;
		}
		break;
	default:
		break;
	}
}

CFrameAnimator::~CFrameAnimator()
{
}

void CFrameAnimator::HandleEvent( DWORD dwCurTime, DWORD_PTR dwContext )
{
	if ( !m_pTarget->IsInViewArea() )
	{
        // no longer visible
		m_bStarting = false;
	}
	else {
		int framenum = (dwCurTime / m_nDelay) + m_nCreated;
		framenum %= m_nFrames;
		framenum += m_nFirstFrame;

		m_pTarget->SetShapeFrame(framenum);

		if ( m_bStarting ) {
			// Ensure all animations are synced
			TimeQueue().Add( dwCurTime + m_nDelay - (dwCurTime%m_nDelay), this, dwContext );
		}
	}
}

//
// class CWiggleAnimator
//
CWiggleAnimator::CWiggleAnimator(CMapComponent* pObj) : CAnimator(pObj)
{
	m_nDeltaX = 0;
	m_nDeltaY = 0;
}

CWiggleAnimator::~CWiggleAnimator()
{

}

void CWiggleAnimator::HandleEvent( DWORD dwCurTime, DWORD_PTR dwContext )
{
	int delay = 100; // Delay between frames.

	if ( !m_pTarget->IsInViewArea() )
	{
        // no longer visible
		m_bStarting = false;
	}
	else
	{
		int nAbsTileX = m_pTarget->XChunk() * c_tiles_per_chunk + m_pTarget->XTile();
		int nAbsTileY = m_pTarget->YChunk() * c_tiles_per_chunk + m_pTarget->YTile();
        
		int newdx = rand()%3;
		int newdy = rand()%3;

		nAbsTileX += -m_nDeltaX + newdx;
		nAbsTileY += -m_nDeltaY + newdy;
		m_nDeltaX = newdx;
		m_nDeltaY = newdy;

		m_pTarget->MoveTo( nAbsTileX, nAbsTileY, m_pTarget->ZTile() );

		if ( m_bStarting ) {
			TimeQueue().Add( dwCurTime + delay, this, dwContext );
		}
	}
}

//
// class CAnimatedComponent
//
CAnimatedComponent::CAnimatedComponent( const SHAPEID& id, BYTE xchunk, BYTE ychunk, BYTE xtile, BYTE ytile, BYTE lift )
	: CTerrainComponent(id,xchunk,ychunk,xtile,ytile,lift,CT_ANIM_TERRAIN)
{
	m_pAnimator = CAnimator::Create(this);
}

CAnimatedComponent::~CAnimatedComponent()
{
	delete m_pAnimator;
}

void CAnimatedComponent::Paint( int ox, int oy, ImageBuffer* pib, RECT* prcClip, bool bDependent )
{
	m_pAnimator->RequestAnimation();
	CTerrainComponent::Paint( ox, oy, pib, prcClip, bDependent );
}

//
// class CAnimatedIfixComponent
//
CAnimatedIfixComponent::CAnimatedIfixComponent( U7IFIX* pIfix, BYTE xchunk, BYTE ychunk )
	: CIfixComponent( pIfix, xchunk, ychunk, CT_ANIM_IFIX_CPNT )
{
	m_pAnimator = CAnimator::Create(this);
}

CAnimatedIfixComponent::~CAnimatedIfixComponent()
{
	delete m_pAnimator;
}

void CAnimatedIfixComponent::Paint( int ox, int oy, ImageBuffer* pib, RECT* prcClip, bool bDependent )
{
	m_pAnimator->RequestAnimation();
	CIfixComponent::Paint( ox, oy, pib, prcClip, bDependent );
}

//
// class CAnimatedIregComponent
//
CAnimatedIregComponent::CAnimatedIregComponent( U7IREG* pIreg, BYTE xchunk, BYTE ychunk, DWORD dwClassType )
	: CIregComponent( pIreg, xchunk, ychunk, dwClassType|CT_ANIM_IREG_CPNT )
{
	m_pAnimator = CAnimator::Create(this);
}

CAnimatedIregComponent::~CAnimatedIregComponent()
{
	delete m_pAnimator;
}

void CAnimatedIregComponent::Paint( int ox, int oy, ImageBuffer* pib, RECT* prcClip, bool bDependent )
{
	m_pAnimator->RequestAnimation();
	CIregComponent::Paint( ox, oy, pib, prcClip, bDependent );
}

//
// class CMoongate
//
CMoongate::CMoongate( U7IREG* pIreg, BYTE xchunk, BYTE ychunk )
	: CAnimatedIregComponent( pIreg, xchunk, ychunk, CT_MOONGATE ), m_Info(*pIreg)
{
}
