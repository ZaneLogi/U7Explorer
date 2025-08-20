#pragma once
#include "MapComponent.h"

class CEgg : public CIregComponent
{
public:
	enum EGG_CRITERIA
	{
		EC_CACHED_IN			= 0,	// Activated when chunk read in?
		EC_PARTY_NEAR			= 1,
		EC_AVATAR_NEAR			= 2,	// Avatar steps into area.
		EC_AVATAR_FAR			= 3,	// Avatar steps outside area.
		EC_AVATAR_FOOTPAD		= 4,	// Avatar must step on it.
		EC_PARTY_FOOTPAD		= 5,
		EC_SOMETHING_ON			= 6,	// Something placed on/near it.
		EC_EXTERNAL_CRITERIA	= 7,	// Appears on Isle of Avatar.  Guessing these set off all nearby.
	};

	static CEgg* CreateInstance(U7IREG* pIreg, BYTE xchunk, BYTE ychunk);

protected:
	U7IREG m_Info;

	CEgg(U7IREG* pIreg, BYTE xchunk, BYTE ychunk);
	virtual ~CEgg(void);

public:
	virtual void Activate( int nEvent = EC_PARTY_NEAR ) {}
};

class CMonsterEgg : public CEgg
{
public:
	CMonsterEgg(U7IREG* pIreg, BYTE xchunk, BYTE ychunk);
};

class CJukeboxEgg : public CEgg
{
public:
	CJukeboxEgg(U7IREG* pIreg, BYTE xchunk, BYTE ychunk);
};

class CSoundEffectEgg : public CEgg
{
public:
	CSoundEffectEgg(U7IREG* pIreg, BYTE xchunk, BYTE ychunk);
};

class CVoiceEgg : public CEgg
{
public:
	CVoiceEgg(U7IREG* pIreg, BYTE xchunk, BYTE ychunk);
};

class CUsecodeEgg : public CEgg
{
public:
	CUsecodeEgg(U7IREG* pIreg, BYTE xchunk, BYTE ychunk);
};

class CMissleEgg : public CEgg
{
public:
	CMissleEgg(U7IREG* pIreg, BYTE xchunk, BYTE ychunk);
};

class CTeleportEgg : public CEgg
{
public:
	CTeleportEgg(U7IREG* pIreg, BYTE xchunk, BYTE ychunk);
};

class CWeatherEgg : public CEgg
{
public:
	CWeatherEgg(U7IREG* pIreg, BYTE xchunk, BYTE ychunk);
};

class CPathEgg : public CEgg
{
public:
	CPathEgg(U7IREG* pIreg, BYTE xchunk, BYTE ychunk);
};

class CButtonEgg : public CEgg
{
public:
	CButtonEgg(U7IREG* pIreg, BYTE xchunk, BYTE ychunk);
};
