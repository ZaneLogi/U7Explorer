#pragma once
#include "TimeSensitive.h"
#include "MapComponent.h"

class CAnimator : public CTimeSensitive
{
protected:
	CMapComponent*	m_pTarget;
	bool			m_bStarting;

	void StartAnimation();

public:
	static CAnimator* Create(CMapComponent* pObj);

	CAnimator( CMapComponent* pObj );
	virtual ~CAnimator(void);

	void RequestAnimation();
};

class CFrameAnimator : public CAnimator
{
	enum // Type of animation
	{
		FA_LOOPING = 0,
		FA_SUNDIAL = 1,
		FA_ENERGY_FIELD = 2
	} m_nType;

	BYTE	m_nFirstFrame;		// First frame of animation.
	BYTE	m_nFrames;			// # of frames.
	DWORD	m_nCreated;			// Time created
	DWORD	m_nDelay;			// Rate of animation
	WORD	m_nLastShape;		// To check if we need to re init
	BYTE	m_nLastFrame;		// To check if we need to re init

public:
	CFrameAnimator(CMapComponent* pObj);
	~CFrameAnimator();

	virtual void HandleEvent( DWORD dwCurTime, DWORD_PTR dwContext );
};

class CWiggleAnimator : public CAnimator
{
	BYTE m_nDeltaX;
	BYTE m_nDeltaY;
public:
	CWiggleAnimator(CMapComponent* pObj);
	~CWiggleAnimator();

	virtual void HandleEvent( DWORD dwCurTime, DWORD_PTR dwContext );
};

class CAnimatedComponent : public CTerrainComponent
{
	CAnimator* m_pAnimator;

public:
	CAnimatedComponent( const SHAPEID& id, BYTE xchunk, BYTE ychunk, BYTE xtile, BYTE ytile, BYTE lift );
	~CAnimatedComponent();

	virtual void Paint( int ox, int oy, ImageBuffer* pib, RECT* prcClip, bool bDependent );
};

class CAnimatedIfixComponent : public CIfixComponent
{
	CAnimator* m_pAnimator;

public:
	CAnimatedIfixComponent( U7IFIX* pIfix, BYTE xchunk, BYTE ychunk );
	~CAnimatedIfixComponent();

	virtual void Paint( int ox, int oy, ImageBuffer* pib, RECT* prcClip, bool bDependent );
};

class CAnimatedIregComponent : public CIregComponent
{
	CAnimator* m_pAnimator;

public:
	CAnimatedIregComponent( U7IREG* pIreg, BYTE xchunk, BYTE ychunk, DWORD dwClassType = CT_ANIM_IREG_CPNT );
	~CAnimatedIregComponent();

	virtual void Paint( int ox, int oy, ImageBuffer* pib, RECT* prcClip, bool bDependent );
};

class CMoongate : public CAnimatedIregComponent
{
	U7IREG m_Info;
public:
	CMoongate( U7IREG* pIreg, BYTE xchunk, BYTE ychunk );
};