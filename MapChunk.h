#pragma once

#include "structs.h"
#include "MapComponent.h"

class CMapChunk
{
private:
	// Absolute chunk coords. of this. 0..191, 0..191
	BYTE				m_nAbsChkX;
	BYTE				m_nAbsChkY;

	// Flat landscape tiles.
	PU7CHUNK			m_pTerrian;

	// first in list of all objs.  'Flat' objs. (lift=0,ht=0) stored 1st.
	PMapCompList		m_ObjList;
	// first nonflat in 'objects'.
	PMapCompLItr		m_FirstNonFlat;

	// Counts of overlapping objects from chunks below, to right.
	BYTE				from_below;
	BYTE				from_right;
	BYTE				from_below_right;

	void AddDependencies( CMapComponent* newobj );
	CMapChunk* AddOutsideDependencies( int abs_chkx, int abs_chky, CMapComponent* newobj);

public:
	CMapChunk( int abs_chkx, int abs_chky, int nTerrian );
	~CMapChunk(void);

	void GetWorldArea( RECT& rc ); // get the absolute area in the world map (in pixels)

	void Add( CMapComponent* newobj ); // Add an object.
	bool Remove( CMapComponent* remove, bool bAutoDelete );

	void PaintBase( int ox, int oy, ImageBuffer* pib, RECT* prcClip );			// Paint all the flat scenery.
	void PaintTerrain( int ox, int oy, ImageBuffer* pib, RECT* prcClip );		// Paint the flat RLE terrain.
	void PaintComponents( int ox, int oy, ImageBuffer* pib, RECT* prcClip );	// Paint the chunks' objects

	int FindObjects( int lift, int relX, int relY, PMapCompVector& list ) const;

	CMapComponent* GetBlockingComponent( int nAbsTileX, int nAbsTileY, int nLift, CMapComponent* pCandidate = NULL, bool bRecursive = true ) const;

	int  GetBlockingComponents( PMapCompList& candidates, const TILE3D& block ) const;

	bool IsBlocking( int nAbsTileX, int nAbsTileY, int nLift, int nNumXTiles, int nNumYTiles, int nHeight ) const;
};

