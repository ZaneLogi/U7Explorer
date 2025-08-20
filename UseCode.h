#pragma once

#include "MapComponent.h"
#include "UsecodeValue.h"

class CUsecodeFunction;

#define SET_INTRINSIC(id,name) m_IntrinsicFuncPtr[id] = &CUsecode::Intrinsic##name
#define DECL_INTRINSIC(name) CUsecodeValue* Intrinsic##name( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
#define IMPL_INTRINSIC(name) CUsecodeValue* CUsecode::Intrinsic##name( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )

#define USECODE_ERR         -1
#define USECODE_DONE         0
#define USECODE_USER_INPUT   1

class CConversation;

class CUsecode
{
private:
	BYTE m_abyFlags[1024];

	PBYTE m_pFileSource;
	DWORD m_dwFileSize;

	map<int,CUsecodeFunction> m_Functions;

    typedef CUsecodeValue* (CUsecode::*pfnIntrinsic)( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv );
	pfnIntrinsic m_IntrinsicFuncPtr[256];

	DECL_INTRINSIC(Unknown);

	DECL_INTRINSIC(GetRandomNumber ); // 0x00
	DECL_INTRINSIC(ShowNpcFace     ); // 0x03
	DECL_INTRINSIC(RemoveNpcFace   ); // 0x04
	DECL_INTRINSIC(AddAnswer       ); // 0x05
	DECL_INTRINSIC(RemoveAnswer    ); // 0x06
	DECL_INTRINSIC(PushAnswer      ); // 0x07
	DECL_INTRINSIC(PopAnswer       ); // 0x08
	DECL_INTRINSIC(ClearAnswer     ); // 0x09
	DECL_INTRINSIC(SelectFromMenu  ); // 0x0A
	DECL_INTRINSIC(SelectFromMenu2 ); // 0x0B
    DECL_INTRINSIC(SetItemShape    ); // 0x0D
	DECL_INTRINSIC(GetItemShape    ); // 0x11
	DECL_INTRINSIC(GetItemFrame    ); // 0x12
	DECL_INTRINSIC(SetItemFrame    ); // 0x13
	DECL_INTRINSIC(GetItemQuality  ); // 0x14
	DECL_INTRINSIC(SetItemQuality  ); // 0x15
	DECL_INTRINSIC(GetItemQuantity ); // 0x16
	DECL_INTRINSIC(SetItemQuantity ); // 0x17
	DECL_INTRINSIC(GetObjPos       ); // 0x18
	DECL_INTRINSIC(GetNpcRef       ); // 0x1B
	DECL_INTRINSIC(AddToParty      ); // 0x1E
	DECL_INTRINSIC(RemoveFromParty ); // 0x1F
	DECL_INTRINSIC(GetAvatarRef    ); // 0x22
	DECL_INTRINSIC(GetPartyList    ); // 0x23 & 0x8D
	DECL_INTRINSIC(IsNpcNearby     ); // 0x2F
	DECL_INTRINSIC(GetNpcName      ); // 0x27
	DECL_INTRINSIC(DisplayRunes    ); // 0x32
	DECL_INTRINSIC(GameHour        ); // 0x38
	DECL_INTRINSIC(GameMinute      ); // 0x39
	DECL_INTRINSIC(PartOfDay       ); // 0x3B
	DECL_INTRINSIC(ItemSay         ); // 0x40 & 0x7F
	DECL_INTRINSIC(GetLift         ); // 0x42
	DECL_INTRINSIC(SetLift         ); // 0x43
	DECL_INTRINSIC(IsAvatarFemale  ); // 0x5A
	DECL_INTRINSIC(IsAvatarInside  ); // 0x62
	DECL_INTRINSIC(InGumpMode      ); // 0x81
	DECL_INTRINSIC(PlaySoundEffect2); // 0x86
	DECL_INTRINSIC(GetItemFlag     ); // 0x88
	DECL_INTRINSIC(SetItemFlag     ); // 0x89
	DECL_INTRINSIC(ClearItemFlag   ); // 0x8A

	CUsecodeValue* CallIntrinsicFunction( int nEvent, int nId, UsecodeStack& stack, CConversation& conv );

	CUsecodeValue* CallFunction( UsecodeStack& stack, CConversation& conv );

public:
	CUsecode(void);
	~CUsecode(void);

	BYTE& Flag(int index)             { return m_abyFlags[index]; }
	const BYTE& Flag(int index) const { return m_abyFlags[index]; }

	bool Load();

	int Execute( int nFuncID, int nEvent, CMapComponent* pCaller );
	int ContinueConversation( CConversation* pConv );
};

class CUsecodeFunction
{
	friend class CUsecode;

	WORD	m_nID; // The function #.  (Appears to be the game item # the function gets called for.)
	WORD	m_nSourceSize;
	PBYTE	m_pSource;

    PBYTE	m_pSourceEnd;
    WORD	m_nDataLen;
    PBYTE	m_pDataSeg;
    WORD	m_nNumArgs;
	WORD	m_nNumVars;
    WORD	m_nNumExterns;
    PBYTE	m_pExterns;
    PBYTE	m_pCodeSeg;

	WORD	m_nNumLocals;
	WORD	m_nCodeLen;

public:
	CUsecodeFunction();
	~CUsecodeFunction();

	bool Read(WORD id,PBYTE pSource);

	WORD  ID() const       { return m_nID; }
	WORD  Size() const     { return m_nSourceSize; }
	PBYTE Source() const   { return m_pSource; }

	PBYTE DataSeg() const  { return m_pDataSeg; }
	PBYTE CodeSeg() const  { return m_pCodeSeg; }

	WORD  DataSize() const { return m_nDataLen; }
	WORD  CodeSize() const { return m_nCodeLen; }

	WORD  ExternFuncID( int index )
	{
		ASSERT( index < m_nNumExterns );
        return *(((WORD*)m_pExterns) + index);
	}

	void Parse();
};

class CConversation
{
	enum {
		AVATAR_FACE_POSX = 98, AVATAR_FACE_POSY = 121,
		AVATAR_TEXT_POSX = 99, AVATAR_TEXT_POSY = 76,
		FACE_POSX1 = 52, FACE_POSY1 = 52,
		FACE_POSX2 = 52, FACE_POSY2 = 186,
		TEXT_POSX1 = 56, TEXT_POSY1 = 10,
		TEXT_POSX2 = 56, TEXT_POSY2 = 144,
		TEXT_VERT = 13, MAX_TEXTS = 4,
	};

	bool					m_bFaceSlots[2];
	SHAPEID					m_sidFaces[2];
	vector<RECT>			m_rcChoices;
	bool					m_bShowAnswers;

	string					m_strText;
	string					m_strText2;
	vector<string>			m_AnswerChoices;
	stack<vector<string> >	m_AnswerChoicesStack;
    string					m_strUserChoice;

	vector<string>			m_strDisplayTexts;
	vector<string>			m_strDisplayTexts2;

	bool UpdateDisplayTexts( string& text, vector<string>& display );

public:
	UsecodeStack			m_Stack;

	CConversation();
	~CConversation();

	void ShowNpcFace( int type, int frame );
	void RemoveNpcFace( int type );

	void AddAnswers( CUsecodeValue* pValue );
	void RemoveAnswer( const string& ans );

	void PushAnswers();
	void PopAnswers();

	void ClearAnswers();

	void AppendMessage( const char* msg );
	const char* ShowMessage() const { return m_strText.c_str();}

	bool NeedUserChoice();
	const char* HasChoice() const;

	void Paint( ImageBuffer* pib, const RECT* prcClip, int left, int top ) const;

	bool UpdateDisplayTexts();
	void Continue( int x, int y ); // respone to the mouse clicks
};
