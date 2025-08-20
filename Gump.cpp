#include "StdAfx.h"
#include "Gump.h"
#include "WorldMap.h"

map<int,int>    CGump::sm_Shape2Gump;
map<string,int> CGump::sm_GumpResourceIDs;

void CGump::Init()
{
	if ( sm_Shape2Gump.size() > 0 )
		return;
	sm_GumpResourceIDs["gumps/box"]				= 0;
	sm_GumpResourceIDs["gumps/crate"]			= 1;
	sm_GumpResourceIDs["gumps/check"]			= 2;
	sm_GumpResourceIDs["gumps/fileio"]			= 3;
	sm_GumpResourceIDs["gumps/fntext"]			= 4;
	sm_GumpResourceIDs["gumps/loadbtn"]			= 5;
	sm_GumpResourceIDs["gumps/savebtn"]			= 6;
	sm_GumpResourceIDs["gumps/halo"]			= 7;
	sm_GumpResourceIDs["gumps/barrel"]			= 8;
	sm_GumpResourceIDs["gumps/bag"]				= 9;
	sm_GumpResourceIDs["gumps/backpack"]		= 10;
	sm_GumpResourceIDs["gumps/basket"]			= 11;
	sm_GumpResourceIDs["gumps/combatmode"]		= 12;
	sm_GumpResourceIDs["gumps/slider"]			= 14;
	sm_GumpResourceIDs["gumps/slider_diamond"]	= 15;
	sm_GumpResourceIDs["gumps/slider_right"]	= 16;
	sm_GumpResourceIDs["gumps/slider_left"]		= 17;
	sm_GumpResourceIDs["gumps/chest"]			= 22;
	sm_GumpResourceIDs["gumps/disk"]			= 24;
	sm_GumpResourceIDs["gumps/heart"]			= 25;
	sm_GumpResourceIDs["gumps/shipshold"]		= 26;
	sm_GumpResourceIDs["gumps/drawer"]			= 27;
	sm_GumpResourceIDs["gumps/statatts"]		= 28;
	sm_GumpResourceIDs["gumps/musicbtn"]		= 29;
	sm_GumpResourceIDs["gumps/speechbtn"]		= 30;
	sm_GumpResourceIDs["gumps/soundbtn"]		= 31;
	sm_GumpResourceIDs["gumps/book"]			= 32;
	sm_GumpResourceIDs["gumps/spellbook"]		= 43;
	sm_GumpResourceIDs["gumps/combat"]			= 46;
	sm_GumpResourceIDs["gumps/statsdisplay"]	= 47;
	sm_GumpResourceIDs["gumps/woodsign"]		= 49;
	sm_GumpResourceIDs["gumps/tombstone"]		= 50;
	sm_GumpResourceIDs["gumps/goldsign"]		= 51;
	sm_GumpResourceIDs["gumps/body"]			= 53;
	sm_GumpResourceIDs["gumps/scroll"]			= 55;
	sm_GumpResourceIDs["gumps/quitbtn"]			= 56;
	sm_GumpResourceIDs["gumps/yesnobox"]		= 69;
	sm_GumpResourceIDs["gumps/yesbtn"]			= 70;
	sm_GumpResourceIDs["gumps/nobtn"]			= 71;

	sm_Shape2Gump[406]	= 27;	// Nightstand.
	sm_Shape2Gump[283]	= 27;	// Desk.
	sm_Shape2Gump[407]	= 27;	// Desk.
	sm_Shape2Gump[416]	= 27;	// gumps/drawer
	sm_Shape2Gump[679]	= 27;	// gumps/drawer

	sm_Shape2Gump[798]	= 0;	// Sealed box
	sm_Shape2Gump[799]	= 0;	// Unsealed box
	sm_Shape2Gump[522]	= 22;	// gumps/locked chest
	sm_Shape2Gump[800]	= 22;	// gumps/chest
	sm_Shape2Gump[801]	= 10;	// gumps/backpack
	sm_Shape2Gump[802]	= 9;	// gumps/bag
	sm_Shape2Gump[803]	= 11;	// gumps/basket
	sm_Shape2Gump[804]	= 1;	// gumps/crate
	sm_Shape2Gump[819]	= 8;	// gumps/barrel

	sm_Shape2Gump[379]	= 49;	// gumps/woodsign
	sm_Shape2Gump[820]	= 51;	// gumps/goldsign
}

CGump::CGump()
{
	Init();
}

CGump::CGump( SHAPEID sid ) : m_ShapeID(sid)
{
}

CGump::CGump( int shapeType, int shapeFrame )
{
	m_ShapeID.type = shapeType;
	m_ShapeID.frame = shapeFrame;
}

CGump::~CGump(void)
{
}

//
// class CSignGump
//
CSignGump::CSignGump( int nShapeType )
{
	m_ShapeID.type  = nShapeType;//sm_Shape2Gump[nShapeType];
	m_ShapeID.frame = 0;
}

void CSignGump::AddText( const char* text )
{
	m_Texts.push_back(text);
}

void CSignGump::Paint( ImageBuffer* pib, const RECT* prcClip )
{
	const CShapeFrame& ShapeFrame = GumpsVga().ShapeFrame( m_ShapeID.type, m_ShapeID.frame );
	m_nX = ((prcClip->left + prcClip->right) - ShapeFrame.Width()) / 2;
	m_nY = ((prcClip->top + prcClip->bottom) - ShapeFrame.Height()) / 2;
	GumpsVga().Draw( m_ShapeID.type, m_ShapeID.frame, m_nX, m_nY, pib, prcClip );

	int nLines = (int)m_Texts.size();
	int height = Font(0).Height();

	int hspace = ( ShapeFrame.Height() - nLines * height ) / ( nLines + 1 );

	int y = m_nY + height;
	for ( int l = 0; l < nLines; l++ ) {
		y += hspace;
		int width = Font(0).GetTextExtent( m_Texts[l].c_str(), (int)m_Texts[l].size() );
		int x = m_nX + (ShapeFrame.Width()-width)/2;
		Font(0).Paint( pib, prcClip, x, y, m_Texts[l].c_str(), (int)m_Texts[l].size() );
		y += height;
	}
}

//
// class CContainerGump
//
CContainerGump::CContainerGump( int nShapeType )
{
	m_ShapeID.type = sm_Shape2Gump[nShapeType];
	m_ShapeID.frame = 0;
}

void CContainerGump::Paint( ImageBuffer* pib, const RECT* prcClip )
{
	const CShapeFrame& ShapeFrame = GumpsVga().ShapeFrame( m_ShapeID.type, m_ShapeID.frame );
	m_nX = ((prcClip->left + prcClip->right) - ShapeFrame.Width()) / 2;
	m_nY = ((prcClip->top + prcClip->bottom) - ShapeFrame.Height()) / 2;
	GumpsVga().Draw( m_ShapeID.type, m_ShapeID.frame, m_nX, m_nY, pib, prcClip );
}