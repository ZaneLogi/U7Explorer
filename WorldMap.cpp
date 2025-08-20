#include "StdAfx.h"
#include "WorldMap.h"
#include "Animator.h"
#include "Egg.h"

#define DUMPMSG 0
#if DUMPMSG
   #define DbgPrint TRACE
#else
   #define DbgPrint __noop
#endif

//
// Global object represents the world map
//
CWorldMap CWorldMap::sm_Map;

//
// class CWorldMap
//
CWorldMap::CWorldMap()
{
	memset( m_pChunks, 0, sizeof(m_pChunks) );
}

CWorldMap::~CWorldMap()
{
	Clear();
}

bool CWorldMap::Init()
{
	ASSERT( this == &CWorldMap::sm_Map );

	Clear();

	// Loading the time in the system
	DbgPrint( _T("GAMETIMM.DAT loading...\n") );
	if ( !m_Clock.Load() )
		return false;

	// Loading .\\STATIC\\USECODE
	DbgPrint( _T("USECODE loading...\n") );
	if ( !m_Usecode.Load() )
		return false;

	//
	// Loading shapes files, SHAPES.VGA, FONTS.VGA, SPRITES.VGA, FACES.VGA, GUMPS.VGA
	//
	DbgPrint( _T("SHAPES.VGA loading...\n") );
	if ( !m_ShapesVga.Load( ".\\STATIC\\SHAPES.VGA" ) )
		return false;

	DbgPrint( _T("FONTS.VGA loading...\n") );
	if ( !m_FontsVga.Load( ".\\STATIC\\FONTS.VGA" ) )
		return false;

	DbgPrint( _T("SPRITES.VGA loading...\n") );
	if ( !m_SpritesVga.Load( ".\\STATIC\\SPRITES.VGA" ) )
		return false;

	DbgPrint( _T("FACES.VGA loading...\n") );
	if ( !m_FacesVga.Load( ".\\STATIC\\FACES.VGA" ) )
		return false;

	DbgPrint( _T("GUMPS.VGA loading...\n") );
	if ( !m_GumpsVga.Load( ".\\STATIC\\GUMPS.VGA" ) )
		return false;

	// Initialize CUltimaFont m_Fonts[16]
	int nFontCount = m_FontsVga.ShapeCount();
	for ( int fc = 0; fc < nFontCount; fc++ ) {
		m_Fonts[fc].Init( m_FontsVga.Shape(fc) );
	}

	//
	// Loading text file, for the texts using in the system
	//
	DbgPrint( _T("TEXT.FLX loading...\n") );
    if ( !m_TextFile.Open( ".\\STATIC\\TEXT.FLX" ) )
		return false;

	//
	// Loading shape information, SHPDIMS.DAT, WGTVOL.DAT, TFA.DAT, OCCLUDE.DAT 
	//
	DbgPrint( _T("Shape Info loading...\n") );
	if ( !CMapComponent::LoadShapeInfo() )
		return FALSE;

	// Loading U7MAP that contains the terrian indices in U7CHUNKS.
	DbgPrint( _T("U7MAP loading...\n") );
	if ( !LoadMap() )
		return false;

	// Loading U7CHUNKS that composes the 3072 basic terrian chunks.
	DbgPrint( _T("U7CHUNKS loading...\n") );
	if ( !LoadTerrain() )
		return false;

	// Loading the schedules for NPCs
	DbgPrint( _T("SCHEDULE.DAT loading...\n") );
	if ( !m_ScheduleFile.Load() )
        return false;

	// Loading NPC data including Avatar
	DbgPrint( _T("U7NBUF & U7IBUF loading...\n") );
	if ( !LoadNpcs() )
		return false;

	DbgPrint( _T("MAPCOORDS.DAT loading...\n") );
	ifstream f(".\\GAMEDAT\\MAPCOORD.DAT", ios_base::in|ios_base::binary);
	if ( f.is_open() ) {
		MAPCOORD coord;
		f.read( (char*)&coord, sizeof(coord) );
		f.close();
	}

	// set the global renderring sequence number to be 0.
	m_dwRenderSeq = 0;

	// for file data check!!!
	// read in all terrain, ifix, ireg objects
	// consume time very much
#if 0
    for ( int sy = 0; sy < c_num_schunks; sy++ ) {
		for ( int sx = 0; sx < c_num_schunks; sx++ ) {
			if ( m_bSuperChunkRead[sy][sx] == false ) {
				CWaitCursor cur;
				if ( !GetSuperChunkObjects(sx,sy) )
				{
					return false;
				}
			}
		}
	}
#endif

	return true;
}

void CWorldMap::Clear()
{
	for ( int y = 0; y < c_num_chunks; y++ ) {
		CMapChunk** p = &m_pChunks[y][0];
		for ( int x = 0; x < c_num_chunks; x++, p++ ) {
			if ( *p ) {
				delete (*p);
				*p = NULL;
			}
		}
	}

	memset( m_bSuperChunkRead, 0, sizeof(m_bSuperChunkRead));

	TimeQueue().Clear();
}

bool CWorldMap::LoadMap()
{
	ifstream ifs( ".\\STATIC\\U7MAP", ios_base::in | ios_base::binary );

	if ( !ifs.is_open() ) {
		AfxMessageBox( _T("Couldn't open source file .\\STATIC\\U7MAP") );
		return false;
	}

	WORD chunkID[c_chunks_per_schunk][c_chunks_per_schunk]; // 16 x 16
	for ( int y = 0; y < c_num_schunks; y++ ) { // 12 x 12
		for ( int x = 0; x < c_num_schunks; x++ ) {
			ifs.read( (char*)&chunkID[0][0], sizeof(chunkID) );

			WORD* pDst = &m_BaseMap[ y * c_chunks_per_schunk ][ x * c_chunks_per_schunk ];
			for ( int h = 0; h < c_chunks_per_schunk; h++ ) {
				memcpy( pDst, chunkID[h], sizeof(WORD) * c_chunks_per_schunk );
				pDst += c_num_chunks;

#if DUMPMSG
				for ( int w = 0; w < c_chunks_per_schunk; w++ ) {
					switch ( chunkID[h][w] ) {
						case 1843:
							DbgPrint( "1843 - %d,%d\n", x*16+w, y*16+h );
							break;
						case 1844:
							DbgPrint( "1844 - %d,%d\n", x*16+w, y*16+h );
							break;
					}
				}
#endif
			}
		}
	}

	return true;
}

bool CWorldMap::LoadTerrain()
{
	ifstream ifs( ".\\STATIC\\U7CHUNKS", ios_base::in | ios_base::binary );

	if ( !ifs.is_open() ) {
		AfxMessageBox( _T("Couldn't open source file .\\STATIC\\U7CHUNKS") );
		return false;
	}

	ifs.read( (char*)&m_Terrain[0][0][0], sizeof(m_Terrain) );

	// fix the terrain
#pragma message( "@@@ Fix the terrain for id = 1843, 1844!!!" )
	for ( int i = 1843; i <= 1844; i++ ) {
		PU7CHUNK p = m_Terrain[i];
		for ( int y = 0; y < 16; y++ ) {
			for ( int x = 0; x < 16; x++ ) {
				SHAPEID id = p[y][x];
                if ( id.frame >= ShapesVga().Shape(id.type).FrameCount() )
				{
					DbgPrint( "FIX chunk %d, x %2d, y %2d - type %d, frame %d\n", i, x, y, id.type, id.frame );
					p[y][x].frame = 0;
				}
			}
		}
	}

	//for ( int c = 0; c < 3072; c++ ) {
	//	for ( int y = 0; y < 16; y++ ) {
	//		for ( int x = 0; x < 16; x++ ) {
	//			SHAPEID id = Terrain(c)[y][x];
	//			CShapeFrame* p = ShapesVga()->ShapeFrame(id.type,id.frame);
	//			if ( id.reserved == 0 && p->IsRle() )
	//				TRACE( "%d - %d %d - %d %d\n", c, x, y, id.type, id.frame );
	//		}
	//	}
	//}
	return true;
}

bool CWorldMap::LoadNpcs()
{
	ifstream file;
	file.open( ".\\GAMEDAT\\PARTY", ios_base::in | ios_base::binary );
	if ( !file.is_open() ) {
		AfxMessageBox( _T("Couldn't open source file .\\STATIC\\PARTY") );
		return false;
	}
	WORD party[8];
	BYTE party_count;
	file.read( (char*)party, sizeof(party) );
	file.read( (char*)&party_count, sizeof(party_count) );
	file.close();

	file.open( ".\\GAMEDAT\\ITEMNODE.DAT", ios_base::in | ios_base::binary );
	if ( !file.is_open() ) {
		AfxMessageBox( _T("Couldn't open source file .\\GAMEDAT\\ITEMNODE.DAT") );
		return false;
	}
	ITEMNODE itemnode;
	file.read( (char*)&itemnode, sizeof(itemnode) );
	int fsize = file.tellg();
	file.close();

	//for ( int i = 0; i < 4; i++ ) {
	//	TRACE( "%d) Region %02x\n", i, itemnode.regionIDs[i] );
	//	for ( int j = 0; j < 16; j++ ) {
	//		for ( int k = 0; k < 16; k++ ) {
	//			TRACE( "%04x ", itemnode.regions[i][j][k] );
	//		}
	//		TRACE( "\n" );
	//	}
	//}

#if 0
	CFlexFile file;
	if ( !file.Open( ".\\STATIC\\INITGAME.DAT" ) ) {
		AfxMessageBox( _T("Couldn't open source file .\\STATIC\\INITGAME.DAT") );
		return false;
	}

	PBYTE p = file.ObjData(0);
	ASSERT( 0 == strcmp( (char*)p, "npc.dat" ) );

	p += 13;

	int num_npc1 = READ_U2(p);
	int num_npc2 = READ_U2(p);
	int num_npcs = num_npc1 + num_npc2;

	for ( int npc_num = 0; npc_num < num_npcs; npc_num++ )
	{
		bool has_usecode = (npc_num < num_npc1); // true if a 'type1' NPC.

		// Get chunk/tile coords.
		int xloc = READ_U1(p);
		int yloc = READ_U1(p);

		// Read & set shape #, frame #.
		SHAPEID shapeId;
		shapeId.value = READ_U2(p);

		// Inventory flag.
		int iflag1 = READ_U2(p);
		// We're going to use these bits.
		// iflag1:0 == has_contents.
		// iflag1:1 == sched. usecode follows,
		//   possibly empty.
		// iflag1:2 == usecode # assigned by
		//   ES, so always use it.

		bool has_contents = (iflag1&1)!=0;
		bool read_sched_usecode = (iflag1&2)!=0;
		bool usecode_assigned = (iflag1&4)!=0;

		// Superchunk #.
		int schunk = READ_U1(p);

		p++; // Skip next byte.

		// Get usecode function #.
		int usefun = READ_U2(p);

		// Lift is high 4 bits.
		int lift = (usefun >> 12);

		int usecode = usefun & 0xfff;

		// Need this for BG. (Not sure if SI.)
		if ( npc_num >= 0 && npc_num < 256 )
			usecode = 0x400 + npc_num;
		// Watch for new NPC's added.
		else if ((!has_usecode && !usecode_assigned && usecode != 0x400 + npc_num) || usecode == 0xfff)
			usecode = -1; // Let's try this. Guessing:  !!  (Want to get signed.)

        int health_val = READ_U1(p);

		p += 1; // Skip 1 byte.

		NPCDAT* pNpcDat = (NPCDAT*)p;
		p += sizeof(NPCDAT);

		// Get abs. chunk. coords. of schunk.
		int scy = 16*(schunk/12) + (yloc>>4);
		int scx = 16*(schunk%12) + (xloc>>4);

		// Get tile #'s.
		int tilex = xloc & 0xf;
		int tiley = yloc & 0xf;

		TRACE( "%3d) Name: %-16s, (%04x,%04x), shape %4d\n",
			npc_num, pNpcDat->name,
			scx*16+tilex, scy*16+tiley, shapeId.type );

		CMapComponent* pobj = new CMapComponent( shapeId, scx, scy, tilex, tiley, lift );
		MapChunk(scx,scy)->Add(pobj);

		if ( *p != 6 && *p != 12 )
			continue;

		// Inventory?  Read.
		//if (has_contents)
		{
			int in_container = 0;
			int len;
			while ( (len = READ_U1(p)) > 0 ) {
				if ( len == 1 ) {
					ASSERT(in_container);
					in_container--;
					continue;
				}

				TRACE( "%04X: ", p-1-file.ObjData(0) );

				ASSERT( len == 6 || len == 0xC );
				HexDump( p-1, len+1, 0 );
                p += len;

				if ( len == 0x0C )
					in_container++;
			}
		}
	}

	int read = (int)(p - file.ObjData(0));
	int size = file.ObjSize(0);

#else
	ifstream u7ibuf( ".\\GAMEDAT\\U7IBUF.DAT", ios_base::in | ios_base::binary );
	if ( !u7ibuf.is_open() ) {
		AfxMessageBox( _T("Couldn't open source file .\\GAMEDAT\\U7IBUF.DAT") );
		return false;
	}

	//WORD wBlock = itemnode.firstFree;
	//WORD wFreeBlocks = itemnode.countFree;
	//BYTE block[8];

	//while ( u7ibuf.good() && wBlock ) {
	//	u7ibuf.seekg(wBlock);
	//	u7ibuf.read( (char*)block, 8 );
	//	TRACE( "Block %04Xh: %02X %02X %02X %02X %02X %02X %02X %02X\n", wBlock, block[0], block[1], block[2], block[3], block[4], block[5], block[6], block[7] );
	//	wBlock = block[0]|(block[1]<<8);
	//	wFreeBlocks--;
	//}
	//ASSERT(wFreeBlocks==0);

	ifstream u7nbuf( ".\\GAMEDAT\\U7NBUF.DAT", ios_base::in | ios_base::binary );
	if ( !u7nbuf.is_open() ) {
		AfxMessageBox( _T("Couldn't open source file .\\GAMEDAT\\U7NBUF.DAT") );
		return false;
	}

	for ( int i = 0; i < 256; i++ ) {
		// read NPC info from U7NBUF.DAT
		NPCDAT npc;
		u7nbuf.read( (char*)&npc, sizeof(npc) );

		// seek to the offset in npc.reference
		u7ibuf.seekg( npc.reference );
#pragma message ("@@@ Fix the face number!!!")
		if ( npc.face_num != i ) { // fix for 2 and 112
			npc.face_num = i;
		}

		int nPartyId = -1;
		for ( BYTE m = 0; m < party_count; m++ ) {
			if ( party[m] == npc.reference ) {
				nPartyId = m;
				break;
			}
		}

		// read in 8 bytes for region, x, y, lift, shape id,
		U7IBUFNPC npcblk;
        u7ibuf.read( (char*)&npcblk, sizeof(npcblk) );
		//HexDump( &npcBlk, 8, 0 );

        BYTE x = npcblk.x;
		BYTE y = npcblk.y;

		SHAPEID sid = npcblk.sid;

		u7ibuf.seekg( npcblk.extra );
		U7IBUFNPCEXTRA npcblk2;
		u7ibuf.read( (char*)&npcblk2, sizeof(npcblk2) );
		//HexDump( &npcblk2, 8, 0 );

		BYTE region = npcblk2.region;
		BYTE npcId  = npcblk2.id; // zero-based
		BYTE lift   = (npcblk2.lift >> 4);

		int sx = region%12;
		int sy = region/12;

		int chkx = sx*16+(x>>4);
		int chky = sy*16+(y>>4);

		int tilex = (x&0x0f);
		int tiley = (y&0x0f);

		//TRACE( "%3d %04X %04X) %-16s x(%03x) y(%03x) z(%d) shape(%4d) frame(%2d), reflected(%d), chunk(%3d,%3d), dir(%d), schedule(%2d %-10s %4X %4X)\n",
		//	i, npc.index, npc.reference, npc.name, (sx<<8) + x, (sy<<8) + y, lift, sid.type, sid.frame, sid.reflected,
		//	chkx, chky, npc.direction, 
		//	npc.next_schedule, CScheduleFile::Name[npc.next_schedule], npc.schedule_loc_x, npc.schedule_loc_y );

		ASSERT(  (nPartyId<0&&!npc.inparty) || (nPartyId>=0&&npc.inparty) );
		m_pCharacters[i] = new CPlayerCharacter( i, nPartyId, &npc, sid, chkx, chky, tilex, tiley, lift );
		CMapComponent* pobj = m_pCharacters[i];
		MapChunk(chkx,chky)->Add(pobj);

		if ( nPartyId >= 0 ) {
            m_Party.Add( m_pCharacters[i] );
		}

		// read in the objects
		map< int, CMapComponent* > table;
		table[npc.reference] = pobj;

		LoadNpcItems( table, u7ibuf, npcblk2.next );
	}


#endif

	return true;
}

bool CWorldMap::LoadNpcItems(map<int,CMapComponent*>& table, istream& is, int offset)
{
    while ( offset > 0 )
	{
		is.seekg(offset);
		ASSERT( !is.eof() );

		//TRACE( "%04X: ", offset );

        U7IBUFITEM item;
		is.read( (char*)&item, sizeof(item) );
		//TRACE( "%-16s - ", ObjName(item.sid.type,item.sid.frame) );
		//HexDump( (PBYTE)&item, 8, 0 );

		ASSERT( table.find(item.owner) != table.end() );

        CMapComponent* pParent = table[item.owner];
		ASSERT( pParent->IsContainer() );
		CContainerComponent* pContainer = (CContainerComponent*)pParent;

		switch ( ShapeClass(item.sid)  ) {
		case is_spellbook:
			{
                ASSERT( item.sid.type == 0x02F9 );
				// spellbook
				U7IBUFSPELLBOOK* p = (U7IBUFSPELLBOOK*)&item;
				is.seekg( p->extra );
				U7IBUFSPELLEXTRA1 extra1;
				is.read( (char*)&extra1, sizeof(extra1) );
				is.seekg( extra1.extra );
				U7IBUFSPELLEXTRA2 extra2;
				is.read( (char*)&extra2, sizeof(extra2) );

				BYTE circles[9];
				circles[0] = extra1.circle0;
				circles[1] = extra1.circle1;
				circles[2] = extra1.circle2;
				circles[3] = extra1.circle3;
				circles[4] = extra1.circle4;
				circles[5] = extra2.circle5;
				circles[6] = extra2.circle6;
				circles[7] = extra2.circle7;
				circles[8] = extra2.circle8;
				CSpellBook* pBook = new CSpellBook( item.sid, circles, 0, 0 );
				pContainer->Add(pBook);

				ASSERT( table.find(offset) == table.end() );
				table[offset] = pBook;

				offset = item.next;
			}
			break;

		case is_container:
			{
                is.seekg( ((U7IBUFCONTAINER*)&item)->extra );
				U7IBUFITEMEXTRA item2;
				is.read( (char*)&item2, sizeof(item2) );
				//TRACE( "extra - " );
				//HexDump( (PBYTE)&item2, 8, 0 );

                CContainerComponent* pcc = new CContainerComponent( item.sid, 0, 0, 0, 0, 0 );
				pContainer->Add(pcc);

				ASSERT( table.find(offset) == table.end() );
				table[offset] = pcc;

				if ( item2.next ) {
					// contains something
					LoadNpcItems( table, is, item2.next );
				}
				else {
					//TRACE( "NOTHING!!!\n" );
				}
				
				offset = item.next;
			}
			break;

		case is_hatchable:
		case is_barge:
		case is_virtue_stone:
			ASSERT(FALSE);
			break;

		default:
			{
				CIregComponent* pic = new CIregComponent( item.sid, 0, 0, 0, 0, 0 );
				if ( ShapeClass(item.sid) == has_quantity && item.countable ) {
					pic->Quantity() = item.quantity;
				}
				pContainer->Add(pic);
				
				offset = item.next;
			}
			break;
		}
	}

	return true;
}

bool CWorldMap::ReadAreaMap( int nMapOx, int nMapOy, int nViewW, int nViewH )
{
	// read in the data before renderring
	// algorithm:
	// begin = pos / c_superchunksize <= where the first pixel resides in the superchunk
	// end   = ( (pos + size + c_chunksize + c_superchunksize - 1)/ c_superchunksize ) % c_num_schunks;
	//    pos + size <= where the last pixel resides
	//    pos + size + c_chunksize <= more one chunk is needed for renderring
	//    pos + size + c_chunksize + c_chunksize <= more one chunk is needed for CWorldView::Paint()
	//    (pos + size + c_chunksize + c_chunksize)/ c_superchunksize <= where the last pixel resides in the superchunk.
	// ++end <= increase one for next superchunk because of the 'end' is not loaded
	int nBeginSx = nMapOx / c_superchunksize;
	int nEndSx   = ((nMapOx+nViewW+c_chunksize+c_chunksize) / c_superchunksize) % c_num_schunks;
	nEndSx = (nEndSx+1)%c_num_schunks;

	int nBeginSy = nMapOy / c_superchunksize;
	int nEndSy   = ((nMapOy+nViewH+c_chunksize+c_chunksize) / c_superchunksize) % c_num_schunks;
	nEndSy = (nEndSy+1)%c_num_schunks;

	return ReadMapData( nBeginSx, nBeginSy, nEndSx, nEndSy );
}

bool CWorldMap::ReadMapData( int nBeginSx, int nBeginSy, int nEndSx, int nEndSy )
{
	// Read in "map", "ifix" objects for all visible superchunks.
	for ( int sy = nBeginSy; sy != nEndSy; sy = (sy+1) % c_num_schunks ) {
		for ( int sx = nBeginSx; sx != nEndSx; sx = (sx+1) % c_num_schunks ) {
			if ( m_bSuperChunkRead[sy][sx] == false ) {
				CWaitCursor cur;
				if ( !GetSuperChunkObjects(sx,sy) )
				{
					return false;
				}
			}
		}
	}

	return true;
}

bool CWorldMap::GetSuperChunkObjects( int schkx, int schky )
{
	if ( !GetMapObjects(schkx,schky) )
		return false;

	if ( !GetIfixObjects(schkx,schky) )
		return false;

	if ( !GetIregObjects(schkx,schky) )
		return false;

	m_bSuperChunkRead[schky][schkx] = true;
	return true;
}

bool CWorldMap::GetMapObjects( int schkx, int schky )
{
	int abs_chkx = schkx * c_chunks_per_schunk;
	int abs_chky = schky * c_chunks_per_schunk;

	for ( int y = 0; y < c_chunks_per_schunk; y++ ) {
		for ( int x = 0; x < c_chunks_per_schunk; x++ ) {
			// let MapChunk() to allocate memory if needed.
			CMapChunk* pMapChunk = MapChunk( abs_chkx+x, abs_chky+y );
			if ( pMapChunk == NULL )
				return false;
		}
	}

	return true;
}

bool CWorldMap::GetIfixObjects( int schkx, int schky )
{
	char filename[64];
	sprintf( filename, ".\\STATIC\\U7IFIX%02X", schkx + schky * c_num_schunks );
	CFlexFile ff;
	if ( !ff.Open( filename ) ) {
		AfxGetMainWnd()->MessageBox( filename, _T("Fail to read the file.") );
		return false;
	}

	ASSERT( ff.ObjCount() == 256 );
	TRACE( "%s ", filename );

	int abs_chkx = schkx * c_chunks_per_schunk;
	int abs_chky = schky * c_chunks_per_schunk;
	int itemsLoaded = 0;

	for ( int y = 0; y < c_chunks_per_schunk; y++ ) {
		for ( int x = 0; x < c_chunks_per_schunk; x++ ) {
			int nChunkIndex = x + y * c_chunks_per_schunk;
			int n;
			GetIfixChunkObjects( ff.ObjData(nChunkIndex), ff.ObjSize(nChunkIndex), abs_chkx+x, abs_chky+y, n );
			itemsLoaded += n;
		}
	}

	TRACE( "(%d items)\n", itemsLoaded );

	return true;
}

bool CWorldMap::GetIregObjects( int schkx, int schky )
{
	char filename[64];
	sprintf( filename, ".\\GAMEDAT\\U7IREG%02X", schkx + schky * c_num_schunks );

	ifstream ifs( filename, ios_base::in | ios_base::binary );
	if ( !ifs.is_open() ) {
		AfxGetMainWnd()->MessageBox( filename, _T("Fail to read the file.") );
		return false;
	}

	TRACE( "%s ", filename );

	ifs.seekg( 0, ios_base::end );
	long lFileSize = ifs.tellg();

	ifs.seekg(0);

	// reg_items = 16x16 chk_items (one for each chunk of the region)
	// chk_items = item, item, ..., item, 00 (or just 00 if no item for this chunk)

    int abs_chkx = schkx * c_chunks_per_schunk;
	int abs_chky = schky * c_chunks_per_schunk;
	int itemsLoaded = 0;

	for ( int y = 0; y < c_chunks_per_schunk; y++ ) {
		for ( int x = 0; x < c_chunks_per_schunk; x++ ) {
			int n = 0;
			if ( GetIregChunkObjects( ifs, abs_chkx+x, abs_chky+y, false, n ) < 0 )
				return false;
			itemsLoaded += n;
		}
	}

	TRACE( "(%d items)\n", itemsLoaded );

	long lCurPos = ifs.tellg();
    ASSERT( lCurPos == lFileSize );

	return true;
}

bool CWorldMap::GetIfixChunkObjects( PBYTE pData, DWORD dwSize, int abs_chkx, int abs_chky, int& nItemCount )
{
	nItemCount = 0;
	if ( pData == NULL || dwSize == 0 ) // Nothing there?
		return true;

	ASSERT( dwSize % sizeof(U7IFIX) == 0 );
    nItemCount = dwSize / sizeof(U7IFIX);

	U7IFIX* p = (U7IFIX*)pData;
	for ( int i = 0; i < nItemCount; i++ ) {
		// add to objlist
		if ( ShapeTfaInfo(p->shapeId.type).is_animated ) {
			ASSERT(FALSE); // In fact, no animated ifix object found when testing
#pragma message( "@@@ CAnimatedIfixComponent not yet found in U7 Black Gate!!!" )
			CAnimatedIfixComponent* pNewObj = new CAnimatedIfixComponent(p,abs_chkx,abs_chky);
			MapChunk(abs_chkx,abs_chky)->Add(pNewObj);
		}
		else {
			CIfixComponent* pNewObj = new CIfixComponent(p,abs_chkx,abs_chky);
			MapChunk(abs_chkx,abs_chky)->Add(pNewObj);
		}		
		p++;
	}

	ASSERT( p - (U7IFIX*)pData == nItemCount );

	return true;
}

int CWorldMap::GetIregChunkObjects( istream& is, int abs_chkx, int abs_chky, CContainerComponent* pContainer, int& nItemCount )
{
	int rel_chkx = abs_chkx % c_chunks_per_schunk;
	int rel_chky = abs_chky % c_chunks_per_schunk;

	while ( 1 ) {
		int stream_offset = is.tellg();
		int entlen = is.get();
		if ( is.eof() ) {
			ASSERT(FALSE);
            return -1;
		}

		if ( entlen == 0 || entlen == 1 ) {
			// end of a chunk or
            // end of items in a container
			if ( entlen == 0 && pContainer ) {
				TRACE( "Not a good parsing!!!\n" );
				ASSERT(FALSE);
			}
			return entlen;
		}

		ASSERT( entlen == 6 || entlen == 12 || entlen == 18 );

		U7IREG item;
		item.size = entlen;
		is.read( (char*)&item.xy, entlen );

		nItemCount++;

		ASSERT( pContainer || rel_chkx == item.xy.xchunk );
		ASSERT( pContainer || rel_chky == item.xy.ychunk );

        switch ( ShapeClass(item.shapeId) ) {
		case is_spellbook:
			{
				// for spellbook
				ASSERT( entlen == 18 );
				ASSERT( item.shapeId.type == 761 );

				CSpellBook* pNewObj = new CSpellBook( &item, abs_chkx, abs_chky );
               if ( pContainer ) {
					pContainer->Add(pNewObj);
			   }
			   else {
				   MapChunk(abs_chkx,abs_chky)->Add(pNewObj);
			   }
			}
			break;

		case is_hatchable:
			{
				ASSERT( entlen == 12 );
				ASSERT( pContainer == NULL );
				switch (item.shapeId.type) {
				case 275: // Egg?
					{
						CEgg* pEgg = CEgg::CreateInstance( &item, abs_chkx, abs_chky );
						MapChunk(abs_chkx,abs_chky)->Add(pEgg);
					}
					break;
				case 305: // Black Gate (162,162)
					{
						ASSERT(!ShapeTfaInfo(item.shapeId.type).is_animated);
                        CBlackGate* pGate = new CBlackGate( &item, abs_chkx, abs_chky );
                        MapChunk(abs_chkx,abs_chky)->Add(pGate);
					}
					break;
				case 776: // red moongate 
				case 777: // blue moongate
					{ // Moongate
						ASSERT(ShapeTfaInfo(item.shapeId.type).is_animated);
                        CMoongate* pGate = new CMoongate( &item, abs_chkx, abs_chky );
                        MapChunk(abs_chkx,abs_chky)->Add(pGate);
					}
					break;
				case 200: // Trap
					{
						CTrap* pTrap = new CTrap( &item, abs_chkx, abs_chky );
						MapChunk(abs_chkx,abs_chky)->Add(pTrap);
					}
					break;
				default:
					{
						TRACE( "0C: chunk (%d,%d), shape %d, frame %d\n",
							abs_chkx, abs_chky,	item.shapeId.type, item.shapeId.frame );
						ASSERT(FALSE);
					}
					break;
				}
			}
			break;
		
		case is_barge:
			{
				ASSERT( entlen == 12 );
				ASSERT( pContainer == NULL );
				ASSERT( item.shapeId.type == 961 );
				// Barge?
				CBarge* pBarge = new CBarge( &item, abs_chkx, abs_chky );
				MapChunk(abs_chkx,abs_chky)->Add(pBarge);
			}
			break;
		
		case is_virtue_stone:
			{
				ASSERT( entlen == 12 );
				ASSERT( pContainer == NULL );
				ASSERT( item.shapeId.type == 330 );
				// Virtue stone?
				CVirtueStone* pStone = new CVirtueStone( &item, abs_chkx, abs_chky );
				MapChunk(abs_chkx,abs_chky)->Add(pStone);
			}
			break;

		case is_container:
			{
				ASSERT( entlen == 12 );
				CContainerComponent* pNewObj = new CContainerComponent( &item, abs_chkx, abs_chky );
				//if ( !ShapeInfo()->tfas[item.shapeId.type].is_animated )
				//{
				//		TRACE( "IREG animated!!! shape id %d, %d\n", item.shapeId.type, item.shapeId.frame );
				//}
				if ( pContainer ) {
					pContainer->Add(pNewObj);
				}
				else {
					MapChunk(abs_chkx,abs_chky)->Add(pNewObj);
				}
				if ( item.container.type > 0 ) // (0000 if empty)
				{
					int  n = 0;
					int ret = GetIregChunkObjects( is, !pContainer ? -1 : abs_chkx - 1, item.extended.type, pNewObj, n );
					nItemCount += n;
					ASSERT(ret==1);
				}
			}
			break;

		default:
			{
				ASSERT(entlen==6);
				CMapComponent* pNewObj = NULL;

#pragma message( "@@@ SFX not yet implemented!!!" )

				if ( ShapeTfaInfo(item.shapeId.type).is_animated ) {
					CAnimatedIregComponent* p = new CAnimatedIregComponent( &item, abs_chkx, abs_chky );
					pNewObj = p;
				}
				else {
					CIregComponent* p = new CIregComponent( &item, abs_chkx, abs_chky );
					pNewObj = p;
				}

				switch (ShapeClass(item.shapeId) ) {
				case has_quantity:
					pNewObj->Quantity() = item.standard.quantity;
					break;
				case has_quality:
				case has_quality_flags:
					pNewObj->Quality() = item.standard.quality;
					break;
				}

				if ( pContainer ) {
					pContainer->Add(pNewObj);
				}
				else {
					MapChunk(abs_chkx,abs_chky)->Add(pNewObj);
				}
			}
			break;
		}
	}

#if 0
// debug purpose
	CIregComponent* pIreg = new CIregComponent( &item, abs_chkx, abs_chky );
	ASSERT( pContainer == NULL );
	MapChunk(abs_chkx,abs_chky)->Add(pIreg);
	TRACE( "0C: chunk (%d,%d), shape %d, frame %d\n",
		abs_chkx, abs_chky,
		item.shapeId.type, item.shapeId.frame );
#endif

	return -1;
}

void CWorldMap::Paint( ImageBuffer* pib, int nMapOX, int nMapOY, RECT* prcClip )
{
	// (nMapOX, nMapOY) is placed at (prcClip->left, prcClip->top)
	int w = prcClip->right - prcClip->left;
	int h = prcClip->bottom - prcClip->top;

	m_rcViewArea.left   = nMapOX;
	m_rcViewArea.top    = nMapOY;
	m_rcViewArea.right  = nMapOX + w;
	m_rcViewArea.bottom = nMapOY + h;

	ReadAreaMap( nMapOX, nMapOY, w, h );

	int nAlignedOriginX = nMapOX - (nMapOX % c_chunksize);
	int nAlignedOriginY = nMapOY - (nMapOY % c_chunksize);

	int nStartChunkX = nAlignedOriginX / c_chunksize;
	int nStartChunkY = nAlignedOriginY / c_chunksize;

	int nChunksW = ((nMapOX - nAlignedOriginX) + (prcClip->right- prcClip->left) + (c_chunksize-1)) / c_chunksize;
	int nChunksH = ((nMapOY - nAlignedOriginY) + (prcClip->bottom- prcClip->top) + (c_chunksize-1)) / c_chunksize;

	int nEndChunkX = (nStartChunkX + (nChunksW + 1) + 1) % c_num_chunks; // wrap?
	int nEndChunkY = (nStartChunkY + (nChunksH + 1) + 1) % c_num_chunks;
    
	NextRenderSequence();

	// Paint all the flat scenery.
	for ( int chky = nStartChunkY, offy = prcClip->top + (nAlignedOriginY-nMapOY);
		chky != nEndChunkY;
		chky = INCR_CHUNK(chky), offy += c_chunksize )
	{
		for ( int chkx = nStartChunkX, offx = prcClip->left + (nAlignedOriginX-nMapOX);
			chkx != nEndChunkX;
			chkx = INCR_CHUNK(chkx), offx += c_chunksize )
		{
			MapChunk(chkx,chky)->PaintBase( offx, offy, pib, prcClip );
		}
	}

	// Now the flat RLE terrain.
	for ( int chky = nStartChunkY, offy = prcClip->top + (nAlignedOriginY-nMapOY);
		chky != nEndChunkY;
		chky = INCR_CHUNK(chky), offy += c_chunksize )
	{
		for ( int chkx = nStartChunkX, offx = prcClip->left + (nAlignedOriginX-nMapOX);
			chkx != nEndChunkX;
			chkx = INCR_CHUNK(chkx), offx += c_chunksize )
		{
			MapChunk(chkx,chky)->PaintTerrain( offx, offy, pib, prcClip );
		}
	}

	// Draw the chunks' objects diagonally NE.

	// part 1
	int tmp_stop_y = DECR_CHUNK(nStartChunkY);
	for ( int chky = nStartChunkY, offy = prcClip->top + (nAlignedOriginY-nMapOY);
		chky != nEndChunkY;
		chky = INCR_CHUNK(chky), offy += c_chunksize )
	{
		for ( int chkx = nStartChunkX, dy = chky, offx = prcClip->left + (nAlignedOriginX-nMapOX), y0 = offy;
			chkx != nEndChunkX && dy != tmp_stop_y;
			chkx = INCR_CHUNK(chkx), dy = DECR_CHUNK(dy), offx += c_chunksize, y0 -= c_chunksize )
		{
			MapChunk(chkx,dy)->PaintComponents( offx, y0, pib, prcClip );
		}
	}

	// part 2
	int bottom_y = prcClip->top + (nAlignedOriginY-nMapOY) + c_chunksize * (nChunksH+1);

	for ( int chkx = INCR_CHUNK(nStartChunkX), offx = prcClip->left + (nAlignedOriginX-nMapOX) + c_chunksize;
		chkx != nEndChunkX;
		chkx = INCR_CHUNK(chkx), offx += c_chunksize )
	{
		for ( int dx = chkx, dy = DECR_CHUNK(nEndChunkY), x0 = offx, y0 = bottom_y;
            dx != nEndChunkX && dy != tmp_stop_y;
			dx = INCR_CHUNK(dx), dy = DECR_CHUNK(dy), x0 += c_chunksize, y0 -= c_chunksize )
		{
			MapChunk(dx,dy)->PaintComponents( x0, y0, pib, prcClip );
		}
	}
}

CMapChunk* CWorldMap::MapChunk( int abs_chkx, int abs_chky )
{
	CMapChunk** p = &WorldMap().m_pChunks[abs_chky][abs_chkx];

	if ( *p == NULL ) {
		*p = new CMapChunk( abs_chkx, abs_chky, BaseMap(abs_chkx,abs_chky) );
	}
	return *p;
}

CMapChunk* CWorldMap::MapChunkUnSafe( int abs_chkx, int abs_chky )
{
	return WorldMap().m_pChunks[abs_chky][abs_chkx];
}

CMapComponent* CWorldMap::FindObject( int worldX, int worldY ) const
{
    int cnt = 0;
	int start = 0;
	int not_above = g_nSkipLift;

	PMapCompVector found;
	
	// See what was clicked on.
	for ( int lift = start; lift <= not_above; lift++ )
	{
		cnt += FindObjects(lift, worldX, worldY, found);
	}

	if (!cnt)
		return NULL; // Nothing found.
	
	// Find 'best' one.
	CMapComponent* target = *found.begin();
	PMapCompVItr it;
    
	for ( it = found.begin() + 1; it != found.end(); ++it ) {
		if ( target->Compare(*it) < 0 )
		{
			target = *it;
		}
	};

	return target;
}

int CWorldMap::FindObjects( int lift, int worldX, int worldY, vector<CMapComponent*>& list ) const
{
	// Figure chunk #'s.
	int start_cx = ( (worldX/c_tilesize) / c_tiles_per_chunk ) % c_num_chunks;
	int start_cy = ( (worldY/c_tilesize) / c_tiles_per_chunk ) % c_num_chunks;

	int cnt = 0; // Count # found.
	
	// Check 1 chunk down & right too.
	for (int ycnt = 0; ycnt < 2; ycnt++)
	{
		int cy = (start_cy + ycnt)%c_num_chunks;
		int offy = worldY - cy * c_chunksize;
		for (int xcnt = 0; xcnt < 2; xcnt++)
		{
			int cx = (start_cx + xcnt)%c_num_chunks;
			int offx = worldX - cx * c_chunksize;
            
			cnt += m_pChunks[cy][cx]->FindObjects( lift, offx, offy, list );
		}
	}
	return (cnt);
}

CPlayerCharacter* CWorldMap::FindCharacter( const char* pszName ) const
{
	for ( int i = 0; i < 256; i++ ) {
		if ( 0 == strcmp( m_pCharacters[i]->Name(), pszName ) )
			return m_pCharacters[i];
	}
	return NULL;
}

CMapComponent* CWorldMap::GetBlockingComponent( int nAbsTileX, int nAbsTileY, int nLift )
{
    CMapChunk* pChunk = MapChunk( nAbsTileX/c_tiles_per_chunk, nAbsTileY/c_tiles_per_chunk );
	return pChunk->GetBlockingComponent( nAbsTileX%c_tiles_per_chunk, nAbsTileY%c_tiles_per_chunk, nLift );
}

int CWorldMap::IsBlocking( int nAbsTileX, int nAbsTileY, int nLift, int nNumXTiles, int nNumYTiles, int nHeight )
{
	// return:
	//  1: blocked
	//  0: not blocked
	// -1: not ready for test

#pragma message( "@@@need to implement to decide how many chunks should be checked" )

	int nXChunkBeg = nAbsTileX / c_tiles_per_chunk;
	int nYChunkBeg = nAbsTileY / c_tiles_per_chunk;
	int nXChunkEnd = (nAbsTileX+nNumXTiles+c_tiles_per_chunk-1) / c_tiles_per_chunk;
	int nYChunkEnd = (nAbsTileY+nNumYTiles+c_tiles_per_chunk-1) / c_tiles_per_chunk;

	// add one more chunk, in case some other objects in the right, below and right_below chunks
	// extend to this chunk.
	nXChunkEnd = (nXChunkEnd+1) % c_num_chunks; // wrapping?
	nYChunkEnd = (nYChunkEnd+1) % c_num_chunks;

	for ( int cy = nYChunkBeg; cy != nYChunkEnd; cy = INCR_CHUNK(cy) ) {
		for ( int cx = nXChunkBeg; cx != nXChunkEnd; cx = INCR_CHUNK(cx) ) {
			CMapChunk* pChunk = MapChunkUnSafe( cx, cy );
			if ( pChunk == NULL )
				return -1;

			if ( pChunk->IsBlocking( nAbsTileX, nAbsTileY, nLift, nNumXTiles, nNumYTiles, nHeight ) )
				return 1;

		}
	}
	return 0;
}

void CWorldMap::UpdateNpcSchedule(int nHour3)
{
	// just update the schedule of the npc, do't care whether in party or not
	for ( int i = 1; i < 256; i++ ) {
		const SCHEDULE* pSchedule = m_ScheduleFile.GetSchedule(i,nHour3);
		if ( pSchedule ) {
			// the npc has a new schedule
			m_pCharacters[i]->UpdateSchedule( *pSchedule );
		}
	}
}





