#include "StdAfx.h"
#include "MapChunk.h"
#include "Animator.h"
#include "WorldMap.h"

// Blocking Status
union BlockingStatus
{
	DWORD dwIsBlocked;
	struct {
		DWORD lift0:2; DWORD lift1:2; DWORD lift2:2; DWORD lift3:2;
		DWORD lift4:2; DWORD lift5:2; DWORD lift6:2; DWORD lift7:2;
		DWORD lift8:2; DWORD lift9:2; DWORD lifta:2; DWORD liftb:2;
		DWORD liftc:2; DWORD liftd:2; DWORD lifte:2; DWORD liftf:2;
	};
};

CMapChunk::CMapChunk( int abs_chkx, int abs_chky, int nTerrian )
	: m_nAbsChkX(abs_chkx), m_nAbsChkY(abs_chky), m_pTerrian( WorldMap().Terrain(nTerrian) ),
	  from_below(0), from_right(0), from_below_right(0)
{
	m_FirstNonFlat = m_ObjList.end();

	for ( int ty = 0; ty < c_tiles_per_chunk; ty++ ) {
		for ( int tx = 0; tx < c_tiles_per_chunk; tx++ ) {
			SHAPEID id = m_pTerrian[ty][tx];

			const CShapeFrame* pShapeFrame = &ShapesVga().ShapeFrame( id.type, id.frame );
			if ( pShapeFrame->IsRle() )
			{
				if ( ShapeInfo().tfas[id.type].is_animated ) {
					CAnimatedComponent* pNewObj = new CAnimatedComponent( id, abs_chkx, abs_chky, tx, ty, 0 );
					Add(pNewObj);
				}
				else {
                    CTerrainComponent* pNewObj = new CTerrainComponent( id, abs_chkx, abs_chky, tx, ty, 0 );
                    Add(pNewObj);
				}
			}
		}
	}
}

CMapChunk::~CMapChunk(void)
{
	for ( PMapCompLItr i = m_ObjList.begin(); i != m_ObjList.end(); ++i )
	{
		if ( *i )
			delete (*i); // free memory
	}
}

void CMapChunk::AddDependencies( CMapComponent* newobj )
{
	for ( PMapCompLItr i = m_FirstNonFlat; i != m_ObjList.end(); ++i )
	{
		/* Compare returns -1 if lt, 0 if dont_care, 1 if gt. */
		int newcmp = newobj->Compare(*i);
		int cmp = newcmp == -1 ? 1 : newcmp == 1 ? 0 : -1;
		if (!cmp)		// Bigger than this object?
		{
			newobj->dependencies.push_back(*i);
			(*i)->dependors.push_back(newobj);
		}
		else if (cmp == 1)	// Smaller than?
		{
			(*i)->dependencies.push_back(newobj);
			newobj->dependors.push_back(*i);
		}
	}
}

CMapChunk* CMapChunk::AddOutsideDependencies( int abs_chkx, int abs_chky, CMapComponent* newobj)
{
	CMapChunk* p = WorldMap().MapChunk(abs_chkx,abs_chky);
	p->AddDependencies(newobj);
	return p;
}

void CMapChunk::GetWorldArea( RECT& rc )
{
	rc.left   = m_nAbsChkX * c_chunksize;
	rc.top    = m_nAbsChkY * c_chunksize;
	rc.right  = rc.left + c_chunksize;
	rc.bottom = rc.top + c_chunksize;
}

void CMapChunk::Add( CMapComponent* newobj )
{
#if 0
	if (
		   m_nAbsChkX == 56
		&& m_nAbsChkY == 86
		&& newobj->m_nXTile > 1
		&& newobj->m_nXTile < 3
		&& newobj->m_nYTile > 14
		&& newobj->m_nYTile < 16
		//&& !(newobj->m_dwClassType & (CMapComponent::CT_CHARACTER|CMapComponent::CT_IFIX_CPNT|CMapComponent::CT_TERRAIN) )
		)
	{
		TRACE( "x: %d, y: %d, z: %d, type: %d, frame: %d\n",
			newobj->m_nXTile, newobj->m_nYTile, newobj->m_nLift,
			newobj->m_ShapeID.type, newobj->m_ShapeID.frame );
		int test = 0;
	}

#endif
	ASSERT( newobj->XChunk() == m_nAbsChkX && newobj->YChunk() == m_nAbsChkY );

	// insert it berfor the first no flat object if it exists
	PMapCompLItr newItr = m_ObjList.insert( m_FirstNonFlat, newobj );

	int shapeType = newobj->ShapeID().type;

	TFA& tfa = ShapeInfo().tfas[shapeType];
	int nZHeight = tfa.shape_height;
	int nXTileCount;
	int nYTileCount;
	if ( !newobj->ShapeID().reflected ) {
		nXTileCount = tfa.shape_xsize + 1;
		nYTileCount = tfa.shape_ysize + 1;
	}
	else {
		nXTileCount = tfa.shape_ysize + 1;
		nYTileCount = tfa.shape_xsize + 1;
	}

	if ( newobj->ZTile() > 0 || nZHeight > 0 )
	{ // not flat
		AddDependencies(newobj);

		if ( from_below ) // Overlaps from below?
			AddOutsideDependencies( m_nAbsChkX, INCR_CHUNK(m_nAbsChkY), newobj );

		if ( from_right ) // Overlaps from right?
			AddOutsideDependencies( INCR_CHUNK(m_nAbsChkX), m_nAbsChkY, newobj );

		if ( from_below_right )
			AddOutsideDependencies( INCR_CHUNK(m_nAbsChkX), INCR_CHUNK(m_nAbsChkY), newobj );

		// See if newobj extends outside.
		// ...
		// why we need this?
		// For painting algorithm, we draw chunks' objects diagonally NE.
		// We don't care whether the paiting areas of the objects extrude on top and left chunks or not,
		// the painting algorithm can deal with it. But when a object physically extend to the top or left chunks,
		// we need to deal with it by the relation of dependencies.
		bool ext_left =  (newobj->XTile() - nXTileCount) < 0;
		bool ext_above = (newobj->YTile() - nYTileCount) < 0;

		if ( ext_left ) {
            AddOutsideDependencies( DECR_CHUNK(m_nAbsChkX), m_nAbsChkY, newobj )->from_right++;
			if ( ext_above ) {
				AddOutsideDependencies( DECR_CHUNK(m_nAbsChkX), DECR_CHUNK(m_nAbsChkY),	newobj )->from_below_right++;
			}
		}

		if ( ext_above ) {
			AddOutsideDependencies( m_nAbsChkX, DECR_CHUNK(m_nAbsChkY),	newobj )->from_below++;
		}

		m_FirstNonFlat = newItr; // Inserted before old first_nonflat.
	}
}

bool CMapChunk::Remove( CMapComponent* remove, bool bAutoDelete )
{
	PMapCompLItr removeItr = find( m_ObjList.begin(), m_ObjList.end(), remove );
	if ( removeItr == m_ObjList.end() )
		return false;

	int shapeType = remove->ShapeID().type;
	TFA& tfa = ShapeInfo().tfas[shapeType];

	remove->ClearDependencies(); // Remove all dependencies.

	if ( remove->ZTile() > 0 || tfa.shape_height > 0 )
	{
		// See if newobj extends outside.
		// ...
		int nXTileCount, nYTileCount;
		if ( !remove->ShapeID().reflected ) {
			nXTileCount = tfa.shape_xsize + 1;
			nYTileCount = tfa.shape_ysize + 1;
		}
		else {
			nXTileCount = tfa.shape_ysize + 1;
			nYTileCount = tfa.shape_xsize + 1;
		}

		bool ext_left =  (remove->XTile() - nXTileCount) < 0;
		bool ext_above = (remove->YTile() - nYTileCount) < 0;

		if ( ext_left ) {
			CMapChunk* p = WorldMap().MapChunk(DECR_CHUNK(m_nAbsChkX),m_nAbsChkY);
			p->from_right--;

			if ( ext_above ) {
				p = WorldMap().MapChunk(DECR_CHUNK(m_nAbsChkX), DECR_CHUNK(m_nAbsChkY));
				p->from_below_right--;
			}
		}

		if ( ext_above ) {
			CMapChunk* p = WorldMap().MapChunk(m_nAbsChkX, DECR_CHUNK(m_nAbsChkY));
			p->from_below--;
		}
	}

    if ( removeItr == m_FirstNonFlat ) // First nonflat?
	{
		// Update.
		++m_FirstNonFlat;
	}

	m_ObjList.erase( removeItr ); // Remove from list.

	if ( bAutoDelete )
		delete remove;

	return true;
}

void CMapChunk::PaintBase( int ox, int oy, ImageBuffer* pib, RECT* prcClip )
{
	// Paint all the flat scenery
	for ( int ty = 0, y = oy + c_tilesize - 1; ty < c_tiles_per_chunk; ty++, y += c_tilesize ) {
		SHAPEID* pID = &m_pTerrian[ty][0];
		for ( int tx = 0, x = ox + c_tilesize - 1; tx < c_tiles_per_chunk; tx++, x += c_tilesize ) {
			const CShapeFrame* pFrame = &ShapesVga().ShapeFrame( pID->type, pID->frame );
			if ( !pFrame->IsRle() ) {
				pFrame->Draw( x, y, pib, prcClip );
			}
			pID++;
		}
	}
}

void CMapChunk::PaintTerrain( int ox, int oy, ImageBuffer* pib, RECT* prcClip )
{
	// Paint the flat RLE terrain.
	PMapCompLItr objItr = m_ObjList.begin();
	PMapCompLItr objEnd = m_FirstNonFlat;
	for ( ; objItr != objEnd; ++objItr ) {
		(*objItr)->Paint( ox, oy, pib, prcClip, false );
	}
}

void CMapChunk::PaintComponents( int ox, int oy, ImageBuffer* pib, RECT* prcClip )
{
	// Paint non-flat objects
	PMapCompLItr objItr = m_FirstNonFlat;
	PMapCompLItr objEnd = m_ObjList.end();
	for ( ; objItr != objEnd; ++objItr )
	{
        (*objItr)->Paint( ox, oy, pib, prcClip, true );
	}
}

int CMapChunk::FindObjects( int lift, int relX, int relY, PMapCompVector& list ) const
{
	if ( m_ObjList.size() == 0 )
		return 0;

    PMapCompLCItr objItr = m_FirstNonFlat;
    PMapCompLCItr objEnd = m_ObjList.end();

	int cnt = 0;

    for ( ; objItr != objEnd; ++objItr )
	{
		if ( (*objItr)->ZTile() != lift)
			continue;

		const CShapeFrame* pShapeFrame = &ShapesVga().ShapeFrame( (*objItr)->ShapeID().type, (*objItr)->ShapeID().frame );
		int x = relX - ((*objItr)->XTile() * c_tilesize + 7 - lift * 4);
		int y = relY - ((*objItr)->YTile() * c_tilesize + 7 - lift * 4);
		if ( pShapeFrame->HasPoint(x,y,(*objItr)->ShapeID().reflected) ) {
			list.push_back(*objItr);
			++cnt;
		}
	}
	return cnt;
}

CMapComponent* CMapChunk::GetBlockingComponent( int nAbsTileX, int nAbsTileY, int nLift, CMapComponent* pCandidate, bool bRecursive ) const
{
	// get the component that is blocking the specific tile.
	// need to check if from_right, from_below and from_below_right when bRecursive == true
	// in case other objects in those chunks.
	// pCandidate is the candidate
	// return the target object that is contained the tile and its top is highest.
	// otherwise return NULL, no blocking

    PMapCompLCItr objItr = m_FirstNonFlat;
    PMapCompLCItr objEnd = m_ObjList.end();

	CMapComponent* pTarget = pCandidate;
	int nTargetTop = pTarget->ZTile() + ShapeZTileCount( pTarget->ShapeID().type ); // the topest height of the object

    for ( ; objItr != objEnd; ++objItr )
	{
		if ( (*objItr)->IsBlocking( nAbsTileX, nAbsTileY, nLift ) ) {
			if ( pTarget == NULL ) {
                pTarget = *objItr;
				nTargetTop = pTarget->ZTile() + ShapeZTileCount( pTarget->ShapeID().type );
			}
			else {
				int nNewTop = (*objItr)->ZTile() + ShapeZTileCount( (*objItr)->ShapeID().type );
				if ( nNewTop > nTargetTop ) {
					pTarget = *objItr;
					nTargetTop = nNewTop;
				}
			}
		}
	}

	if ( bRecursive ) { // need to check more

		if ( from_right ) {
			CMapChunk* pChunk = WorldMap().MapChunk( INCR_CHUNK(m_nAbsChkX), m_nAbsChkY );
			pTarget = pChunk->GetBlockingComponent( nAbsTileX, nAbsTileY, nLift, pTarget, false );
		}

		if ( from_below ) {
			CMapChunk* pChunk = WorldMap().MapChunk( m_nAbsChkX, INCR_CHUNK(m_nAbsChkY) );
			pTarget = pChunk->GetBlockingComponent( nAbsTileX, nAbsTileY, nLift, pTarget, false );
		}

		if ( from_below_right ) {
			CMapChunk* pChunk = WorldMap().MapChunk( INCR_CHUNK(m_nAbsChkX), INCR_CHUNK(m_nAbsChkY) );
			pTarget = pChunk->GetBlockingComponent( nAbsTileX, nAbsTileY, nLift, pTarget, false );
		}
	}

	return pTarget;
}

// return the count of the blocking components
int CMapChunk::GetBlockingComponents( PMapCompList& candidates, const TILE3D& block ) const
{
	int nCount = 0;
    PMapCompLCItr objItr = m_FirstNonFlat;
    PMapCompLCItr objEnd = m_ObjList.end();

	for ( ; objItr != objEnd; ++objItr )
	{
		if ( 0 != (*objItr)->IsBlocking( block ) )
		{
			candidates.push_back(*objItr);
			nCount++;
		}
	};

	return nCount;
}

bool CMapChunk::IsBlocking( int nAbsTileX, int nAbsTileY, int nLift, int nNumXTiles, int nNumYTiles, int nHeight ) const
{
    PMapCompLCItr objItr = m_FirstNonFlat;
    PMapCompLCItr objEnd = m_ObjList.end();

    for ( ; objItr != objEnd; ++objItr )
	{
		if ( !(*objItr)->IsCharacter() &&
			0 != (*objItr)->IsBlocking( nAbsTileX, nAbsTileY, nLift, nNumXTiles, nNumYTiles, nHeight ) )
		{
			return true;
		}
	}

	return false;
}

