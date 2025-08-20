#pragma once

#include "structs.h"
#include "FlexFile.h"
#include "ShapeFile.h"
#include "MapComponent.h"
#include "MapChunk.h"
#include "WorldClock.h"
#include "Schedule.h"
#include "Usecode.h"
#include "Character.h"
#include "Font.h"

class CWorldMap
{
	friend class CWorldView;
public:
	static CWorldMap sm_Map;

private:
	bool m_bSuperChunkRead[c_num_schunks][c_num_schunks];

	U7MAP		m_BaseMap; // from U7MAP
	U7CHUNKS	m_Terrain; // from U7CHUNK

	bool LoadMap();
	bool LoadTerrain();
	bool LoadNpcs();
	bool LoadNpcItems(map<int,CMapComponent*>& table, istream& is, int offset);

	bool ReadAreaMap( int nMapOx, int nMapOy, int nViewW, int nViewH );
	bool ReadMapData( int nBeginSx, int nBeginSy, int nEndSx, int nEndSy );

	bool GetSuperChunkObjects( int schkx, int schky );	// 0..11, 0..11

	bool GetMapObjects( int schkx, int schky );			// from U7MAP, 0..11, 0..11 
	bool GetIfixObjects( int schkx, int schky );		// from U7IFIX??, 0..0x8F
	bool GetIregObjects( int schkx, int schky );		// from U7IREG??, 0..0x8F

	bool GetIfixChunkObjects( PBYTE pData, DWORD dwSize, int abs_chkx, int abs_chky, int& nItemCount );
	int  GetIregChunkObjects( istream& is, int schkx, int schky, CContainerComponent* pContainer, int& nItemCount );

public:
    CMapChunk*	m_pChunks[c_num_chunks][c_num_chunks];

	CPlayerCharacter*	m_pCharacters[256];
	CParty				m_Party;

	CShapeFile		m_ShapesVga;	// from SHAPES.VGA
    CShapeFile		m_FontsVga;
	CShapeFile		m_SpritesVga;
	CShapeFile		m_FacesVga;
	CShapeFile		m_GumpsVga;

	CFlexFile		m_TextFile;
	CWorldClock		m_Clock;
	CScheduleFile	m_ScheduleFile;
    CUsecode		m_Usecode;

	CUltimaFont		m_Fonts[16];

	DWORD			m_dwRenderSeq;
	RECT			m_rcViewArea;

	CWorldMap();
	~CWorldMap();

	bool Init();
	void Clear();

	void Paint( ImageBuffer* pib, int nMapOX, int nMapOY, RECT* prcClip );

	PU7MAP		BaseMap();
	WORD		BaseMap( int abs_chkx, int abs_chky );
	PU7CHUNKS	Terrain();
	PU7CHUNK	Terrain( int index );
	CMapChunk*	MapChunk( int abs_chkx, int abs_chky );
	CMapChunk*	MapChunkUnSafe( int abs_chkx, int abs_chky );

	CMapComponent* FindObject( int worldX, int worldY ) const;
	int FindObjects( int lift, int worldX, int worldY, vector<CMapComponent*>& list ) const;
	CPlayerCharacter* FindCharacter( const char* pszName ) const;

	CMapComponent* GetBlockingComponent( int nAbsTileX, int nAbsTileY, int nLift );

	int GetBlockingComponents( PMapCompList& candidates, const TILE3D& block ) const;

	int IsBlocking( int nAbsTileX, int nAbsTileY, int nLift, int nNumXTiles, int nNumYTiles, int nHeight );

	void Teleport();

	void UpdateNpcSchedule(int nHour3); // called by CWorldClock
};

inline CWorldMap& WorldMap()
{
	return CWorldMap::sm_Map;
}

inline
PU7MAP CWorldMap::BaseMap()
{
	return m_BaseMap;
}

inline
WORD CWorldMap::BaseMap( int abs_chkx, int abs_chky )
{
	return m_BaseMap[abs_chky][abs_chkx];
}

inline
PU7CHUNKS CWorldMap::Terrain()
{
	return m_Terrain;
}

inline
PU7CHUNK CWorldMap::Terrain( int index )
{
	return m_Terrain[index];
}

inline CPlayerCharacter* Character(int index)
{
	return CWorldMap::sm_Map.m_pCharacters[index];
}

inline CPlayerCharacter* Avatar()
{
	return CWorldMap::sm_Map.m_pCharacters[0];
}

inline CParty& Party()
{
	return CWorldMap::sm_Map.m_Party;
}

inline CShapeFile& ShapesVga()
{
	return CWorldMap::sm_Map.m_ShapesVga;
}

inline CShapeFile& FacesVga()
{
	return CWorldMap::sm_Map.m_FacesVga;
}

inline CShapeFile& FontsVga()
{
	return CWorldMap::sm_Map.m_FontsVga;
}

inline CShapeFile& SpritesVga()
{
	return CWorldMap::sm_Map.m_SpritesVga;
}

inline CShapeFile& GumpsVga()
{
	return CWorldMap::sm_Map.m_GumpsVga;
}

inline CFlexFile& TextFile()
{
	return CWorldMap::sm_Map.m_TextFile;
}

inline CUltimaFont& Font(int index)
{
	return CWorldMap::sm_Map.m_Fonts[index];
}

inline DWORD CurrentRenderSequence()
{
	return CWorldMap::sm_Map.m_dwRenderSeq;
}

inline void NextRenderSequence()
{
	CWorldMap::sm_Map.m_dwRenderSeq++;
}

inline RECT& ViewArea()
{
	return CWorldMap::sm_Map.m_rcViewArea;
}

inline CWorldClock& WorldClock()
{
	return CWorldMap::sm_Map.m_Clock;
}

inline CScheduleFile& ScheduleFile()
{
	return CWorldMap::sm_Map.m_ScheduleFile;
}

inline CUsecode& Usecode()
{
	return CWorldMap::sm_Map.m_Usecode;
}

