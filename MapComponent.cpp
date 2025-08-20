#include "StdAfx.h"
#include "MapComponent.h"
#include "MapChunk.h"
#include "WorldMap.h"

int		g_nSkipLift = 4;
BYTE	g_Xforms[20][256];

SHPINF CMapComponent::sm_ShapeInfo;
DWORD CMapComponent::sm_ComponentCount = 0;

bool CMapComponent::LoadShapeInfo()
{
	memset( &sm_ShapeInfo, 0, sizeof(sm_ShapeInfo) );

    ifstream ifs;

	ifs.open( ".\\STATIC\\SHPDIMS.DAT", ios_base::in | ios_base::binary );
	if ( !ifs.is_open() ) {
		AfxMessageBox( _T("Couldn't open source file .\\STATIC\\SHPDIMS.DAT") );
		return false;
	}
	ifs.read( (char*)sm_ShapeInfo.shpdims, sizeof(SHPDIMS) );
	ifs.seekg( 0, ios_base::end );
	long pos = ifs.tellg();
	if ( pos != sizeof(SHPDIMS) ) {
		AfxMessageBox( _T("Please check the source file .\\STATIC\\SHPDIMS.DAT") );
	}
	ifs.close();

	ifs.open( ".\\STATIC\\WGTVOL.DAT", ios_base::in | ios_base::binary );
	if ( !ifs.is_open() ) {
		AfxMessageBox( _T("Couldn't open source file .\\STATIC\\WGTVOL.DAT") );
		return false;
	}
	ifs.read( (char*)sm_ShapeInfo.wgtvols, sizeof(WGTVOLS) );
	ifs.seekg( 0, ios_base::end );
	pos = ifs.tellg();
	if ( pos != sizeof(WGTVOLS) ) {
		AfxMessageBox( _T("Please check the source file .\\STATIC\\WGTVOL.DAT") );
	}
	ifs.close();

	ifs.open( ".\\STATIC\\TFA.DAT", ios_base::in | ios_base::binary );
	if ( !ifs.is_open() ) {
		AfxMessageBox( _T("Couldn't open source file .\\STATIC\\TFA.DAT") );
		return false;
	}
	ifs.read( (char*)sm_ShapeInfo.tfas, sizeof(TFAS) );
	//ifs.seekg( 0, ios_base::end );
	pos = ifs.tellg();
	if ( pos != sizeof(TFAS) ) {
		AfxMessageBox( _T("Please check the source file .\\STATIC\\TFA.DAT") );
	}
	ifs.close();

	ifs.open( ".\\STATIC\\OCCLUDE.DAT", ios_base::in | ios_base::binary );
	if ( !ifs.is_open() ) {
		AfxMessageBox( _T("Couldn't open source file .\\STATIC\\OCCLUDE.DAT") );
		return false;
	}
	ifs.read( (char*)sm_ShapeInfo.occlude, sizeof(sm_ShapeInfo.occlude) );
	ifs.seekg( 0, ios_base::end );
	pos = ifs.tellg();
	if ( pos != sizeof(sm_ShapeInfo.occlude) ) {
		AfxMessageBox( _T("Please check the source file .\\STATIC\\OCCLUDE.DAT") );
	}
	ifs.close();

	return true;
}

static const char* GetSingularName( SHAPEID sid )
{
	static char text[64];

	const char* name = ObjName(sid);
	char* out = text;

	if ( *name != '/' ) // Output the first part
	{
		do {
			*out++ = *name++;
		} while ( *name != '/' && *name != '\0' );
		if ( *name == '\0' ) { // should not happen
			ASSERT(FALSE);
		}
		// If there is a first part it is followed by a space
		*out++ = ' ';
	}
	name++;

    // Output the second part
	while ( *name != '/' && *name != '\0' )
		*out++ = *name++;
	if ( *name == '\0' ) { // should not happen
		ASSERT(FALSE);
	}
	name++;

    // Output the third part
	while ( *name != '/' && *name != '\0' )
		*out++ = *name++;
	if ( *name == '\0' ) { // should not happen
		ASSERT(FALSE);
	}
	name++;

	*out++ = 0;

	ASSERT( out - text < sizeof(text) );

	return text;
}

static const char* GetPluralName(SHAPEID sid, int quantity)
{
	static char text[64];

	const char* name = ObjName(sid);

	// Skip the first part
	while ( *name != '/' && *name != '\0' )
		name++;
	if(*name == '\0') { // should not happen
		ASSERT(FALSE);
	}
	name++;

	sprintf( text, "%d ", quantity );
	char* out = text + strlen(text);

    // Output the second part
	while ( *name != '/' && *name != '\0' )
		*out++ = *name++;

	if ( *name == '\0' ) { // should not happen
		ASSERT(FALSE);
	}
	name++;

	// Skip the third part
	while ( *name != '/' && *name != '\0' )
		name++;

	if (*name == '\0') { // should not happen
		ASSERT(FALSE);
	}
	name++;

	while ( *name != '\0' ) // Output the last part
		*out++ = *name++;

	*out++ = 0;

	ASSERT( out - text < sizeof(text) );

	return text;
}

const char* CMapComponent::GetInfoString() const
{
	static char text[80];
	int n = _snprintf( text, sizeof(text), "(%d,%d), (%d,%d,%d), shape(%d,%d)",
        XChunk(), YChunk(), XTile(), YTile(), ZTile(), m_ShapeID.type, m_ShapeID.frame );
	ASSERT(n>=0);
    return text;
}

const char* ObjName(int shnum, int frnum, int quantity)
{
	if ( frnum < 0 ) {
		return (char*)TextFile().ObjData(shnum);
	}

    switch (shnum) // Some special cases!
	{
		case 0x34a: // Reagents
			return (char*)TextFile().ObjData(0x500 + frnum);

		case 0x3bb: // Amulets
			if (frnum < 3)
				return (char*)TextFile().ObjData(0x508 + frnum);
			else
				return (char*)TextFile().ObjData(shnum);

		case 0x179: // Food items
			return (char*)TextFile().ObjData(0x50b + frnum);

		case 0x28a: // Sextants
			return (char*)TextFile().ObjData(0x52c - frnum);

		case 0x2a3:	// Desk items
			return (char*)TextFile().ObjData(0x52d + frnum);

		case 0x390: // "Blood"
			if (frnum < 4)
				return (char*)TextFile().ObjData(0x390);
			else
				return "?";

		default:
			return (char*)TextFile().ObjData(shnum);
	}
}

const char* ObjName(SHAPEID sid)
{
	return ObjName(sid.type,sid.frame);
}

const char* CMapComponent::Name() const
{
	static char text[64];

	const char* name = ObjName(m_ShapeID.type,m_ShapeID.frame);
    if ( strchr(name, '/') == 0 ) {
		if ( m_nQuantity <= 1)
			return name;
        else {
			_snprintf( text, sizeof(text), "%d %s", m_nQuantity, name );
			return text;
		}
	}
	else if ( m_nQuantity <= 1 ) // quantity might be zero?
		return GetSingularName(m_ShapeID);
	else
		return GetPluralName( m_ShapeID, m_nQuantity);
}

CMapComponent::SPACEINFO::SPACEINFO( const CMapComponent* obj, const TFA* tfa, bool occ )
{
	occlude = occ;

	tx = obj->AbsXTile();
	ty = obj->AbsYTile();
	tz = obj->ZTile();

	if ( !obj->m_ShapeID.reflected ) {
        nx = tfa->shape_xsize + 1;
		ny = tfa->shape_ysize + 1;
	}
	else {
        nx = tfa->shape_ysize + 1;
		ny = tfa->shape_xsize + 1;
	}
	nz = tfa->shape_height;

	xleft = tx - nx + 1;
	xright = tx;
	yfar = ty - ny + 1;
	ynear = ty;

	ztop = tz + nz - 1;
	zbot = tz;
    
	if (!nz)		// Flat?
		zbot--;

	const CShapeFrame& frame = ShapesVga().ShapeFrame( obj->m_ShapeID.type, obj->m_ShapeID.frame );
	area.left   = tx * c_tilesize + 7 - frame.HotSpotX();
	area.right  = area.left + frame.Width();
	area.top    = ty * c_tilesize + 7 - frame.HotSpotY();
	area.bottom = area.top + frame.Height();

	// how about wrapping issue?
}

CMapComponent::CMapComponent( SHAPEID id, BYTE xchunk, BYTE ychunk, BYTE xtile, BYTE ytile, BYTE lift, DWORD dwClassType )
	: m_dwFlag(0), m_ShapeID(id), m_WorldPos(xchunk,ychunk,xtile,ytile,lift),
	  m_nQuantity(1), m_nQuality(0), m_dwClassType(dwClassType|CT_COMPONENT)
{
	m_render_seq = 0;

	sm_ComponentCount++;
}

CMapComponent::~CMapComponent(void)
{
	sm_ComponentCount--;
}

void CMapComponent::ClearDependencies()
{
	// First do those we depend on.
	for ( PMapCompVItr x = dependencies.begin(); x != dependencies.end(); ++x )
	{
		PMapCompVItr y = find( (*x)->dependors.begin(), (*x)->dependors.end(), this );
		(*x)->dependors.erase(y);
	}
	dependencies.clear();

	// Now those who depend on us.
    for ( PMapCompVItr x = dependors.begin(); x != dependors.end(); ++x )
	{
		PMapCompVItr y = find( (*x)->dependencies.begin(), (*x)->dependencies.end(), this );
		(*x)->dependencies.erase(y);
	}
	dependors.clear();
}

bool IntersectArea( const RECT& area1, const RECT& area2 )
{
	// 在chunk(54,90)的地方，繪圖有問題，
	// 因為某一物件之右緣剛好碰到另一物件的左緣，
	// 裁定為沒有接觸，因此排列順序錯誤了。
	// 現在把area的上緣和左緣各多減去4，以避免這類的問題。
	RECT a1;
	a1.left   = (area1.left-4 + c_num_pixels) % c_num_pixels;
	a1.top    = (area1.top-4  + c_num_pixels) % c_num_pixels;
	a1.right  = (area1.right  + c_num_pixels) % c_num_pixels;
	a1.bottom = (area1.bottom + c_num_pixels) % c_num_pixels;

	RECT a2;
	a2.left   = (area2.left-4 + c_num_pixels) % c_num_pixels;
	a2.top    = (area2.top-4  + c_num_pixels) % c_num_pixels;
	a2.right  = (area2.right  + c_num_pixels) % c_num_pixels;
	a2.bottom = (area2.bottom + c_num_pixels) % c_num_pixels;

	RECT rc1[4];
	int  cnt1;
	if ( a1.left > a1.right ) {
		if ( a1.top > a1.bottom ) {
			cnt1 = 4;
			SetRect( &rc1[0], a1.left, a1.top, c_num_pixels, c_num_pixels );
			SetRect( &rc1[1], 0,       a1.top, a1.right,     c_num_pixels );
			SetRect( &rc1[2], a1.left, 0,      c_num_pixels, a1.bottom );
			SetRect( &rc1[3], 0,       0,      a1.right,     a1.bottom );
		}
		else {
			cnt1 = 2;
			SetRect( &rc1[0], a1.left, a1.top, c_num_pixels, a1.bottom );
			SetRect( &rc1[0], 0,       a1.top, a1.right,     a1.bottom );
		}
	}
	else {
		if ( a1.top > a1.bottom ) {
			cnt1 = 2;
			SetRect( &rc1[0], a1.left, a1.top, a1.right, c_num_pixels );
			SetRect( &rc1[0], a1.left, 0,      a1.right, a1.bottom );
		}
		else {
			cnt1 = 1;
			rc1[0] = a1;
		}
	}

	RECT rc2[4];
	int  cnt2;
	if ( a2.left > a2.right ) {
		if ( a2.top > a2.bottom ) {
			cnt2 = 4;
			SetRect( &rc2[0], a2.left, a2.top, c_num_pixels, c_num_pixels );
			SetRect( &rc2[1], 0,       a2.top, a2.right,     c_num_pixels );
			SetRect( &rc2[2], a2.left, 0,      c_num_pixels, a2.bottom );
			SetRect( &rc2[3], 0,       0,      a2.right,     a2.bottom );
		}
		else {
			cnt1 = 2;
			SetRect( &rc2[0], a2.left, a2.top, c_num_pixels, a2.bottom );
			SetRect( &rc2[0], 0,       a2.top, a2.right,     a2.bottom );
		}
	}
	else {
		if ( a2.top > a2.bottom ) {
			cnt1 = 2;
			SetRect( &rc2[0], a2.left, a2.top, a2.right, c_num_pixels );
			SetRect( &rc1[0], a2.left, 0,      a2.right, a2.bottom );
		}
		else {
			cnt2 = 1;
			rc2[0] = a2;
		}
	}

	ASSERT( cnt1 == 1 && cnt2 == 1 ); // just want to know where cnt1 != 1 || cnt2 != 1
	for ( int c1 = 0; c1 < cnt1; c1++ ) {
		for ( int c2 = 0; c2 < cnt2; c2++ ) {
			RECT* prc1 = &rc1[c1];
			RECT* prc2 = &rc2[c2];

			if ( prc1->left   >= prc2->right  ||
				 prc1->right  <= prc2->left   ||
				 prc1->top    >= prc2->bottom ||
				 prc1->bottom <= prc2->top )
			{
				// no intersection!
			}
			else {
				return true;
			}
		}
	}

	return false;
}


//
//	Compare ranges along a given dimension.
//
inline void CompareRange
(
	int from1, int to1,		// First object's range.
	int from2, int to2,		// Second object's range.
							// Returns:
	int& cmp,				// -1 if 1st < 2nd, 1 if 1st > 2nd, 0 if equal.
	bool& overlap			// true returned if they overlap.
)
{
	if (to1 < from2) {
		overlap = false;
		cmp = -1;
	}
	else if (to2 < from1) {
		overlap = false;
		cmp = 1;
	}
	else // X's overlap.
	{
		overlap = true;
		if (from1 < from2)
			cmp = -1;
		else if (from1 > from2)
			cmp = 1;
		else if (to1 - from1 < to2 - from2)
			cmp = 1;
		else if (to1 - from1 > to2 - from2)
			cmp = -1;
		else
			cmp = 0;
	}
}

// return -1, this < pComp,  0 if don't care, 1 this > pComp
int CMapComponent::Compare( const CMapComponent* pComp ) const
{
	SPACEINFO inf1( this, &ShapeInfo().tfas[m_ShapeID.type], ShapeInfo().Occlude(m_ShapeID.type) );
	SPACEINFO inf2( pComp,&ShapeInfo().tfas[pComp->m_ShapeID.type], ShapeInfo().Occlude(pComp->m_ShapeID.type) );

	// for debug
	//if ( pComp->m_nXTile == 0 && pComp->m_nYTile == 14 && pComp->m_nLift == 0
	//	&& m_nXTile == 3 && m_nYTile == 14 && m_nLift == 2 )
	//{
	//	int a = 0;
	//}

	// check intersection? check if wrap?
	if ( !IntersectArea( inf1.area, inf2.area ) )
		return 0;

    // Comparisons for a given dimension:
	//   -1 if o1 < o2,
	//    0 if o1 ==o2,
	//    1 if o1 > o2.
	int  xcmp, ycmp, zcmp;
	bool xover, yover, zover;	// True if dim's overlap.

	CompareRange( inf1.xleft, inf1.xright, inf2.xleft, inf2.xright,	xcmp, xover );
	CompareRange( inf1.yfar,  inf1.ynear,  inf2.yfar,  inf2.ynear,  ycmp, yover );
	CompareRange( inf1.zbot,  inf1.ztop,   inf2.zbot,  inf2.ztop,   zcmp, zover );

	int w1 = inf1.area.right - inf1.area.left;
	int w2 = inf2.area.right - inf2.area.left;
	int h1 = inf1.area.bottom - inf1.area.top;
	int h2 = inf2.area.bottom - inf2.area.top;

    if (!xcmp && !ycmp && !zcmp)
		// Same space?
		// Paint biggest area sec. (Fixes plaque at Penumbra's.)
		return (w1 < w2  && h1 < h2) ? -1 : 
			(w1 > w2 && h1 > h2) ? 1 : 0;

    if (xover & yover & zover)
		// Complete overlap?
		if (!inf1.nz)
			// Flat one is always drawn first.
			return !inf2.nz ? 0 : -1;
		else if (!inf2.nz)
			return 1;

	if (xcmp >= 0 && ycmp >= 0 && zcmp >= 0)
		return 1;		// GTE in all dimensions.

	if (xcmp <= 0 && ycmp <= 0 && zcmp <= 0)
		return -1;		// LTE in all dimensions.

	// Y's overlap.
	if (yover)
	{
		if (xover) // X's too?
			return zcmp;
		else if (zover)	// Y's and Z's?
			return xcmp;
		// Just Y's overlap.
		else if (!zcmp) // Z's equal?
			return xcmp;
		else // See if X and Z dirs. agree.
			if (xcmp == zcmp)
				return xcmp;
#if 1 /* Woohoo!  Seems to work without messing up N. Trinsic gate. */
					// Experiment:  Fixes Trinsic mayor
					//   statue-through-roof.
		else if (inf1.ztop/5 < inf2.zbot/5 && inf2.occlude)
			return -1;	// A floor above/below.
		else if (inf2.ztop/5 < inf1.zbot/5 && inf1.occlude)
			return 1;
#endif
		else
			return 0;
	}
	// X's overlap.
	else if (xover)
	{
		if (zover)		// X's and Z's?
			return ycmp;
		else if (!zcmp)		// Z's equal?
			return ycmp;
		else
			return ycmp == zcmp ? ycmp : 0;
	}
	// Neither X nor Y overlap.
	else if (xcmp == -1)		// o1 X before o2 X?
	{
		if (ycmp == -1)		// o1 Y before o2 Y?
					// If Z agrees or overlaps, it's LT.
			return (zover || zcmp <= 0) ? -1 : 0;
	}
	// o1 Y after o2 Y?
	else if (ycmp == 1)
		if (zover || zcmp >= 0)
			return 1;
#if 1	/* So far, this seems to work without causing problems: */
					// Experiment:  Fixes Brit. museum
					//   statue-through-roof.
		else if (inf1.ztop/5 < inf2.zbot/5)
			return -1;	// A floor above.
		else
			return 0;
#endif
	return 0;
}

void CMapComponent::Paint( int ox, int oy, ImageBuffer* pib, RECT* prcClip, bool bDependent )
{
	if ( m_render_seq == CurrentRenderSequence() )
		return;

	m_render_seq = CurrentRenderSequence();

	if ( bDependent ) {
		PMapCompVItr dep = dependencies.begin();
		PMapCompVItr end = dependencies.end();
		for ( ; dep != end; ++dep ) {
			if ( (*dep)->m_render_seq != CurrentRenderSequence() )
				(*dep)->Paint(
					ox + c_chunksize * ((*dep)->XChunk()-XChunk()),
					oy + c_chunksize * ((*dep)->YChunk()-YChunk()),
					pib, prcClip, true );
		}
	}

	if ( ZTile() > g_nSkipLift )
		return;

	// Finally, paint this one.
	int z = ZTile() * 4;
	ox += XTile() * c_tilesize + 7 - z;
	oy += YTile() * c_tilesize + 7 - z;

	if ( ShapeInfo().tfas[m_ShapeID.type].has_translucency )
	{
		ShapesVga().ShapeFrame( m_ShapeID.type, m_ShapeID.frame ).DrawTranslucent( ox, oy, pib, prcClip, g_Xforms, 11 );
	}
	else
	{
		ASSERT( (m_dwClassType & CT_PLAYER) || !m_ShapeID.reflected );
		// only NPCs need to do reflection?
        ShapesVga().Draw( m_ShapeID.type, m_ShapeID.frame, ox, oy, pib, prcClip, m_ShapeID.reflected );
	}
}

void CMapComponent::GetWorldArea( RECT& rc )
{
	const CShapeFrame& frame = ShapesVga().ShapeFrame( m_ShapeID.type, m_ShapeID.frame );
	rc.left   = AbsXTile() * c_tilesize + 7 - 4 * ZTile() - frame.HotSpotX();
    rc.right  = rc.left + frame.Width();
    rc.top    = AbsYTile() * c_tilesize + 7 - 4 * ZTile() - frame.HotSpotY();
	rc.bottom = rc.top + frame.Height();
}

bool CMapComponent::IsInViewArea()
{
    RECT rc;
	GetWorldArea(rc);

    bool bIntersect = IntersectArea( rc, ViewArea() );
	return bIntersect;
}

void CMapComponent::MoveTo( int nAbsTileX, int nAbsTileY, int nLift )
{
	CMapChunk* pCurMapChunk = WorldMap().MapChunk(XChunk(),YChunk());
	ASSERT( pCurMapChunk );

	pCurMapChunk->Remove(this,false);

	// Figure new chunk.
	m_WorldPos.x = nAbsTileX;
	m_WorldPos.y = nAbsTileY;
	m_WorldPos.z = nLift;

	pCurMapChunk = WorldMap().MapChunk(XChunk(),YChunk());
	ASSERT( pCurMapChunk );

	pCurMapChunk->Add(this);
}

bool CMapComponent::IsBlocking( int nAbsTileX, int nAbsTileY, int nLift ) const
{
	int nMyXTile = AbsXTile();
	int nMyYTile = AbsYTile();

	// my x pos is left to nAbsTileX or
	// my y pos is far to nAbsTileY or
	// my z pos is up to nLift
	// then impossibly blocking
	if ( nMyXTile < nAbsTileX || nMyYTile < nAbsTileY || ZTile() > nLift )
		return false;

	TFA& tfa = ShapeInfo().tfas[m_ShapeID.type];
	// if not an obstacle, no blocking
	if ( tfa.shape_height == 0 || !tfa.is_solid )
		return false;

	// contains the tile
	int nXTiles, nYTiles;
	if ( !m_ShapeID.reflected ) {
		nXTiles = tfa.shape_xsize + 1;
		nYTiles = tfa.shape_ysize + 1;
	}
	else {
		nXTiles = tfa.shape_ysize + 1;
		nYTiles = tfa.shape_xsize + 1;
	}
	if ( nMyXTile - nXTiles < nAbsTileX &&
		 nMyYTile - nYTiles < nAbsTileY &&
		 ZTile() + tfa.shape_height > nLift )
	{
		return true;
	}

	return false;
}

int CMapComponent::IsBlocking( int nAbsTileX, int nAbsTileY, int nLift, int nNumXTiles, int nNumYTiles, int nHeight ) const
{
	// return
	// 0: not contained
	// 1: partially contained
	// 2: fully contained

	TFA& tfa = ShapeInfo().tfas[m_ShapeID.type];
	// if not an obstacle, no blocking
	if ( (tfa.shape_height == 0 && ZTile() == 0) || !tfa.is_solid )
		return 0;

	int nX2 = AbsXTile();
	int nY2 = AbsYTile();

	int nX1, nY1;
	if ( !m_ShapeID.reflected ) {
		nX1 = nX2 - tfa.shape_xsize;
		nY1 = nY2 - tfa.shape_ysize;
	}
	else {
		nX1 = nX2 - tfa.shape_ysize;
		nY1 = nY2 - tfa.shape_xsize;
	}

	int nZ1 = ZTile();
	int nZ2 = nZ1 + tfa.shape_height - 1;

	int xsize = nNumXTiles;
	int ysize = nNumYTiles;
	int zsize = nHeight;

	// X1, X2 is the boundary of this object
	// nAbsTileX, nNumXTiles is compared with
	// case 1:
	// |--------|compared
	//      |------|this object
	if ( nX1 > nAbsTileX )
		xsize -= ( nX1 - nAbsTileX );
	// case 2:
	//     |--------|compared
	// |------|this object
	if ( nX2 < nAbsTileX + nNumXTiles - 1 )
		xsize -= ( nAbsTileX + nNumXTiles - 1 - nX2 );
	// case 3:
	// |--|compared         or     |--|compared
	//      |--|this object    |--|this object
	if ( xsize <= 0 )
		return 0;

	if ( nY1 > nAbsTileY )
		ysize -= ( nY1 - nAbsTileY );
	if ( nY2 < nAbsTileY + nNumYTiles - 1 )
		ysize -= ( nAbsTileY + nNumYTiles - 1 - nY2 );
	if ( ysize <= 0 )
		return 0;

	if ( nZ1 > nLift )
		zsize -= ( nZ1 - nLift );
	if ( nZ2 < nLift + nHeight - 1 )
		zsize -= ( nLift + nHeight - 1 - nZ2 );
	if ( zsize <= 0 )
		return 0;

	if ( xsize == nNumXTiles && ysize == nNumYTiles && zsize == nHeight )
		return 2;

	return 1;
}

int CMapComponent::IsBlocking( const TILE3D& tc ) const
{
	return IsBlocking( tc.x, tc.y, tc.z, tc.cx, tc.cy, tc.cz );
}



