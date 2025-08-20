#include "StdAfx.h"
#include "Action.h"
#include "Character.h"
#include "WorldMap.h"

//
// class CAction
//
CAction::CAction(void)
{
}

CAction::~CAction(void)
{
}

//
// class CNullAction
//
CNullAction::CNullAction()
{
}

CNullAction::~CNullAction()
{
}

int CNullAction::HandleEvent( CPlayerCharacter& chr )
{
	int ViewAreaCenterX = (ViewArea().right+ViewArea().left)/2;
	int ViewAreaCenterY = (ViewArea().bottom+ViewArea().top)/2;
    RECT rc;
	chr.GetWorldArea(rc);
	int nCenterX = (rc.right+rc.left)/2;
	int nCenterY = (rc.bottom+rc.top)/2;

	// if we are in the area
	if ( abs(ViewAreaCenterX-nCenterX) < c_superchunksize
		&& abs(ViewAreaCenterY-nCenterY) < c_superchunksize )
	{
		int n = rand() % 10;
		if ( n == 0 ) {
			chr.StopFrame();
			return 2000;
		}
		else if ( n == 1 ) {
			chr.SetDirection( (DirectionType)(rand() % 8) );
			return 500;
		}
		else {
			chr.NextFrame();
			return 250; // delay 250 ms
		}
	}
	else
	{
		return 0;
	}
}

//
// class CPathWalkingAction
//
class CPathSearchNode : public TILE3D
{
public:
	static float sm_fltMaxCost;

	float m_fltCost;

	CPathSearchNode( int x=0, int y=0, int z=0, int cx=0, int cy=0, int cz=0 ) : TILE3D(x,y,z,cx,cy,cz), m_fltCost(0) {}
	CPathSearchNode( const TILECOORD& coord, const TILESIZE& size ) : TILE3D(coord,size), m_fltCost(0) {}
	CPathSearchNode( const TILE3D& t ) : TILE3D(t), m_fltCost(0) {}

	float GoalDistanceEstimate( CPathSearchNode &nodeGoal )
	{
		int dx = nodeGoal.x - x;
        if ( dx < -c_num_tiles/2 ) // Wrap around the world.
			dx += c_num_tiles;
		else if (dx < 0)
			dx = -dx;

		int dy = nodeGoal.y - y;
		if ( dy < -c_num_tiles/2 )
			dy += c_num_tiles;
		else if (dy < 0)
			dy = -dy;

		int larger, smaller; // Start with larger.
		if (dy <= dx) {
			larger = dx;
			smaller = dy;
		}
		else {
			larger = dy;
			smaller = dx;
		}
		return (float)(2*larger + smaller); // Straight = 2, diag = 3.
	}

	bool IsGoal( CPathSearchNode& nodeGoal )
	{
		return ( nodeGoal.x == x && nodeGoal.y == y );
	}

	bool GetSuccessors( AStarSearch<CPathSearchNode>* astarsearch, CPathSearchNode* parent_node )
	{
		int parent_x = -1;
		int parent_y = -1;
		
		if( parent_node ) {
			parent_x = parent_node->x;
			parent_y = parent_node->y;
		}

		CPathSearchNode NewNode(*this);
		int nNewX, nNewY;

		// we don't want the positions of successors are same as the one of the parent.
		// m_fltCost + 2 or +3: +2 means straight, +3 means diagonal.
		// 8 directions
		int offsets[8][3] = { // offx, offy, cost
			{ 0, -1, 2 }, {  1, -1, 3 }, {  1, 0, 2 }, {  1,  1, 3 },   // N, NE, E, SE
			{ 0,  1, 2 }, { -1,  1, 3 }, { -1, 0, 2 }, { -1, -1, 3 }    // S, SW, W, NW
		};
		for ( int dir = 0; dir < 8; dir ++ ) {
			nNewX = OFFSET_TILE(x,offsets[dir][0]);
			nNewY = OFFSET_TILE(y,offsets[dir][1]);

			if ( !(parent_x==nNewX && parent_y==nNewY)
				&& m_fltCost + offsets[dir][2] < sm_fltMaxCost
				&& 0 == WorldMap().IsBlocking( nNewX, nNewY, NewNode.z, NewNode.cx, NewNode.cy, NewNode.cz ) )
			{
				NewNode.x = nNewX;
				NewNode.y = nNewY;
				astarsearch->AddSuccessor( NewNode );
			}
		}
		return true;
	}

	float GetCost( CPathSearchNode& successor )
	{
		return GoalDistanceEstimate(successor);
	}

	bool IsSameState( CPathSearchNode& rhs )
	{
		return ( rhs.x == x && rhs.y == y );
	}
};

float CPathSearchNode::sm_fltMaxCost = 0;

CPathWalkingAction::CPathWalkingAction( CPlayerCharacter& chr, const TILE3D& from, const TILE3D& to )
{
	CPathSearchNode nodeStart(from);
	CPathSearchNode nodeEnd(to);

	float cost1 = nodeStart.GoalDistanceEstimate(nodeEnd) * 3;
	float cost2 = ((ViewArea().right-ViewArea().left)/c_tilesize) * 2.0f * 3.0f;
	CPathSearchNode::sm_fltMaxCost = max( cost1, cost2 );

	m_PathFinder.SetStartAndGoalStates( nodeStart, nodeEnd );

	unsigned int SearchState;
	do
	{
		SearchState = m_PathFinder.SearchStep();
	} while( SearchState == AStarSearch<CPathSearchNode>::SEARCH_STATE_SEARCHING );

	m_pCurNode = m_PathFinder.GetSolutionStart();
}

CPathWalkingAction::~CPathWalkingAction()
{
}

int CPathWalkingAction::HandleEvent( CPlayerCharacter& chr )
{
    unsigned SearchState = m_PathFinder.GetState();

	if( SearchState == AStarSearch<CPathSearchNode>::SEARCH_STATE_SUCCEEDED )
	{
		if ( m_pCurNode )
		{
			// the anchor is at the right-bottom corner
			int nNewX = m_pCurNode->x + m_pCurNode->cx - 1;
			int nNewY = m_pCurNode->y + m_pCurNode->cy - 1;

			int dx = nNewX - chr.AbsXTile();
			int dy = nNewY - chr.AbsYTile();
			if ( dy == 0 )
				chr.SetDirection( dx >= 0 ? DT_EAST : DT_WEST );
			else if ( dx == 0 )
				chr.SetDirection( dy >= 0 ? DT_SOUTH : DT_NORTH );
			else {
                if ( dy < 0 ) {
					chr.SetDirection( dx < 0 ? DT_NORTHWEST : DT_NORTHEAST );
				}
				else {
					chr.SetDirection( dx < 0 ? DT_SOUTHWEST : DT_SOUTHEAST );
				}
			}

			// using the right-bottom corner to be the placement
			chr.MoveTo( nNewX, nNewY, m_pCurNode->z );
			m_pCurNode = m_PathFinder.GetSolutionNext();
			chr.NextFrame();
			return 250;
		}
	}

	// Once you're done with the solution you can free the nodes up
	m_PathFinder.FreeSolutionNodes();
	return 0;
}


