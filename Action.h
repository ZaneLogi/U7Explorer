#pragma once

#include "structs.h"
#include "StlAStar.h"
class CPathSearchNode;
class CPlayerCharacter;
struct TILE3D;

class CAction
{
public:
	CAction(void);
	virtual ~CAction(void);

	virtual int HandleEvent( CPlayerCharacter& chr ) = 0;
};

class CNullAction : public CAction
{
public:
	CNullAction();
	~CNullAction();
	virtual int HandleEvent( CPlayerCharacter& chr );
};

class CPathWalkingAction : public CAction
{
	AStarSearch<CPathSearchNode>	m_PathFinder;
	CPathSearchNode*				m_pCurNode;
public:
	CPathWalkingAction( CPlayerCharacter& chr, const TILE3D& from, const TILE3D& to );
	~CPathWalkingAction();
	virtual int HandleEvent( CPlayerCharacter& chr );
};
