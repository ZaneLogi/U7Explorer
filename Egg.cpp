#include "StdAfx.h"
#include "Egg.h"

CEgg* CEgg::CreateInstance(U7IREG* pIreg, BYTE xchunk, BYTE ychunk)
{
	switch (pIreg->egg.type) {
	case 0:
		ASSERT(FALSE);
		break;
	case 1:
        return new CMonsterEgg(pIreg,xchunk,ychunk);
	case 2:
		return new CJukeboxEgg(pIreg,xchunk,ychunk);
	case 3:
		return new CSoundEffectEgg(pIreg,xchunk,ychunk);
	case 4: 
		return new CVoiceEgg(pIreg,xchunk,ychunk);
	case 5:
		return new CUsecodeEgg(pIreg,xchunk,ychunk);
	case 6:
		return new CMissleEgg(pIreg,xchunk,ychunk);
	case 7:
		return new CTeleportEgg(pIreg,xchunk,ychunk);
	case 8:
		return new CWeatherEgg(pIreg,xchunk,ychunk);
	case 9:
		return new CPathEgg(pIreg,xchunk,ychunk);
	case 10:
		return new CButtonEgg(pIreg,xchunk,ychunk);
	default:
		ASSERT(FALSE);
		break;
	}
	return new CEgg(pIreg,xchunk,ychunk);
}

CEgg::CEgg(U7IREG* pIreg, BYTE xchunk, BYTE ychunk)
	: CIregComponent( pIreg, xchunk, ychunk, CT_EGG ), m_Info(*pIreg)
{
}

CEgg::~CEgg(void)
{
}

CMonsterEgg::CMonsterEgg(U7IREG* pIreg, BYTE xchunk, BYTE ychunk) : CEgg(pIreg,xchunk,ychunk)
{
}

CJukeboxEgg::CJukeboxEgg(U7IREG* pIreg, BYTE xchunk, BYTE ychunk) : CEgg(pIreg,xchunk,ychunk)
{
}

CSoundEffectEgg::CSoundEffectEgg(U7IREG* pIreg, BYTE xchunk, BYTE ychunk) : CEgg(pIreg,xchunk,ychunk)
{
}

CVoiceEgg::CVoiceEgg(U7IREG* pIreg, BYTE xchunk, BYTE ychunk) : CEgg(pIreg,xchunk,ychunk)
{
}

CUsecodeEgg::CUsecodeEgg(U7IREG* pIreg, BYTE xchunk, BYTE ychunk) : CEgg(pIreg,xchunk,ychunk)
{
}

CMissleEgg::CMissleEgg(U7IREG* pIreg, BYTE xchunk, BYTE ychunk) : CEgg(pIreg,xchunk,ychunk)
{
}

CTeleportEgg::CTeleportEgg(U7IREG* pIreg, BYTE xchunk, BYTE ychunk) : CEgg(pIreg,xchunk,ychunk)
{
}

CWeatherEgg::CWeatherEgg(U7IREG* pIreg, BYTE xchunk, BYTE ychunk) : CEgg(pIreg,xchunk,ychunk)
{
}

CPathEgg::CPathEgg(U7IREG* pIreg, BYTE xchunk, BYTE ychunk) : CEgg(pIreg,xchunk,ychunk)
{
}

CButtonEgg::CButtonEgg(U7IREG* pIreg, BYTE xchunk, BYTE ychunk) : CEgg(pIreg,xchunk,ychunk)
{
}
