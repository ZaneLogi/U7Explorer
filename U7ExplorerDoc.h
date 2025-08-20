// U7ExplorerDoc.h : interface of the CU7ExplorerDoc class
//


#pragma once

#include "structs.h"
#include "TimeSensitive.h"
#include "WorldMap.h"

class CU7ExplorerDoc : public CDocument
{
protected: // create from serialization only
	CU7ExplorerDoc();
	DECLARE_DYNCREATE(CU7ExplorerDoc)

// Attributes
public:
	vector<PAL>			m_Pals;

// Operations
public:
	bool LoadPalette();
	bool LoadXformTbl();

	BOOL Tick();

// Overrides
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);

// Implementation
public:
	virtual ~CU7ExplorerDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
public:
	virtual void DeleteContents();
	virtual void OnCloseDocument();
};


