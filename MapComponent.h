#pragma once

#include "structs.h"
#include "ImageBuffer.h"

#include <cmath>
#include <list>
using namespace std;

extern int g_nSkipLift;

const char* ObjName(int shnum, int frnum=-1, int quantity = 0);
const char* ObjName(SHAPEID sid);

bool IntersectArea( const RECT& area1, const RECT& area2 );

inline int AbsChunkTileToAbsTile( int nAbsChunk, int nRelTile )
{
	return nAbsChunk * c_tiles_per_chunk + nRelTile;
}

inline int RegionTileToAbsTile( int nRegion, int nRelTile )
{
	return nRegion * c_tiles_per_schunk + nRelTile;
}

inline int RegionChunkTileToAbsTile( int nRegion, int nChunk, int nTile )
{
	return nRegion * c_tiles_per_schunk + nChunk * c_tiles_per_chunk + nTile;
}

struct TILESIZE;
struct TILECOORD
{
	int x, y, z;

	TILECOORD(int x0=0, int y0=0, int z0=0) : x(x0), y(y0), z(z0) {}
	TILECOORD(int xchunk, int ychunk, int xtile, int ytile, int ztile )
		: x(xchunk*c_tiles_per_chunk+xtile), y(ychunk*c_tiles_per_chunk+ytile), z(ztile) {}

	TILECOORD operator + ( const TILESIZE& size ) const;
	TILESIZE  operator - ( const TILECOORD& t   ) const;

	float DistSqrt( const TILECOORD& t ) const
	{
		int dz = abs( z - t.z );
		int dx = abs( x - t.x );
		int dy = abs( y - t.y );
		if ( dx > c_num_tiles/2 )
			dx = c_num_tiles/2 - dx;
		if ( dy > c_num_tiles/2 )
			dy = c_num_tiles/2 - dy;
		return (float)(dx * dx + dy * dy + dz * dz);
	}

	float Distance( const TILECOORD& t ) const
	{
		return sqrtf( DistSqrt(t) );
	}

};

struct TILESIZE
{
	int cx, cy, cz;

	TILESIZE(int cx0=0, int cy0=0, int cz0=0) : cx(cx0), cy(cy0), cz(cz0) {}
};

inline
TILECOORD TILECOORD::operator + ( const TILESIZE& size ) const
{
	return TILECOORD( x+size.cx, y+size.cy, z+size.cz );
}

inline
TILESIZE TILECOORD::operator - ( const TILECOORD& t ) const
{
	return TILESIZE( x-t.x, y-t.y, z-t.z );
}

struct TILE3D : public TILECOORD, public TILESIZE
{
	TILE3D( int x=0, int y=0, int z=0, int cx=0, int cy=0, int cz=0 ) : TILECOORD(x,y,z), TILESIZE(cx,cy,cz) {}
	TILE3D( const TILECOORD& coord0, const TILESIZE& size0 ) : TILECOORD(coord0), TILESIZE(size0) {}
};

class CMapComponent;
typedef list<CMapComponent*>					PMapCompList;
typedef list<CMapComponent*>::iterator			PMapCompLItr;
typedef list<CMapComponent*>::const_iterator	PMapCompLCItr;

typedef vector<CMapComponent*>					PMapCompVector;
typedef vector<CMapComponent*>::iterator		PMapCompVItr;
typedef vector<CMapComponent*>::const_iterator	PMapCompVCItr;

enum ObjFlag
{ // Bit #'s of flags:
	invisible			= 0,
	asleep				= 1,
	charmed				= 2,
	cursed				= 3,
	dead				= 4,
	in_party			= 6,	// Guess, appears to be correct
	paralyzed			= 7,
	poisoned			= 8,
	protection			= 9,
	on_moving_barge		= 10,	// ??Guessing.
	okay_to_take		= 11,	// Okay to take??
	might				= 12,	// Double strength, dext, intel.
	no_spell_casting	= 13,
	cant_die			= 14,	// Test flag in Monster_info.
	dancing				= 15,	// ??Not sure.
	dont_move			= 16,	// User can't move.  In BG, completely invisible.
	si_on_moving_barge	= 17,	// SI's version of 10?
	is_temporary		= 18,	// Is temporary
	okay_to_land		= 21,	// Used for flying-carpet.
	in_dungeon			= 23,	// Pretty sure.  If set, you won't be accused of stealing food.
	confused			= 25,	// ??Guessing.
	in_motion			= 26,	// ??Guessing (cart, boat)??
	met					= 28,	// Has the npc been met
	si_tournament		= 29,	// SI-Call usecode (eventid=7)
	si_zombie			= 30,	// Used for sick Neyobi.
	// Flags > 31
	polymorph			= 32,	// SI.  Pretty sure about this.
	tattooed			= 33,	// Guess (SI).
	read				= 34,	// Guess (SI).
	petra				= 35,	// Guess
	freeze				= 37	// SI.  Petty sure.
};

class CMapComponent
{
public:
	static SHPINF sm_ShapeInfo;
	static DWORD sm_ComponentCount;

	static bool LoadShapeInfo();

protected:
    struct SPACEINFO
	{
		RECT	area;		// Area (pixels) absolute.
		int		tx, ty, tz;	// absolute tile coords
		int		nx, ny, nz;	// tile dimensions
		int		xleft, xright;
		int		yfar, ynear;
		int		zbot, ztop;
		bool	occlude;

		SPACEINFO( const CMapComponent* obj, const TFA* tfa, bool occ );
	};

	DWORD		m_dwFlag;			// ObjFlag

	SHAPEID		m_ShapeID;
	TILECOORD	m_WorldPos;			// absolute tile postion in the world

	BYTE		m_nQuantity;
	BYTE		m_nQuality;

	DWORD		m_render_seq;			// Render sequence #.

public:
	PMapCompVector	dependencies;	// Objects which must be painted before this can be rendered.
	PMapCompVector	dependors;		// Objects which must be painted after.

	void ClearDependencies();

	enum {
		CT_COMPONENT		= 0x00000001,
		CT_TERRAIN			= 0x00000002,
		CT_ANIM_TERRAIN		= 0x00000004,
		CT_IFIX_CPNT		= 0x00000008,
		CT_ANIM_IFIX_CPNT	= 0x00000010,
		CT_IREG_CPNT		= 0x00000020,
		CT_ANIM_IREG_CPNT	= 0x00000040,
		CT_CONTAINER		= 0x00000080,
		CT_SPELLBOOK		= 0x00000100,
		CT_EGG				= 0x00000200,
		CT_BARGE			= 0x00000400,
		CT_VIRTUESTONE		= 0x00000800,
		CT_MOONGATE			= 0x00001000,
		CT_BLACKGATE		= 0x00002000,
		CT_TRAP				= 0x00004000,
		CT_CHARACTER		= 0x00008000,
		CT_NONPLAYER		= 0x00010000,
		CT_PLAYER			= 0x00020000,
		CT_MONSTER			= 0x00040000,
	};
protected:
	DWORD	m_dwClassType;

public:
	CMapComponent( SHAPEID sid, BYTE xchunk, BYTE ychunk, BYTE xtile, BYTE ytile, BYTE lift, DWORD dwClassType = CT_COMPONENT );
	virtual ~CMapComponent(void);

	// Compare with pComp, return -1, this < pComp,  0 if don't care, 1 this > pComp
	int Compare( const CMapComponent* pComp ) const;

	virtual void Paint( int ox, int oy, ImageBuffer* pib, RECT* prcClip, bool bDependent );

	virtual void SetFlag  ( ObjFlag set   ) { m_dwFlag |=  (1<<set); }
	virtual void ClearFlag( ObjFlag clear ) { m_dwFlag &= ~(1<<clear); }
	virtual bool GetFlag  ( ObjFlag get   ) { return (m_dwFlag & (1<<get)) != 0; }

	SHAPEID ShapeID() const { return m_ShapeID; }
	int XTile() const       { return m_WorldPos.x % c_tiles_per_chunk; }
	int YTile() const       { return m_WorldPos.y % c_tiles_per_chunk; }
	int ZTile() const       { return m_WorldPos.z; }
	int XChunk() const      { return m_WorldPos.x / c_tiles_per_chunk; }
	int YChunk() const      { return m_WorldPos.y / c_tiles_per_chunk; }

	int AbsXTile() const    { return m_WorldPos.x; }
	int AbsYTile() const    { return m_WorldPos.y; }

	void Get3DPosition( TILE3D& t ) const;
	void GetTestingPosition( TILE3D& t ) const;

	void SetShape( SHAPEID nShape )   { m_ShapeID = nShape; }
	void SetShapeType( BYTE nType )   { m_ShapeID.type = nType; }
	void SetShapeFrame( BYTE nFrame ) { m_ShapeID.frame = (nFrame & 0x1F); m_ShapeID.reflected = (nFrame>>5); }

	virtual const char* Name() const;

	const BYTE& Quantity() const { return m_nQuantity; }
	BYTE&       Quantity()       { return m_nQuantity; }

	const BYTE& Quality()  const { return m_nQuality; }
	BYTE&       Quality()        { return m_nQuality; }

	bool IsContainer() const{ return (m_dwClassType & CT_CONTAINER) != 0; }
	bool IsCharacter() const{ return (m_dwClassType & CT_CHARACTER) != 0; }

	const char* GetInfoString() const;

	void GetWorldArea( RECT& rc ); // get the absolute area in the world map (in pixels)
	bool IsInViewArea();

	void MoveTo( int nAbsTileX, int nAbsTileY, int nLift );

	bool IsBlocking( int nAbsTileX, int nAbsTileY, int nLift ) const;
	int  IsBlocking( int nAbsTileX, int nAbsTileY, int nLift, int nNumXTiles, int nNumYTiles, int nHeight ) const;
	int  IsBlocking( const TILE3D& tc ) const;

	// Run usecode function.
	virtual void Activate( int event = 1 ) {} // default: double-clicked
};

class CTerrainComponent : public CMapComponent
{
public:
	CTerrainComponent( SHAPEID sid, BYTE xchunk, BYTE ychunk, BYTE xtile, BYTE ytile, BYTE lift, DWORD dwClassType = CT_TERRAIN )
		: CMapComponent(sid,xchunk,ychunk,xtile,ytile,lift,dwClassType|CT_TERRAIN)
	{
	}
};

class CIfixComponent : public CMapComponent
{
public:
	CIfixComponent( U7IFIX* pIfix, BYTE xchunk, BYTE ychunk, DWORD dwClassType = CT_IFIX_CPNT )
		: CMapComponent( pIfix->shapeId, xchunk, ychunk, pIfix->tx, pIfix->ty, pIfix->tz , dwClassType|CT_IFIX_CPNT )
	{
	}
};

class CIregComponent : public CMapComponent
{
public:
	CIregComponent( U7IREG* pIreg, BYTE xchunk, BYTE ychunk, DWORD dwClassType = CT_IREG_CPNT )
		: CMapComponent( pIreg->shapeId, xchunk, ychunk, pIreg->xy.tx, pIreg->xy.ty,
		pIreg->size == 6 ? pIreg->standard.tz : (pIreg->size == 0x0C ? pIreg->extended.tz : pIreg->extra.tz ),
		dwClassType|CT_IREG_CPNT )
	{
	}
	CIregComponent( SHAPEID sid, BYTE xchunk, BYTE ychunk, BYTE xtile, BYTE ytile, BYTE lift, DWORD dwClassType = CT_IREG_CPNT )
		: CMapComponent( sid, xchunk, ychunk, xtile, ytile, lift, dwClassType|CT_IREG_CPNT )
	{
	}
};

class CContainerComponent : public CIregComponent
{
public:
	PMapCompList m_Contained;

public:
	CContainerComponent( U7IREG* pIreg, BYTE xchunk, BYTE ychunk, DWORD dwClassType = CT_CONTAINER )
		: CIregComponent( pIreg, xchunk, ychunk, dwClassType|CT_CONTAINER )
	{
	}
	CContainerComponent( SHAPEID sid, BYTE xchunk, BYTE ychunk, BYTE xtile, BYTE ytile, BYTE lift, DWORD dwClassType = CT_CONTAINER )
		: CIregComponent( sid, xchunk, ychunk, xtile, ytile, lift, dwClassType|CT_CONTAINER )
	{
	}
	~CContainerComponent() {
		for ( PMapCompLItr i = m_Contained.begin(); i != m_Contained.end(); ++i ) {
			delete (*i);
		}
	}
	void Add( CMapComponent* p ) {
		m_Contained.push_back(p);
	}

	virtual void Activate( int event = 1 ) {}
};

class CSpellBook : public CIregComponent
{
	BYTE m_Circles[9];
public:
	CSpellBook( U7IREG* pIreg, BYTE xchunk, BYTE ychunk )
		: CIregComponent( pIreg, xchunk, ychunk, CT_SPELLBOOK )
	{
	}
	CSpellBook( SHAPEID sid, BYTE circles[9], BYTE xchunk, BYTE ychunk )
		: CIregComponent( sid, xchunk, ychunk, 0, 0, 0, CT_SPELLBOOK )
	{
		memcpy( m_Circles, circles, 9 );
	}
};

class CBarge : public CIregComponent
{
	U7IREG m_Info;
public:
	CBarge( U7IREG* pIreg, BYTE xchunk, BYTE ychunk )
		: CIregComponent( pIreg, xchunk, ychunk, CT_BARGE ), m_Info(*pIreg)
	{
	}
};

class CVirtueStone : public CIregComponent
{
	U7IREG m_Info;
public:
	CVirtueStone( U7IREG* pIreg, BYTE xchunk, BYTE ychunk )
		: CIregComponent( pIreg, xchunk, ychunk, CT_VIRTUESTONE ), m_Info(*pIreg)
	{
	}
};

class CBlackGate : public CIregComponent
{
	U7IREG m_Info;
public:
	CBlackGate( U7IREG* pIreg, BYTE xchunk, BYTE ychunk )
		: CIregComponent( pIreg, xchunk, ychunk, CT_BLACKGATE )
	{
	}
};

class CTrap : public CIregComponent
{
	U7IREG m_Info;
public:
	CTrap( U7IREG* pIreg, BYTE xchunk, BYTE ychunk )
		: CIregComponent( pIreg, xchunk, ychunk, CT_MOONGATE ), m_Info(*pIreg)
	{
	}
};

inline
SHPINF& ShapeInfo()
{
	return CMapComponent::sm_ShapeInfo;
}

inline
TFA& ShapeTfaInfo( int type )
{
	return CMapComponent::sm_ShapeInfo.tfas[type];
}

inline int ShapeClass( int type )
{
	return CMapComponent::sm_ShapeInfo.tfas[type].shape_class;
}

inline int ShapeClass( SHAPEID sid )
{
	return ShapeClass(sid.type);
}

inline int ShapeClass( const CMapComponent* pObj )
{
	return ShapeClass(pObj->ShapeID().type);
}

inline
int ShapeZTileCount( int idx )
{
	return CMapComponent::sm_ShapeInfo.tfas[idx].shape_height;
}

inline
void CMapComponent::Get3DPosition( TILE3D& t ) const
{
	TFA& tfa = ShapeTfaInfo(m_ShapeID.type);
	if ( !m_ShapeID.reflected ) {
		t.x = AbsXTile() - tfa.shape_xsize;
		t.y = AbsYTile() - tfa.shape_ysize;
		t.cx = tfa.shape_xsize + 1;
		t.cy = tfa.shape_ysize + 1;
	}
	else {
		t.x = AbsXTile() - tfa.shape_ysize;
		t.y = AbsYTile() - tfa.shape_xsize;
		t.cx = tfa.shape_ysize + 1;
		t.cy = tfa.shape_xsize + 1;
	}
	t.z = ZTile();
	t.cz = tfa.shape_height;
}

inline
void CMapComponent::GetTestingPosition( TILE3D& t ) const
{
	TFA& tfa = ShapeTfaInfo(m_ShapeID.type);
	int nSize = (tfa.shape_xsize>=tfa.shape_ysize) ? tfa.shape_xsize : tfa.shape_ysize;

	t.x = AbsXTile() - nSize;
	t.y = AbsYTile() - nSize;
	t.cx = nSize + 1;
	t.cy = nSize + 1;

	t.z = ZTile();
	t.cz = tfa.shape_height;
}

