#pragma once

#include "structs.h"
#include "ShapeFile.h"

class CGump
{
public:
	static map<int,int> sm_Shape2Gump;
	static map<string,int> sm_GumpResourceIDs;

private:
	void Init();

protected:
	SHAPEID	m_ShapeID;
	int m_nX;
	int m_nY;

public:
	CGump();
	CGump( SHAPEID sid );
	CGump( int shapeType, int shapeFrame = 0 );
	virtual ~CGump(void);

	virtual void Paint( ImageBuffer* pib, const RECT* prcClip ) = 0;
};

class CSignGump : public CGump
{
	vector<string> m_Texts;
public:
	CSignGump( int nShapeType );
	void AddText( const char* text );

	virtual void Paint( ImageBuffer* pib, const RECT* prcClip );
};

class CContainerGump : public CGump
{
public:
	CContainerGump( int nShapeType );

	virtual void Paint( ImageBuffer* pib, const RECT* prcClip );
};

