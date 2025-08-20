#include "StdAfx.h"
#include "Usecode.h"
#include "WorldMap.h"
#include "WorldView.h"

#define DUMPMSG 0
#if DUMPMSG
   #define DbgPrint TRACE
#else
   #define DbgPrint __noop
#endif

#define IMPLEMENT_ALLOCATOR(name) \
list<##name > CUsecodeValueAllocator<##name>::sm_Instances; \
list<##name*> CUsecodeValueAllocator<##name>::sm_FreeInstances;

IMPLEMENT_ALLOCATOR(CUsecodeInteger)
IMPLEMENT_ALLOCATOR(CUsecodeString)
IMPLEMENT_ALLOCATOR(CUsecodePointer)
IMPLEMENT_ALLOCATOR(CUsecodeArray)

//
// class CUseCode
//
CUsecode::CUsecode(void)
{
	m_pFileSource = NULL;
	m_dwFileSize = 0;

	for ( int i = 0; i < sizeof(m_IntrinsicFuncPtr)/sizeof(m_IntrinsicFuncPtr[0]); i++ ) {
		m_IntrinsicFuncPtr[i] = &CUsecode::IntrinsicUnknown;
	}

	SET_INTRINSIC( 0x00, GetRandomNumber );
	SET_INTRINSIC( 0x03, ShowNpcFace     );
	SET_INTRINSIC( 0x04, RemoveNpcFace   );
	SET_INTRINSIC( 0x05, AddAnswer       );
	SET_INTRINSIC( 0x06, RemoveAnswer    );
	SET_INTRINSIC( 0x07, PushAnswer      );
	SET_INTRINSIC( 0x08, PopAnswer       );
	SET_INTRINSIC( 0x09, ClearAnswer     );
	SET_INTRINSIC( 0x0A, SelectFromMenu  );
	SET_INTRINSIC( 0x0B, SelectFromMenu2 );
	SET_INTRINSIC( 0x11, GetItemShape    );
	SET_INTRINSIC( 0x12, GetItemFrame    );
	SET_INTRINSIC( 0x13, SetItemFrame    );
	SET_INTRINSIC( 0x14, GetItemQuality  );
	SET_INTRINSIC( 0x15, SetItemQuality  );
	SET_INTRINSIC( 0x16, GetItemQuantity );
	SET_INTRINSIC( 0x17, SetItemQuantity );
	SET_INTRINSIC( 0x18, GetObjPos       );
	SET_INTRINSIC( 0x1B, GetNpcRef       );
	SET_INTRINSIC( 0x1E, AddToParty      );
	SET_INTRINSIC( 0x1F, RemoveFromParty );
	SET_INTRINSIC( 0x22, GetAvatarRef    );
	SET_INTRINSIC( 0x23, GetPartyList    );
	SET_INTRINSIC( 0x27, GetNpcName      );
	SET_INTRINSIC( 0x2F, IsNpcNearby     );
	SET_INTRINSIC( 0x32, DisplayRunes    );
	SET_INTRINSIC( 0x38, GameHour        );
	SET_INTRINSIC( 0x39, GameMinute      );
	SET_INTRINSIC( 0x3B, PartOfDay       );
	SET_INTRINSIC( 0x40, ItemSay         );
	SET_INTRINSIC( 0x42, GetLift         );
	SET_INTRINSIC( 0x43, SetLift         );
	SET_INTRINSIC( 0x5A, IsAvatarFemale  );
	SET_INTRINSIC( 0x62, IsAvatarInside  );
	SET_INTRINSIC( 0x7F, ItemSay         ); // in gump
	SET_INTRINSIC( 0x81, InGumpMode      );
	SET_INTRINSIC( 0x86, PlaySoundEffect2);
	SET_INTRINSIC( 0x88, GetItemFlag     );
	SET_INTRINSIC( 0x89, SetItemFlag     );
	SET_INTRINSIC( 0x8A, ClearItemFlag   );
	SET_INTRINSIC( 0x8D, GetPartyList    );
}

CUsecode::~CUsecode(void)
{
	if ( m_pFileSource )
		delete m_pFileSource;
}

bool CUsecode::Load()
{
    if ( m_Functions.size() > 0 ) // already read
		return true;

	ifstream ifsFlagInit( ".\\GAMEDAT\\FLAGINIT", ios_base::in | ios_base::binary );
	if ( !ifsFlagInit.is_open() ) {
		return FALSE;
	}
	ifsFlagInit.seekg( 0, ios_base::end );
	DWORD dwFileSize = (DWORD)ifsFlagInit.tellg();
	ASSERT(dwFileSize < sizeof(m_abyFlags));
	ifsFlagInit.seekg(0);
	ifsFlagInit.read( (char*)m_abyFlags, dwFileSize );
	ifsFlagInit.close();

    ifstream ifs( ".\\STATIC\\USECODE", ios_base::in | ios_base::binary );
	if ( !ifs.is_open() ) {
		return FALSE;
	}

	ifs.seekg( 0, ios_base::end );
	m_dwFileSize = (DWORD)ifs.tellg();

	ifs.seekg(0);
	m_pFileSource = new BYTE[m_dwFileSize];
	if ( m_pFileSource == NULL )
		throw runtime_error("Out of memory!!! @CUseCode::Init()");

	ifs.read( (char*)m_pFileSource, m_dwFileSize );

	PBYTE pCur = m_pFileSource;
	while ( pCur - m_pFileSource < (LONG_PTR)m_dwFileSize )
	{
		LONG_PTR offset = pCur - m_pFileSource;

		WORD id = *(WORD*)pCur; // number of the usecode function, sometimes linked to shape type

		ASSERT( m_Functions.find(id) == m_Functions.end() );

		if ( !m_Functions[id].Read( id, pCur ) )
			return true;

		//TRACE( "0x%08X ID:%4d(%3Xh), %4dByte(s), CODE(%4dbytes), ARGS(%d) VARS(%d) EXTERNS(%d)\n",
		//	offset, id, id,
		//	m_Functions[id].Size(),	m_Functions[id].CodeSize(),
		//	m_Functions[id].m_nNumArgs, m_Functions[id].m_nNumVars, m_Functions[id].m_nNumExterns );

		pCur += m_Functions[id].Size();
		ASSERT( pCur - m_pFileSource <= (LONG_PTR)m_dwFileSize );
	}

	// pocketwatch 159
	// sign 379, 820
	// sextant 650
	//m_Functions[2295].Parse();

	//m_Functions[0x400+2].Parse();
	//for ( int i = 0; i < 2048; i++ ) {
	//	if ( m_Functions.find(i) != m_Functions.end() ) {
	//		CUsecodeFunction& func = m_Functions[i];
	//		for ( int e = 0; e < func.m_nNumExterns; e++ )
	//		{
	//			if ( func.ExternFuncID(e) == 2078 )
	//			{
	//				func.Parse();
	//			}
	//		}
	//	}
	//}

	SHAPEID sid;
	sid.type = 0x402;
	sid.frame = 0;
	sid.reflected = 0;
	CMapComponent obj( sid, 56, 86, 2, 15, 2 );
	obj.Quality() = 255;

	//Execute( 0x402, 1,&obj);

	//UsecodeStack stack;
	//stack.push( CUsecodeInteger::New(0) );
	//stack.push( CUsecodeInteger::New(0) );
	//CallFunction( 1, m_Functions[2076], stack );

	return true;
}

CUsecodeValue* CUsecode::CallIntrinsicFunction( int nEvent, int nId, UsecodeStack& stack, CConversation& conv )
{
	return (this->*m_IntrinsicFuncPtr[nId])(nEvent,nId,stack,conv);
}

inline void RestoreContext(
	UsecodeStack& stack, CMapComponent*& pItem,
	int& nEvent, CUsecodeFunction*& pFunc,
	PBYTE& ipcur, PBYTE& ipend, vector<CUsecodeValue*>& locals )
{
	pItem		= (CMapComponent*)stack.top()->Pointer();    stack.top()->Delete(); stack.pop();
	nEvent		= stack.top()->Integer();                    stack.top()->Delete(); stack.pop();
	pFunc		= (CUsecodeFunction*)stack.top()->Pointer(); stack.top()->Delete(); stack.pop();
	ipcur		= (PBYTE)stack.top()->Pointer();             stack.top()->Delete(); stack.pop();
	ipend		= pFunc->Source() + pFunc->Size();

	// before restore the old locals, free the current locals
	for ( int i = 0; i < (int)locals.size(); i++ )
	{
		locals[i]->Delete();
	}

	int nNumLocals;
	nNumLocals	= stack.top()->Integer();                    stack.top()->Delete(); stack.pop();

	locals.resize(nNumLocals);
	for ( int i = 0; i < nNumLocals; i++ ) {
		locals[i] = stack.top();
		stack.pop();
	}
}

inline void SaveContext(
	UsecodeStack& stack, CMapComponent* pItem,
	int nEvent, CUsecodeFunction* pFunc,
	PBYTE ipcur, PBYTE ipend, const vector<CUsecodeValue*>& locals )
{
	for ( int i = (int)locals.size() - 1; i >= 0; i-- ) {
		stack.push( locals[i] );
	}

	stack.push( CUsecodeInteger::New( (int)locals.size() ) );
	stack.push( CUsecodePointer::New(ipcur) );
	stack.push( CUsecodePointer::New(pFunc) );
	stack.push( CUsecodeInteger::New(nEvent) );
	stack.push( CUsecodePointer::New(pItem) );
}

CUsecodeValue* CUsecode::CallFunction( UsecodeStack& stack, CConversation& conv )
{
	CMapComponent*			pItem;
	int						nEvent;
	CUsecodeFunction*		pFunc;
	PBYTE					ipcur;
	PBYTE					ipend;
	vector<CUsecodeValue*>	locals;

	RestoreContext( stack, pItem, nEvent, pFunc, ipcur, ipend, locals );

	DWORD SP = (DWORD)stack.size();

	while ( ipcur < ipend )
	{
		DbgPrint( "%08X: %02X ", ipcur, *ipcur );
		BYTE opcode = READ_U1(ipcur);

        switch ( opcode ) {
		case 0x02: // LOOP (2nd byte of loop)
			{
				int local1 = READ_S2(ipcur);
				int local2 = READ_S2(ipcur);
				int local3 = READ_S2(ipcur);
				int local4 = READ_S2(ipcur);
				// Get offset to end of loop
				SHORT offset = READ_S2(ipcur);

				DbgPrint( "LOOP2 - cur:%s, limit:%s, ",
					locals[local1]->Info().c_str(), locals[local2]->Info().c_str() );

				int nCurIndex = locals[local1]->Integer();
				int nBound = locals[local2]->Integer();
				if ( nCurIndex >= nBound ) {
					ipcur += offset;
					DbgPrint( "goto %08X\n", ipcur );
				}
				else {
					locals[local3]->Delete();
					locals[local3] = locals[local4]->Element(nCurIndex)->Clone();
					locals[local1]->Delete();
					locals[local1] = CUsecodeInteger::New(nCurIndex+1);

					DbgPrint( " var:%s, candidates:%s\n",
						locals[local3]->Info().c_str(),	locals[local4]->Info().c_str() );
				}
			}
			break;
		case 0x04: // start conversion
			{

				SHORT offset = READ_S2(ipcur);
				DbgPrint( "START CONVERSION - %08Xh(%d bytes)\n", ipcur, offset );

				if ( conv.NeedUserChoice() ) {
                    SaveContext( stack, pItem, nEvent, pFunc, ipcur, ipend, locals );
					// set the pointer in WorldView().m_pConv
					WorldView().m_pConversation = &conv;
					return CUsecodeInteger::New(USECODE_USER_INPUT);
				}
				else { // if no choices, continue
					ipcur += offset;
				}
			}
            break;
		case 0x05: // JNE.
			{
				SHORT jmp_to = READ_S2(ipcur);
				CUsecodeValue* p = stack.top(); stack.pop();
				DbgPrint( "JNE - POP 1 - false then %08X,(%d)\n", ipcur + jmp_to, p->Integer() );
				if ( p->Integer() == 0 ) {
					ipcur += jmp_to;
				}
				p->Delete();
			}
			break;
		case 0x06: // JMP.
			{
				SHORT offset = READ_S2(ipcur);
				DbgPrint( "JMP - jump to %08X\n", ipcur + offset );
				ipcur += offset;
			}
			break;
		case 0x07: // CMPS.
			{
				int cnt = READ_U2(ipcur); // number of strings to compare
				SHORT offset = READ_S2(ipcur);
				DbgPrint( "CMPS - compare %d strings in the stack - if no match then %08X\n", cnt, ipcur + offset );

                const char* pChoice = conv.HasChoice();
				ASSERT(pChoice);

				bool bFound = false;
				for ( ; !bFound && cnt > 0; cnt-- ) {
                    CUsecodeValue* pVal = stack.top(); stack.pop();
					if ( pVal->String() == pChoice ) {
						bFound = true;
					}
					pVal->Delete();
				}
				while ( cnt-- > 0 ) {
					stack.top()->Delete(); stack.pop();
				}

				if ( !bFound )
					ipcur += offset;
				else {
					int stop = 0;
				}
			}
			break;
		case 0x09: // ADD.
			{
				CUsecodeValue* pV2 = stack.top(); stack.pop();
				CUsecodeValue* pV1 = stack.top(); stack.pop();
				DbgPrint( "(%s)+(%s)=", pV1->Info().c_str(), pV2->Info().c_str() );
				*pV1 += *pV2;
				DbgPrint( "(%s)\n", pV1->Info().c_str() );
				stack.push( pV1 );
				pV2->Delete();
			}
			break;
		case 0x0A: // SUB.
			{
				CUsecodeValue* pV2 = stack.top(); stack.pop();
				CUsecodeValue* pV1 = stack.top(); stack.pop();
				int n = pV1->Integer() - pV2->Integer();
				stack.push( CUsecodeInteger::New(n) );
				DbgPrint( "(%s)-(%s)=(%d)\n", pV1->Info().c_str(), pV2->Info().c_str(), n );
				pV1->Delete();
				pV2->Delete();
			}
			break;
		case 0x0B: // DIV.
			{
				CUsecodeValue* pV2 = stack.top(); stack.pop();
				CUsecodeValue* pV1 = stack.top(); stack.pop();
				int n = pV1->Integer() / pV2->Integer();
				stack.push( CUsecodeInteger::New(n) );
				DbgPrint( "(%s)/(%s)=(%d)\n", pV1->Info().c_str(), pV2->Info().c_str(), n );
				pV1->Delete();
				pV2->Delete();
			}
			break;
		case 0x0C: // MUL.
			{
				CUsecodeValue* pV2 = stack.top(); stack.pop();
				CUsecodeValue* pV1 = stack.top(); stack.pop();
				int n = pV1->Integer() * pV2->Integer();
				stack.push( CUsecodeInteger::New(n) );
				DbgPrint( "(%s)*(%s)=(%d)\n", pV1->Info().c_str(), pV2->Info().c_str(), n );
				pV1->Delete();
				pV2->Delete();
			}
			break;
		case 0x0D: // MOD.
			{
				CUsecodeValue* pV2 = stack.top(); stack.pop();
				CUsecodeValue* pV1 = stack.top(); stack.pop();
				int n = pV1->Integer() % pV2->Integer();
				stack.push( CUsecodeInteger::New(n) );
				DbgPrint( "(%s)%%(%s)=(%d)\n", pV1->Info().c_str(), pV2->Info().c_str(), n );
				pV1->Delete();
				pV2->Delete();
			}
			break;
		case 0x0E: // AND.
			{
				CUsecodeValue* pV2 = stack.top(); stack.pop();
				CUsecodeValue* pV1 = stack.top(); stack.pop();
				int n = pV1->Integer() && pV2->Integer();
				stack.push( CUsecodeInteger::New(n) );
				DbgPrint( "(%s)&&(%s)=(%d)\n", pV1->Info().c_str(), pV2->Info().c_str(), n );
				pV1->Delete();
				pV2->Delete();
			}
			break;
		case 0x0F: // OR.
			{
				CUsecodeValue* pV2 = stack.top(); stack.pop();
				CUsecodeValue* pV1 = stack.top(); stack.pop();
				int n = pV1->Integer() || pV2->Integer();
				stack.push( CUsecodeInteger::New(n) );
				DbgPrint( "(%s)||(%s)=(%d)\n", pV1->Info().c_str(), pV2->Info().c_str(), n );
				pV1->Delete();
				pV2->Delete();
			}
			break;
		case 0x10: // NOT.
			{
				CUsecodeValue* pV1 = stack.top(); stack.pop();
				int n = !pV1->Integer();
				stack.push( CUsecodeInteger::New(n) );
				DbgPrint( "!(%s)=(%d)\n", pV1->Info().c_str(), n );
				pV1->Delete();
			}
			break;
		case 0x12: // POP into a variable.
			{
				SHORT index = READ_S2(ipcur);
				ASSERT( index >= 0 && index < pFunc->m_nNumLocals );
				DbgPrint( "POP (%s) into a variable - local %d\n", stack.top()->Info().c_str(), index );
				locals[index]->Delete();
				locals[index] = stack.top(); stack.pop();
			}
			break;
		case 0x13: // PUSH true.
			{
				DbgPrint( "PUSH TRUE\n" );
				stack.push( CUsecodeInteger::New(1) );
			}
			break;
		case 0x14: // PUSH false.
			{
				DbgPrint( "PUSH FALSE\n" );
				stack.push( CUsecodeInteger::New(0) );
			}
			break;
		case 0x16: // CMPGT.
			{
				CUsecodeValue* pV2 = stack.top(); stack.pop();
				CUsecodeValue* pV1 = stack.top(); stack.pop();
				bool b = pV1->Integer() > pV2->Integer();
				stack.push( CUsecodeInteger::New(b) );
				DbgPrint( "(%s)>(%s) = (%d)\n", pV1->Info().c_str(), pV2->Info().c_str(), b );
				pV1->Delete();
				pV2->Delete();
			}
			break;
		case 0x17: // CMPLT.
			{
				CUsecodeValue* pV2 = stack.top(); stack.pop();
				CUsecodeValue* pV1 = stack.top(); stack.pop();
				bool b = pV1->Integer() < pV2->Integer();
				stack.push( CUsecodeInteger::New(b) );
				DbgPrint( "(%s)<(%s) = (%d)\n", pV1->Info().c_str(), pV2->Info().c_str(), b );
				pV1->Delete();
				pV2->Delete();
			}
			break;
		case 0x18: // CMPGE.
			{
				CUsecodeValue* pV2 = stack.top(); stack.pop();
				CUsecodeValue* pV1 = stack.top(); stack.pop();
				bool b = pV1->Integer() >= pV2->Integer();
				stack.push( CUsecodeInteger::New(b) );
				DbgPrint( "(%s)>=(%s) = (%d)\n", pV1->Info().c_str(), pV2->Info().c_str(), b );
				pV1->Delete();
				pV2->Delete();
			}
			break;
		case 0x19: // CMPLE.
			{
				CUsecodeValue* pV2 = stack.top(); stack.pop();
				CUsecodeValue* pV1 = stack.top(); stack.pop();
				bool b = pV1->Integer() <= pV2->Integer();
				stack.push( CUsecodeInteger::New(b) );
				DbgPrint( "(%s)<=(%s) = (%d)\n", pV1->Info().c_str(), pV2->Info().c_str(), b );
				pV1->Delete();
				pV2->Delete();
			}
            break;
		case 0x1A: // CMPNE.
			{
				CUsecodeValue* pV2 = stack.top(); stack.pop();
				CUsecodeValue* pV1 = stack.top(); stack.pop();
				bool b = pV1->Integer() != pV2->Integer();
				stack.push( CUsecodeInteger::New(b) );
				DbgPrint( "(%s)!=(%s) = (%d)\n", pV1->Info().c_str(), pV2->Info().c_str(), b );
				pV1->Delete();
				pV2->Delete();
			}
			break;
		case 0x1C: // ADDSI.
			{
				WORD offset = READ_U2(ipcur);
				ASSERT( offset < pFunc->DataSize() );
				DbgPrint( "APPEND STRING %d '%s'\n", offset, pFunc->DataSeg() + offset );
				conv.AppendMessage( (char*)pFunc->DataSeg() + offset );
                break;
			}
			break;
		case 0x1D: // PUSHS.
			{
				WORD offset = READ_U2(ipcur);
				ASSERT( offset < pFunc->DataSize() );
                DbgPrint( "PUSH STRING %d '%s'\n", offset, pFunc->m_pDataSeg + offset );
				stack.push( CUsecodeString::New((char*)(pFunc->DataSeg()+offset)) );
			}
			break;
		case 0x1E: // ARRC.
			{
				// Get # values to pop into array.
				WORD num = READ_U2(ipcur);
				DbgPrint( "GET %d values from the stack to form an array, then push the array\n", num );
				CUsecodeArray* pArray = CUsecodeArray::New(num);
				for ( int i = 0; i < num; i++ ) {
					CUsecodeValue* p = stack.top(); stack.pop();
					ASSERT( p->ID() != UVID_ARRAY ); // supposed it is not an array
					pArray->Set( i, p );
				}
				stack.push(pArray);
			}
			break;
		case 0x1F: // PUSHI.
			{ // Might be negative.
				SHORT ival = READ_S2(ipcur);
				DbgPrint( "PUSHI %d\n", ival );
				stack.push( CUsecodeInteger::New(ival) );
			}
			break;
		case 0x21: // PUSH.
			{
				SHORT index = READ_S2(ipcur);
				ASSERT( index >= 0 && index < pFunc->m_nNumLocals );
				DbgPrint( "PUSH a local %d(%s)\n", index, locals[index]->Info().c_str() );
				stack.push( locals[index]->Clone() );
			}
			break;
		case 0x22: // CMPEQ.
			{
				CUsecodeValue* pV2 = stack.top(); stack.pop();
				CUsecodeValue* pV1 = stack.top(); stack.pop();
				bool b = (*pV1 == *pV2);
				DbgPrint( "CMPEQ - POP 2 - PUSH 1,(%s)==(%s)=(%d)\n", pV1->Info().c_str(), pV2->Info().c_str(), b );
				pV1->Delete();
				pV2->Delete();
				stack.push( CUsecodeInteger::New(b) );
			}
			break;
		case 0x24: // CALL. another function
			{
				SHORT offset = READ_S2(ipcur);
				ASSERT( offset >= 0 && offset < pFunc->m_nNumExterns );

				WORD nFuncId = pFunc->ExternFuncID(offset);
				ASSERT(m_Functions.find(nFuncId) != m_Functions.end());

				DbgPrint( "CALL FUNCTION %d\n", nFuncId );

				// load the arguments first
				CUsecodeFunction* pFuncNew = &m_Functions[nFuncId];
				ASSERT( stack.size() >= pFuncNew->m_nNumArgs );
				vector<CUsecodeValue*> args(pFuncNew->m_nNumArgs);
				int i = 0;
				for ( ; i < pFuncNew->m_nNumArgs; i++ ) {
					args[pFuncNew->m_nNumArgs-1-i] = stack.top(); stack.pop();
				}

				// push the current status in the stack
				SaveContext( stack, pItem, nEvent, pFunc, ipcur, ipend, locals );
				SP = (DWORD)stack.size();

				// reset the locals
				locals.resize( pFuncNew->m_nNumLocals );
				for ( int i = 0; i < pFuncNew->m_nNumArgs; i++ ) {
					locals[i] = args[i];
				}
				for ( ; i < pFuncNew->m_nNumLocals; i ++ ) {
					locals[i] = CUsecodeInteger::New(0);
				}

				// set the new status
				pFunc = pFuncNew;
				ipcur = pFunc->CodeSeg();
				ipend = pFunc->CodeSeg() + pFunc->CodeSize();

				// ok to process the new function
			}
			break;
		case 0x25: // RET. (End of procedure reached)
			{
				DbgPrint( "END OF PRECUDRE\n" );
				// should have no return value?
				ASSERT( stack.size() == 0 );
                // no more proceduer
                // clear the local variables
				for ( int i = 0; i < (int)locals.size(); i++ ) {
					locals[i]->Delete();
				}
				return CUsecodeInteger::New(USECODE_DONE);
				// end of procedure
			}
			break;
		case 0x26: // AIDX.
			{
                SHORT offset = READ_S2(ipcur);
				ASSERT( offset >= 0 && offset < pFunc->m_nNumLocals );

				CUsecodeValue* pValue = stack.top(); stack.pop();
				DbgPrint( "0x26 - pop a index (%s)(1 based) to refer to locals[%d], then push the local\n", pValue->Info().c_str(), offset );
				int index = pValue->Integer() - 1;
				pValue->Delete();
				stack.push( locals[offset]->Element(index)->Clone() );
			}
			break;
		case 0x2C: // RET. (Return from procedure)
			{
				DbgPrint( "RETURN FROM PROCEDURE, return back to the caller.\n" );
				// check the information in the stack
				ASSERT(FALSE); // need to check?
			}
			break;
		case 0x2D: // RET. (Return from function)
			{
				DbgPrint( "RETURN FROM FUNCTION\n" );
                // should have a return value?
				ASSERT( stack.size() == SP + 1 );
				CUsecodeValue* pRetVal = stack.top(); stack.pop();

				// when we are called by another function,
				// we need to make sure the size of the stack is same as the beginning status
				ASSERT( SP == stack.size() );
				RestoreContext( stack, pItem, nEvent, pFunc, ipcur, ipend, locals );

				SP = (DWORD)stack.size();
                // put the return value to the stack and back to the previous procedure
				stack.push(pRetVal);
			}
			break;
		case 0x2E: // INITLOOP (1st byte of loop)
			{
				int nextopcode = *ipcur;
				ASSERT( nextopcode == 0x02 );

				int local1 = *(SHORT*)(ipcur+1);
				int local2 = *(SHORT*)(ipcur+3);
				int local3 = *(SHORT*)(ipcur+5);
				int local4 = *(SHORT*)(ipcur+7);

				locals[local1]->Delete();
				locals[local1] = CUsecodeInteger::New(0);

				locals[local2]->Delete();
				locals[local2] = CUsecodeInteger::New( locals[local4]->Count() );

				locals[local3]->Delete();
				locals[local3] = locals[local4]->Element(0)->Clone();

				DbgPrint( "INITLOOP - (local %d)cur:%s, (local %d)limit:%s, (local %d)var:%s, (local %d)candidates:%s\n",
					local1, locals[local1]->Info().c_str(),
					local2, locals[local2]->Info().c_str(),
					local3, locals[local3]->Info().c_str(),
					local4, locals[local4]->Info().c_str() );
			}
			break;
		case 0x2F: // ADDSV.
			{
				SHORT index = READ_S2(ipcur);
				ASSERT( index >= 0 && index < pFunc->m_nNumLocals );
				DbgPrint( "APPEND a string or integer\n" );
				conv.AppendMessage( locals[index]->String().c_str() );
			}
			break;
		case 0x30: // IN.  Is a val. in an array?
			{
				DbgPrint( "pop an array and pop a value then push if the value in the array\n" );
				CUsecodeValue* pList   = stack.top(); stack.pop();
				CUsecodeValue* pTarget = stack.top(); stack.pop();
				ASSERT( pTarget->ID() == UVID_POINTER && pList->ID() == UVID_ARRAY );
				bool bResult = false;
				for ( int i = 0; i < pList->Count(); i++ ) {
					if ( pTarget->Pointer() == pList->Element(i)->Pointer() ) {
						bResult = true;
						break;
					}
				}
				stack.push( CUsecodeInteger::New(bResult?1:0) );
				pTarget->Delete();
				pList->Delete();
			}
			break;
		case 0x31: // Unknown.
			{
				ASSERT(FALSE);
			}
			break;
		case 0x32: // RET. (End of function reached)
			{
				DbgPrint( "END OF FUNCTION\n" );
				ASSERT(FALSE);
			}
			break;
		case 0x33: // SAY.
			{
				// should show the pending texts;
				DbgPrint( "SAY strings: '%s'\n", conv.ShowMessage() );
				SaveContext( stack, pItem, nEvent, pFunc, ipcur, ipend, locals );
				WorldView().m_pConversation = &conv;
				conv.UpdateDisplayTexts();
				return CUsecodeInteger::New(USECODE_USER_INPUT);
			}
			break;
		case 0x38: // CALLIS. call the intrinsic function and push the result into the stack
			{
				WORD nId = READ_S2(ipcur);
				BYTE count = READ_U1(ipcur); // # of parameters.
				DbgPrint( "CALL INTRINSIC %02Xh with %d parameters, then push the result\n", nId, count );

				stack.push( CUsecodeInteger::New(count) ); // push the count of the parameters
				CUsecodeValue* pV = CallIntrinsicFunction( nEvent, nId, stack, conv );
				stack.push(pV); // push into the stack
			}
			break;
		case 0x39: // CALLI. call the intrinsic function and discard the result
			{
				WORD nId = READ_U2(ipcur);
				WORD count = READ_U1(ipcur); // # of parameters.
				DbgPrint( "CALL INTRINSIC %02Xh with %d parameters without push the result\n", nId, count );

				stack.push( CUsecodeInteger::New(count) ); // push the count of the parameters
				CUsecodeValue* pV = CallIntrinsicFunction( nEvent, nId, stack, conv );
				pV->Delete(); // delete it
			}
			break;
		case 0x3E: // PUSH ITEMREF.
			{
				DbgPrint( "PUSH ITEMREF\n" );
				ASSERT(pItem!=NULL);
				stack.push( CUsecodePointer::New(pItem) );
			}
			break;
		case 0x3F: // ABRT.
			{
				DbgPrint( "ABORT FUNCTION\n" );
				// clear the entire call stack up to the entry point
				ASSERT(FALSE);
			}
			break;
		case 0x40: // end conversation
			{
				DbgPrint( "END OF CONVERSION\n" );
				// clear the pointer in WorldView().m_pConv
				WorldView().m_pConversation = NULL;
			}
			break;
		case 0x42: // PUSHF.
			{
				SHORT index = READ_S2(ipcur);
				ASSERT( index >= 0 && index < sizeof(m_abyFlags) );
				int nFlag = Flag(index);
				DbgPrint( "PUSH a flag(%d) = %d(%02Xh)\n", index, nFlag, nFlag );
				stack.push( CUsecodeInteger::New(nFlag) );
			}
			break;
		case 0x43: // POPF.
			{
				SHORT index = READ_S2(ipcur);
				ASSERT( index >= 0 && index < sizeof(m_abyFlags) );
				DbgPrint( "POP a flag\n" );
				Flag(index) = (BYTE)stack.top()->Integer(); stack.top()->Delete(); stack.pop();
			}
			break;
		case 0x44: // PUSHB.
			{
				BYTE b = READ_U1(ipcur);
				DbgPrint( "PUSH a byte %d(%Xh)\n", b, b );
				stack.push( CUsecodeInteger::New(b) );
			}
			break;
		case 0x46: // Set array element.
			{
				// Get # of local array.
				SHORT offset = READ_S2(ipcur);
				ASSERT( offset >= 0 && offset < pFunc->m_nNumLocals );
				DbgPrint( "SET ARRAY ELEMENT\n" );
			}
			break;
		case 0x47: // CALLE.  Stack has caller_item.
			{
				DbgPrint( "pop a value, get item by it, push it again, call function\n" );
				SHORT offset = READ_S2(ipcur);
			}
			break;
		case 0x48: // PUSH EVENTID.
			{
				DbgPrint( "PUSH EVENT_ID,(%d)\n", nEvent );
				stack.push(CUsecodeInteger::New(nEvent)); // always push 1 to be double-clicks
			}
			break;
		case 0x4A: // ARRA.
			{
				DbgPrint( "pop 2 values, one is value, the other is an array, push concat?\n" );
				ASSERT(FALSE);
			}
			break;
		case 0x4B: // POP EVENTID.
			{
				DbgPrint( "POP EVENT_ID\n" );
				nEvent = stack.top()->Integer();
				stack.top()->Delete();
				stack.pop();
			}
			break;
		case 0x4C: // debugging opcode from spanish SI (line number)
			{
				ASSERT(FALSE);
			}
			break;
		case 0x4D: // debugging opcode from spanish SI (function init)
			{
				ASSERT(FALSE);
			}
			break;
		case 0x50: // PUSH static.
			{
				SHORT offset = READ_S2(ipcur);
                DbgPrint( "PUSH statics\n" );
				ASSERT(FALSE);
			}
			break;
		case 0x51: // POP static.
			{
				SHORT offset = READ_S2(ipcur);
				DbgPrint( "POP statics\n" );
				ASSERT(FALSE);
			}
			break;
		case 0x52: // CALLO (call original).
			{
				DbgPrint( "CALLO\n" );
                SHORT offset = READ_S2(ipcur);
				ASSERT(FALSE);
			}
			break;
		default:
			ASSERT(FALSE);
			break;
		}
	}

	ASSERT(FALSE);
	return NULL;
}

//
// class CIntrinsicParameters
//
// It's a help class to support to get parameters from the stack according to nParamCount.
// And it can automatically delete m_Params after leaving the intrinsic function.
//
class CIntrinsicParameters
{
	CUsecodeValue* m_Params[8];
	int m_nCount;
public:
	CIntrinsicParameters( int nParamCount, UsecodeStack& stack )
	{
		ASSERT( stack.size() >= 1 && stack.top()->ID() == UVID_INTEGER );
		m_nCount = stack.top()->Integer(); stack.top()->Delete(); stack.pop();
		ASSERT( (int)stack.size() >= m_nCount && m_nCount == nParamCount && m_nCount < 8 );
		for ( int i = 0; i < m_nCount; i++ ) {
			m_Params[i] = stack.top(); stack.pop();
		}
	}
	~CIntrinsicParameters()
	{
		for ( int i = 0; i < m_nCount; i++ ) {
			m_Params[i]->Delete();
		}
	}
	CUsecodeValue* operator[](int index)
	{
		ASSERT( index >= 0 && index < m_nCount );
		return m_Params[index];
	}
};

CUsecodeValue* CUsecode::IntrinsicUnknown( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	DbgPrint( "Unknown intrinsic function %d(%Xh) - ", nIntrinsicID, nIntrinsicID );
	ASSERT(FALSE);

	ASSERT( stack.size() >= 1 && stack.top()->ID() == UVID_INTEGER );
	int nParamCount = stack.top()->Integer(); stack.top()->Delete(); stack.pop();

	ASSERT( (int)stack.size() >= nParamCount );
	for ( int i = 0; i < nParamCount; i++ ) {
		CUsecodeValue* p = stack.top(); stack.pop();
		DbgPrint( "(%d:%s), ", i, p->Info().c_str() );
		p->Delete();
	}

	DbgPrint("\n");
	return CUsecodeInteger::New(0);
}

// 0x00
CUsecodeValue* CUsecode::IntrinsicGetRandomNumber( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(1,stack);

	int nRange = params[0]->Integer();

	int n = 0;
	if ( nRange != 0 ) {
        n  = 1 + (rand() % nRange);
	}

	return CUsecodeInteger::New(n);
}

// 0x03
CUsecodeValue* CUsecode::IntrinsicShowNpcFace( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	// Show_npc_face0(npc, frame).
	CIntrinsicParameters params(2,stack);

	int nId = params[0]->Integer();
	int nShapeFrame= params[1]->Integer();

	DbgPrint( "Show Npc Face (%d,%d)\n", nId, nShapeFrame );
	ASSERT(nId<0&&nId>=-255);
	CPlayerCharacter* p = Character(-nId);

	conv.ShowNpcFace( p->Attrs().face_num, nShapeFrame );

	return CUsecodeInteger::New(0);
}

// 0x04
CUsecodeValue* CUsecode::IntrinsicRemoveNpcFace( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(1,stack);

	int nId = params[0]->Integer();
	DbgPrint( "Remove Npc Face (%d)\n", nId );
	ASSERT(nId<0&&nId>=-255);
	CPlayerCharacter* p = Character(-nId);
	conv.RemoveNpcFace( p->Attrs().face_num );

	return CUsecodeInteger::New(0);
}

// 0x05
CUsecodeValue* CUsecode::IntrinsicAddAnswer( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(1,stack);

	DbgPrint( "AddAnswer (%s): ", params[0]->Info().c_str() );
	conv.AddAnswers( params[0] );
	DbgPrint("\n");

	return CUsecodeInteger::New(0);
}

// 0x06
CUsecodeValue* CUsecode::IntrinsicRemoveAnswer( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(1,stack);

	DbgPrint( "RemoveAnswer (%s)\n", params[0]->String().c_str() );
	conv.RemoveAnswer( params[0]->String() );

	return CUsecodeInteger::New(0);
}

// 0x07
CUsecodeValue* CUsecode::IntrinsicPushAnswer( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(0,stack);

	DbgPrint( "PushAnswer\n" );
	conv.PushAnswers();

	return CUsecodeInteger::New(0);
}

// 0x08
CUsecodeValue* CUsecode::IntrinsicPopAnswer( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(0,stack);

	DbgPrint( "PopAnswer\n" );
	conv.PopAnswers();

	return CUsecodeInteger::New(0);
}

// 0x09,
CUsecodeValue* CUsecode::IntrinsicClearAnswer( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(0,stack);

	DbgPrint( "ClearAnswer\n" );
	conv.ClearAnswers();

	return CUsecodeInteger::New(0);
}

// 0x0A
CUsecodeValue* CUsecode::IntrinsicSelectFromMenu( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	//user_choice = 0;
	//const char *choice = get_user_choice();
	//user_choice = 0;
	//Usecode_value u(choice);
	CIntrinsicParameters params(0,stack);
	return CUsecodeInteger::New(0); // select 1st option
}

// 0x0B
CUsecodeValue* CUsecode::IntrinsicSelectFromMenu2( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	// Return index (1-n) of choice.
	//user_choice = 0;
	//Usecode_value val(get_user_choice_num() + 1);
	//user_choice = 0;
	CIntrinsicParameters params(0,stack);
    return CUsecodeInteger::New(1);
}

// 0x0D
CUsecodeValue* CUsecode::IntrinsicSetItemShape( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(2,stack);

	CMapComponent* pItem = (CMapComponent*)params[0]->Pointer();
	int nShapeType = params[1]->Integer();
	pItem->SetShapeType(nShapeType);

	return CUsecodeInteger::New(nShapeType);
}

// 0x11
CUsecodeValue* CUsecode::IntrinsicGetItemShape( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(1,stack);

	CMapComponent* pItem = (CMapComponent*)params[0]->Pointer();
	int nShapeType = pItem->ShapeID().type;

	return CUsecodeInteger::New(nShapeType);
}

// 0x12
CUsecodeValue* CUsecode::IntrinsicGetItemFrame( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(1,stack);

	CMapComponent* pItem = (CMapComponent*)params[0]->Pointer();
	int nShapeFrame = pItem->ShapeID().frame; // need to return reflect?

	return CUsecodeInteger::New(nShapeFrame);
}

// 0x13
CUsecodeValue* CUsecode::IntrinsicSetItemFrame( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(2,stack);

	CMapComponent* pItem = (CMapComponent*)params[0]->Pointer();
	int nShapeFrame = params[1]->Integer();

	ASSERT(nShapeFrame<32); // just want to know if someone wants to reflect, >=32
	pItem->SetShapeFrame(nShapeFrame);

	return CUsecodeInteger::New(nShapeFrame);
}

// 0x14
CUsecodeValue* CUsecode::IntrinsicGetItemQuality( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(1,stack);

	CMapComponent* pItem = (CMapComponent*)params[0]->Pointer();
	int nQuality = pItem->Quality();

	return CUsecodeInteger::New(nQuality);
}

// 0x15
CUsecodeValue* CUsecode::IntrinsicSetItemQuality( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(2,stack);

	CMapComponent* pItem = (CMapComponent*)params[0]->Pointer();
	int nQuality = params[1]->Integer();
    pItem->Quality() = nQuality;

	return CUsecodeInteger::New(nQuality);
}

// 0x16
CUsecodeValue* CUsecode::IntrinsicGetItemQuantity( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(1,stack);

	CMapComponent* pItem = (CMapComponent*)params[0]->Pointer();
	int nQuantity = pItem->Quantity();

	return CUsecodeInteger::New(nQuantity);
}

// 0x17
CUsecodeValue* CUsecode::IntrinsicSetItemQuantity( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(2,stack);

	CMapComponent* pItem = (CMapComponent*)params[0]->Pointer();
	int nQuantity = params[1]->Integer();
    pItem->Quantity() = nQuantity;

	return CUsecodeInteger::New(nQuantity);
}

// 0x18
CUsecodeValue* CUsecode::IntrinsicGetObjPos( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(1,stack);

	int nObjId = params[0]->Integer();
	CMapComponent* pItem = NULL;
	if ( nObjId == -356 ) {
		// avatar
		pItem = Avatar();
	}
	else {
		ASSERT(FALSE);
	}
	CUsecodeArray* p = CUsecodeArray::New(3);
	p->Set( 0, CUsecodeInteger::New( pItem->AbsXTile() ) );
	p->Set( 1, CUsecodeInteger::New( pItem->AbsYTile() ) );
	p->Set( 2, CUsecodeInteger::New( pItem->ZTile() ) );

	return p;
}

// 0x1B
CUsecodeValue* CUsecode::IntrinsicGetNpcRef( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(1,stack);

	int nIndex = params[0]->Integer();
	ASSERT( params[0]->ID() == UVID_INTEGER && nIndex < 0 );
	nIndex = -nIndex;

	return CUsecodePointer::New( Character(nIndex) );
}

// 0x1E
CUsecodeValue* CUsecode::IntrinsicAddToParty( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	// NPC joins party.
	CIntrinsicParameters params(1,stack);

	int nIndex = params[0]->Integer();
	ASSERT( nIndex < 0 && nIndex != - 356 );

	Party().Add( Character(-nIndex) );

	return CUsecodeInteger::New(nIndex); // just for reference
}

// 0x1F
CUsecodeValue* CUsecode::IntrinsicRemoveFromParty( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	// NPC leaves party.
	CIntrinsicParameters params(1,stack);

	int nIndex = params[0]->Integer();
	ASSERT( nIndex < 0 && nIndex != - 356 );

	Party().Remove( Character(-nIndex) );

	return CUsecodeInteger::New(nIndex); // just for reference
}

// 0x22
CUsecodeValue* CUsecode::IntrinsicGetAvatarRef( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(0,stack);

	// guess
	CCharacter* pAvatar = Avatar();

	return CUsecodePointer::New(pAvatar);
}

// 0x23, 0x8D
CUsecodeValue* CUsecode::IntrinsicGetPartyList( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(0,stack);

	CUsecodeArray* p = CUsecodeArray::New( Party().Count() );
	for ( int i = 0; i < Party().Count(); i++ ) {
		p->Set( i, CUsecodePointer::New( Party().Member(i) ) );
	}

	return p;
}

// 0x27
CUsecodeValue* CUsecode::IntrinsicGetNpcName( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(1,stack);

	CMapComponent* pObj = (CMapComponent*)params[0]->Pointer();

	return CUsecodeString::New( pObj->Name() );
}

// 0x2F
CUsecodeValue* CUsecode::IntrinsicIsNpcNearby( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(1,stack);

	ASSERT( params[0]->ID() == UVID_POINTER );
	CMapComponent* pObj = (CMapComponent*)params[0]->Pointer();
	ASSERT( pObj->IsCharacter() );
	CPlayerCharacter* pChr = (CPlayerCharacter*)pObj;
	CPlayerCharacter* pAvatar = Avatar();

	TILE3D t0;
	pAvatar->Get3DPosition(t0);

	TILE3D t1;
	pChr->Get3DPosition(t1);

	float dist = t0.Distance(t1);

	return CUsecodeInteger::New( dist <= 20 ? 1 : 0 ); // nearby
}

// 0x32
CUsecodeValue* CUsecode::IntrinsicDisplayRunes( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	// Render text into runes for signs, tombstones, plaques and the like
	// Display sign (gump #, array_of_text).
	CIntrinsicParameters params(2,stack);

	int nShapeType = params[0]->Integer();
	int nCount = params[1]->Count(); // array

	DbgPrint( "DisplayRunes: gump(%d)\n", nShapeType );

	CSignGump* pGump = WorldView().OpenSignGump( nShapeType );

	for ( int i = 0; i < nCount; i++ ) {
		string str = params[1]->Element(i)->String();
		string text;
		for ( unsigned t = 0; t < str.length(); t++ ) {
			char ch = str.at(t);
			switch(ch) {
			case 40: text.append("TH"); break;
			case 41: text.append("EE"); break;
			case 42: text.append("NG"); break;
			case 43: text.append("EA"); break;
			case 44: text.append("ST"); break;
			case '|': text.push_back(' '); break;
			default:
				if (ch>='a')
					text.push_back(ch-32);
				else
					text.push_back(ch);
			}
		}

		DbgPrint( "\t'%s'\n", text.c_str());

		pGump->AddText( text.c_str() );
	}

	return CUsecodeInteger::New(nShapeType); // just for reference
}

// 0x38
CUsecodeValue* CUsecode::IntrinsicGameHour( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(0,stack);
	return CUsecodeInteger::New(WorldClock().Hour());
}

// 0x39
CUsecodeValue* CUsecode::IntrinsicGameMinute( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(0,stack);
	return CUsecodeInteger::New(WorldClock().Minute());
}

// 0x3B
CUsecodeValue* CUsecode::IntrinsicPartOfDay( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	// Return 3-hour # (0-7, 0=midnight).
	CIntrinsicParameters params(0,stack);
	return CUsecodeInteger::New(WorldClock().Hour()/3);
}

// 0x40, 0x7F
CUsecodeValue* CUsecode::IntrinsicItemSay( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(2,stack);

	CMapComponent* pItem = (CMapComponent*)params[0]->Pointer();
	DbgPrint( "ItemSay: '%s'\n", params[1]->String().c_str() );

	return CUsecodeInteger::New(0); // just for reference
}

// 0x42
CUsecodeValue* CUsecode::IntrinsicGetLift( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(1,stack);

	CMapComponent* pItem = (CMapComponent*)params[0]->Pointer();
	ASSERT(pItem);

	return CUsecodeInteger::New( pItem->ZTile() );
}

// 0x43
CUsecodeValue* CUsecode::IntrinsicSetLift( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(2,stack);

	CMapComponent* pItem = (CMapComponent*)params[0]->Pointer();
	ASSERT(pItem);
	int nNewLift = params[1]->Integer();
	ASSERT( nNewLift >= 0 && nNewLift < 16 );

	pItem->MoveTo( pItem->AbsXTile(), pItem->AbsYTile(), nNewLift );

	return CUsecodeInteger::New( nNewLift ); // just for reference
}

// 0x5A
CUsecodeValue* CUsecode::IntrinsicIsAvatarFemale( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(0,stack);
	return CUsecodeInteger::New( Avatar()->Attrs().sex ? FALSE : TRUE );
}

// 0x62
CUsecodeValue* CUsecode::IntrinsicIsAvatarInside( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(0,stack);
	return CUsecodeInteger::New(0); // always not inside
}

// 0x81
CUsecodeValue* CUsecode::IntrinsicInGumpMode( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(0,stack);
	return CUsecodeInteger::New(0); // always not in gump mode
}

// 0x86
CUsecodeValue* CUsecode::IntrinsicPlaySoundEffect2( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	ASSERT(FALSE);
	return CUsecodeInteger::New(0);
}

// 0x88
CUsecodeValue* CUsecode::IntrinsicGetItemFlag( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(2,stack);

    ASSERT( params[0]->ID() == UVID_POINTER );
	CMapComponent* pObj = (CMapComponent*)params[0]->Pointer();
	int nItemFlagIndex = params[1]->Integer();

	return CUsecodeInteger::New( pObj->GetFlag((ObjFlag)nItemFlagIndex) ? 1 : 0 );
}

// 0x89
CUsecodeValue* CUsecode::IntrinsicSetItemFlag( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(2,stack);

    ASSERT( params[0]->ID() == UVID_POINTER );
	CMapComponent* pObj = (CMapComponent*)params[0]->Pointer();
	int nItemFlagIndex = params[1]->Integer();

	pObj->SetFlag((ObjFlag)nItemFlagIndex);
	return CUsecodeInteger::New(nItemFlagIndex); // just for reference
}

// 0x8A
CUsecodeValue* CUsecode::IntrinsicClearItemFlag( int nEvent, int nIntrinsicID, UsecodeStack& stack, CConversation& conv )
{
	CIntrinsicParameters params(2,stack);

    ASSERT( params[0]->ID() == UVID_POINTER );
	CMapComponent* pObj = (CMapComponent*)params[0]->Pointer();
	int nItemFlagIndex = params[1]->Integer();

	pObj->ClearFlag((ObjFlag)nItemFlagIndex);
	return CUsecodeInteger::New(nItemFlagIndex); // just for reference
}

int CUsecode::Execute( int nFuncID, int nEvent, CMapComponent* pCaller )
{
	if ( m_Functions.find(nFuncID) == m_Functions.end() )
		return USECODE_DONE; // no usecode function!!!

	CUsecodeFunction* pFunc = &m_Functions[nFuncID];
	// it seems that it is reasonable that being called with one argument
	ASSERT( pFunc->m_nNumArgs == 1 );

	CConversation* pConversation = new CConversation;

	UsecodeStack& stack = pConversation->m_Stack;

	vector<CUsecodeValue*> locals(pFunc->m_nNumLocals);
	locals[0] = CUsecodePointer::New(pCaller);
	for ( int i = 1; i < pFunc->m_nNumLocals; i++ ) {
		locals[i] = CUsecodeInteger::New(0);
	}

	SaveContext( stack, pCaller, nEvent, pFunc, pFunc->CodeSeg(), pFunc->CodeSeg() + pFunc->CodeSize(), locals );

    CUsecodeValue* pRetVal = CallFunction(pConversation->m_Stack,*pConversation);

	ASSERT( pRetVal );

	int nRet = pRetVal->Integer();
	pRetVal->Delete();

	if ( nRet == USECODE_DONE ) {
		ASSERT( stack.size() == 0 );
        CUsecodeInteger::Alert();
		CUsecodeString::Alert();
		CUsecodePointer::Alert();
		CUsecodeArray::Alert();

		// free the memory
		delete pConversation;
		WorldView().m_pConversation = NULL; // in case, no end of conversion is called
	}
	else {
		// Usecode 0x04 will place pConversation to WorldView().m_pConv in the CallFunction
		// Usecode 0x40 will set WorldView().m_pConv to NULL
		// Usecode 0x33 will also set WorldView().m_pConv to pConversation
	}
	return nRet;
}

int CUsecode::ContinueConversation( CConversation* pConv )
{
	WorldView().m_pConversation = NULL; // in case, it processes "SAY", not "START CONVERSATION"

	CUsecodeValue* pRetVal = CallFunction( pConv->m_Stack, *pConv );
	ASSERT( pRetVal );

	int nRet = pRetVal->Integer();
	pRetVal->Delete();

	if ( nRet == USECODE_DONE ) {
		ASSERT( pConv->m_Stack.size() == 0 );
        CUsecodeInteger::Alert();
		CUsecodeString::Alert();
		CUsecodePointer::Alert();
		CUsecodeArray::Alert();

		// free the memory
		delete pConv;
		WorldView().m_pConversation = NULL; // in case, no end of conversion is called
	}
	else {
		// see comments in Execute(...)
	}
	return nRet;
}

//
// class CUsecodeFunction
//
CUsecodeFunction::CUsecodeFunction()
{
	memset( this, 0, sizeof(*this) );
    m_nID = -1;
}

CUsecodeFunction::~CUsecodeFunction()
{
}

bool CUsecodeFunction::Read( WORD id, PBYTE pSource )
{
	ASSERT(m_pSource == NULL);

	m_pSource = pSource;

	m_nID = READ_U2(pSource);
	ASSERT( m_nID == id );

	m_nSourceSize = READ_U2(pSource) + 2 * sizeof(WORD);

	m_pSourceEnd = m_pSource + m_nSourceSize;

	m_nDataLen = READ_U2(pSource);
	m_pDataSeg = pSource;
	pSource += m_nDataLen;

	m_nNumArgs = READ_U2(pSource);
	m_nNumVars = READ_U2(pSource);

	m_nNumExterns = READ_U2(pSource);
	m_pExterns = pSource;
	pSource += m_nNumExterns * sizeof(WORD);

	m_pCodeSeg = pSource;

	m_nNumLocals = m_nNumArgs + m_nNumVars;
	m_nCodeLen = (WORD)(m_pSourceEnd - m_pCodeSeg);

	return true;
}

void CUsecodeFunction::Parse()
{
	DbgPrint( "ID:     %4d(%Xh)\n", m_nID, m_nID );
	DbgPrint( "SOURCE: %4d bytes, beg %08Xh - end %08Xh\n", m_nSourceSize, m_pSource, m_pSourceEnd );
	DbgPrint( "DATA:   %4d bytes, beg %08Xh - end %08Xh\n", m_nDataLen, m_pDataSeg, m_pDataSeg + m_nDataLen );
	DbgPrint( "CODE:   %4d bytes, beg %08Xh - end %08Xh\n", m_nCodeLen, m_pCodeSeg, m_pSourceEnd );
	DbgPrint( "%d args, %d vars, %d externs\n", m_nNumArgs, m_nNumVars, m_nNumExterns );

	PBYTE ip = m_pCodeSeg;

	while ( ip < m_pSourceEnd )
	{
		DbgPrint( "%08X: %02X ", ip, *ip );
		BYTE opcode = READ_U1(ip);

        switch ( opcode ) {
		case 0x02: // LOOP (2nd byte of loop)
			{
				// Counter (1-based).
				int local1 = READ_S2(ip);
				// Total count.
				int local2 = READ_S2(ip);
				// Current value of loop var.
				int local3 = READ_S2(ip);
				// Array of values to loop over.
				int local4 = READ_S2(ip);
				// end of loops
				SHORT offset = READ_S2(ip);

				ASSERT( local1 >= 0 && local1 < m_nNumLocals );
				ASSERT( local2 >= 0 && local2 < m_nNumLocals );
				ASSERT( local3 >= 0 && local3 < m_nNumLocals );
				ASSERT( local4 >= 0 && local4 < m_nNumLocals );

				DbgPrint( "LOOP2 - %d %d %d %d - end %08X\n", local1, local2, local3, local4, ip + offset );
			}
			break;
		case 0x04: // start conversation
			{
				SHORT offset = READ_S2(ip);
				DbgPrint( "START CONVERSION - %08Xh, if no choice then goto %08X\n", ip, ip+offset );
			}
            break;
		case 0x05: // JNE.
			{
				SHORT offset = READ_S2(ip);
				DbgPrint( "JNE - POP 1 - false then %08X\n", ip + offset );
			}
			break;
		case 0x06: // JMP.
			{
				SHORT offset = READ_S2(ip);
				DbgPrint( "JMP - jump to %08X\n", ip + offset );
			}
			break;
		case 0x07: // CMPS.
			{
				int cnt = READ_U2(ip); // number of strings to compare
				SHORT offset = READ_S2(ip);
				DbgPrint( "CMPS - compare %d strings in the stack - if no match then %08X\n", cnt, offset );
			}
			break;
		case 0x09: // ADD.
			{
				DbgPrint( "ADD - pop two values and push the addition of them\n" );
			}
			break;
		case 0x0A: // SUB.
			{
				DbgPrint( "SUB - pop two values and push the subtraction of them\n" );
			}
			break;
		case 0x0B: // DIV.
			{
				DbgPrint( "DIB - pop two values and push the division of them\n" );
			}
			break;
		case 0x0C: // MUL.
			{
				DbgPrint( "MUL - pop two values and push the multiplication of them\n" );
			}
			break;
		case 0x0D: // MOD.
			{
				DbgPrint( "MOD - pop two values and push the module of them\n" );
			}
			break;
		case 0x0E: // AND.
			{
				DbgPrint( "AND - pop two values and push the logical AND of them\n" );
			}
			break;
		case 0x0F: // OR.
			{
				DbgPrint( "OR - pop two values and push the logical OR of them\n" );
			}
			break;
		case 0x10: // NOT.
			{
				DbgPrint( "NOT - pop one value and push the NOT of it\n" );
			}
			break;
		case 0x12: // POP into a variable.
			{
				SHORT index = READ_S2(ip);
				ASSERT( index >= 0 && index < m_nNumLocals );
				DbgPrint( "POP into a variable - local %d\n", index );
			}
			break;
		case 0x13: // PUSH true.
			{
				DbgPrint( "PUSH TRUE\n" );
			}
			break;
		case 0x14: // PUSH false.
			{
				DbgPrint( "PUSH FALSE\n" );
			}
			break;
		case 0x16: // CMPGT.
			{
				DbgPrint( "CMPGT - pop two values and push the comparison of them\n" );
			}
			break;
		case 0x17: // CMPL.
			{
				DbgPrint( "CMPL - pop two values and push the comparison of them\n" );
			}
			break;
		case 0x18: // CMPGE.
			{
				DbgPrint( "CMPGE - pop two values and push the comparison of them\n" );
			}
			break;
		case 0x19: // CMPLE.
			{
				DbgPrint( "CMPLE - pop two values and push the comparison of them\n" );
			}
            break;
		case 0x1A: // CMPNE.
			{
				DbgPrint( "CMPNE - pop two values and push the comparison of them\n" );
			}
			break;
		case 0x1C: // ADDSI.
			{
				WORD offset = READ_U2(ip);
				ASSERT( offset < m_nDataLen );
				DbgPrint( "APPEND STRING %d '%s'\n", offset, m_pDataSeg + offset );
                break;
			}
			break;
		case 0x1D: // PUSHS.
			{
				WORD offset = READ_U2(ip);
				ASSERT( offset < m_nDataLen );
                DbgPrint( "PUSH STRING %d '%s'\n", offset, m_pDataSeg + offset );
			}
			break;
		case 0x1E: // ARRC.
			{
				// Get # values to pop into array.
				int num = READ_U2(ip);
				DbgPrint( "GET %d values from the stack to form an array, then push the array\n", num );
			}
			break;
		case 0x1F: // PUSHI.
			{ // Might be negative.
				SHORT ival = READ_S2(ip);
				DbgPrint( "PUSHI %d\n", ival );
			}
			break;
		case 0x21: // PUSH.
			{
				SHORT index = READ_S2(ip);
				ASSERT( index >= 0 && index < m_nNumLocals );
				DbgPrint( "PUSH a local %d\n", index );
			}
			break;
		case 0x22: // CMPEQ.
			{
				DbgPrint( "CMPEQ - POP 2 - PUSH 1\n" );
			}
			break;
		case 0x24: // CALL.
			{
				SHORT offset = READ_S2(ip);
				ASSERT( offset >= 0 && offset < m_nNumExterns );

				PBYTE tempptr = m_pExterns + offset * sizeof(WORD);
				WORD funcid = READ_U2(tempptr);

				DbgPrint( "CALL FUNCTION %d\n", funcid );
			}
			break;
		case 0x25: // RET. (End of procedure reached)
			{
				DbgPrint( "END OF PRECUDRE\n" );
			}
			break;
		case 0x26: // AIDX.
			{
				SHORT offset = READ_S2(ip);
				ASSERT( offset >= 0 && offset < m_nNumLocals );

				DbgPrint( "0x26 - pop a index (1 based) to refer to locals[%d], then push the local\n", offset );
			}
			break;
		case 0x2C: // RET. (Return from procedure)
			{
				DbgPrint( "RETURN FROM PROCEDURE\n" );
			}
			break;
		case 0x2D: // RET. (Return from function)
			{
				DbgPrint( "RETURN FROM FUNCTION\n" );
			}
			break;
		case 0x2E: // INITLOOP (1st byte of loop)
			{
				int nextopcode = *ip;
				ASSERT( nextopcode == 0x02 );
                DbgPrint( "INITLOOP\n" );
			}
			break;
		case 0x2F: // ADDSV.
			{
				SHORT index = READ_S2(ip);
				ASSERT( index >= 0 && index < m_nNumLocals );
				DbgPrint( "APPEND a string or integer\n" );
			}
			break;
		case 0x30: // IN.  Is a val. in an array?
			{
				DbgPrint( "pop an array and pop a value then push if the value in the array\n" );
			}
			break;
		case 0x31: // Unknown.
			{
				ASSERT(FALSE);
			}
			break;
		case 0x32: // RET. (End of function reached)
			{
				DbgPrint( "END OF FUNCTION\n" );
			}
			break;
		case 0x33: // SAY.
			{
				DbgPrint( "SAY\n" );
			}
			break;
		case 0x38: // CALLIS.
			{
				WORD nId = READ_S2(ip);
				BYTE sval = READ_U1(ip); // # of parameters.
				DbgPrint( "CALL INTRINSIC %02Xh with %d parameters, then push the result\n", nId, sval );
			}
			break;
		case 0x39: // CALLI.
			{
				WORD intrinsicID = READ_U2(ip);
				WORD params = READ_U1(ip); // # of parameters.
				DbgPrint( "CALL INTRINSIC %02Xh with %d parameters without push the result\n", intrinsicID, params );

			}
			break;
		case 0x3E: // PUSH ITEMREF.
			{
				DbgPrint( "PUSH ITEMREF\n" );
			}
			break;
		case 0x3F: // ABRT.
			{
				DbgPrint( "ABORT FUNCTION\n" );
			}
			break;
		case 0x40: // end conversation
			{
				DbgPrint( "END OF CONVERSION\n" );
			}
			break;
		case 0x42: // PUSHF.
			{
				SHORT offset = READ_S2(ip);
				ASSERT( offset >= 0 && offset < 1024 );
				DbgPrint( "PUSH a flag\n" );
			}
			break;
		case 0x43: // POPF.
			{
				SHORT offset = READ_S2(ip);
				ASSERT( offset >= 0 && offset < 1024 );
				DbgPrint( "POP a flag\n" );
			}
			break;
		case 0x44: // PUSHB.
			{
				BYTE b = READ_U1(ip);
				DbgPrint( "PUSH a byte\n" );
			}
			break;
		case 0x46: // Set array element.
			{
				// Get # of local array.
				SHORT offset = READ_S2(ip);
				ASSERT( offset >= 0 && offset < m_nNumLocals );
				DbgPrint( "SET ARRAY ELEMENT\n" );
			}
			break;
		case 0x47: // CALLE.  Stack has caller_item.
			{
				DbgPrint( "pop a value, get item by it, push it again, call function\n" );
				SHORT offset = READ_S2(ip);
			}
			break;
		case 0x48: // PUSH EVENTID.
			{
				DbgPrint( "PUSH EVENT_ID,(1)\n" );
			}
			break;
		case 0x4A: // ARRA.
			{
				DbgPrint( "pop 2 values, one is value, the other is an array, push concat?\n" );
			}
			break;
		case 0x4B: // POP EVENTID.
			{
				DbgPrint( "POP EVENT_ID\n" );
			}
			break;
		case 0x4C: // debugging opcode from spanish SI (line number)
			{
				ASSERT(FALSE);
			}
			break;
		case 0x4D: // debugging opcode from spanish SI (function init)
			{
				ASSERT(FALSE);
			}
			break;
		case 0x50: // PUSH static.
			{
				SHORT offset = READ_S2(ip);
                DbgPrint( "PUSH statics\n" );
			}
			break;
		case 0x51: // POP static.
			{
				SHORT offset = READ_S2(ip);
				DbgPrint( "POP statics\n" );
			}
			break;
		case 0x52: // CALLO (call original).
			{
				DbgPrint( "CALLO\n" );
                SHORT offset = READ_S2(ip);
			}
			break;
		default:
			ASSERT(FALSE);
			break;
		}
	}
}

//
// class CConversation
//
CConversation::CConversation()
{
	m_bShowAnswers = false;

	m_bFaceSlots[0] = false;
	m_bFaceSlots[1] = false;
}

CConversation::~CConversation()
{
}

void CConversation::ShowNpcFace( int type, int frame )
{
	for ( int i = 0; i < 2; i++ ) {
		if ( m_bFaceSlots[i] && m_sidFaces[i].type == type ) {
			m_sidFaces[i].frame = frame;
			return;
		}
	}

	for ( int i = 0; i < 2; i++ ) {
		if ( !m_bFaceSlots[i] ) {
            m_sidFaces[i].type = type;
			m_sidFaces[i].frame = frame;
			m_bFaceSlots[i] = true;
			return;
		}
	}
	ASSERT(FALSE);
	DbgPrint( "@@@No slot for the new face %d\n", type );
}

void CConversation::RemoveNpcFace( int type )
{
	for ( int i = 0; i < 2; i++ ) {
		if ( m_bFaceSlots[i] && m_sidFaces[i].type == type ) {
			m_bFaceSlots[i] = false;
			return;
		}
	}
	DbgPrint( "@@@Remove non-existed face %d\n", type );
}

void CConversation::AddAnswers( CUsecodeValue* pValue )
{
	for ( int i = 0; i < pValue->Count(); i++ ) {
		string ans = pValue->Element(i)->String();
		// if it is already there, no need to add a new one
		vector<string>::iterator itrFound = find( m_AnswerChoices.begin(), m_AnswerChoices.end(), ans );
		if ( itrFound != m_AnswerChoices.end() ) {
			continue;
		}

		m_AnswerChoices.push_back( ans );
		DbgPrint( "%s, ", m_AnswerChoices.back().c_str() );
	}
}

void CConversation::RemoveAnswer( const string& ans )
{
	vector<string>::iterator itrFound = find( m_AnswerChoices.begin(), m_AnswerChoices.end(), ans );

	if ( itrFound != m_AnswerChoices.end() ) {
		m_AnswerChoices.erase(itrFound);
	}
}

void CConversation::PushAnswers()
{
	m_AnswerChoicesStack.push( m_AnswerChoices );
	m_AnswerChoices.resize(0);
}

void CConversation::PopAnswers()
{
	m_AnswerChoices = m_AnswerChoicesStack.top();
	m_AnswerChoicesStack.pop();
}

void CConversation::ClearAnswers()
{
	m_AnswerChoices.resize(0);
}

void CConversation::AppendMessage( const char* msg )
{
	// if there are 2 NPC faces, append the msg to m_strText2
	if ( m_bFaceSlots[1] )
		m_strText2 += msg;
	else
		m_strText += msg;
}

bool CConversation::NeedUserChoice()
{
	if ( m_AnswerChoices.size() == 0 )
		return false;

	// by the way, calculate the rectangle of the choices
	// the default of the area is preset to (w,h) = (320,240) and the center is at the center of the world view
	m_rcChoices.resize( m_AnswerChoices.size() );
	vector<RECT>::iterator i = m_rcChoices.begin();

	int w_circle = Font(0).Width( 0x7F );
	int w_space  = 10;

	int x = AVATAR_TEXT_POSX;
	int y = AVATAR_TEXT_POSY;
	for ( int i = 0; i < (int)m_AnswerChoices.size(); i++ ) {
		int w = w_circle;
		w += Font(0).GetTextExtent( m_AnswerChoices[i].c_str(), (int)m_AnswerChoices[i].size() );
		if ( x + w >= 276 ) {
			x = AVATAR_TEXT_POSX;
			y += TEXT_VERT;
		}

		RECT* p = &m_rcChoices[i];
		p->left		= x;
		p->top		= y - Font(0).BaseLine();
		p->right	= p->left + w;
		p->bottom	= p->top +  Font(0).Height();

		x = p->right + w_space; // space
	}

	m_bShowAnswers = true; // show answers

	return true;
}

const char* CConversation::HasChoice() const
{
	return m_strUserChoice.c_str();
}

void CConversation::Paint( ImageBuffer* pib, const RECT* prcClip, int left, int top ) const
{
	int w_circle = Font(0).Width( 0x7F );
	int w_space  = Font(0).Width( 0x20 );

	int x = TEXT_POSX1, y = TEXT_POSY1 ;
	const char* p = m_strText.c_str();

	// show the first NPC's face and texts
	if ( m_bFaceSlots[0] ) {
        const CShapeFrame& face = FacesVga().ShapeFrame( m_sidFaces[0].type, m_sidFaces[0].frame );
		face.Draw( left+FACE_POSX1, top+FACE_POSY1, pib, prcClip );
	}

	for ( int i = 0; i < (int)m_strDisplayTexts.size(); i++ ) {
		Font(0).Paint( pib, prcClip, left+x, top+y, m_strDisplayTexts[i].c_str(), (int)m_strDisplayTexts[i].size() );
		y += TEXT_VERT;
	}

	if ( m_bFaceSlots[1] ) {
		// show the second NPC's face and texts if existed
		const CShapeFrame& face2 = FacesVga().ShapeFrame( m_sidFaces[1].type, m_sidFaces[1].frame );
		face2.Draw( left+FACE_POSX2, top+FACE_POSY2, pib, prcClip );

		x = TEXT_POSX2, y = TEXT_POSY2;
		for ( int i = 0; i < (int)m_strDisplayTexts2.size(); i++ ) {
			Font(0).Paint( pib, prcClip, left+x, top+y, m_strDisplayTexts2[i].c_str(), (int)m_strDisplayTexts2[i].size() );
			y += TEXT_VERT;
		}
	}

	if ( !m_bShowAnswers )
		return;

	// show the avatar's choices
	const CShapeFrame& avatar_face = FacesVga().ShapeFrame( 0, 1-Avatar()->Attrs().sex );
	avatar_face.Draw( left+AVATAR_FACE_POSX, top+AVATAR_FACE_POSY, pib, prcClip );

	for ( int i = 0; i < (int)m_rcChoices.size(); i++ ) {
		const RECT&   rc   = m_rcChoices[i];
		const string& text = m_AnswerChoices[i];

		x = left+rc.left;
		y = top+rc.top + Font(0).BaseLine();

		Font(0).Paint( pib, prcClip, x, y, "\x7F", 1 );
		x += w_circle;
		Font(0).Paint( pib, prcClip, x, y, m_AnswerChoices[i].c_str(), (int)m_AnswerChoices[i].size() );
	}
}

bool CConversation::UpdateDisplayTexts( string& text, vector<string>& display )
{
	// here, put texts to "display" line by line according to MAX_TEXTS or last punctuation
	//
	display.resize(0);

	int w_space	= Font(0).Width(0x20);
	int	x		= TEXT_POSX1; // TEXT_POSX1 == TEXT_POSX2
	int	pos		= (int)text.find_first_not_of( " \t" );

	string tmp;
	int nLastPunctuationPos = -1;
	int nLastPunctuationLine = -1;
	while ( pos < (int)text.size() && pos != string::npos ) {
		// handle a word
		int n1 = (int)text.find_first_of( " \t", pos );
		if ( n1 == string::npos ) {
			n1 = (int)text.size();
		}

		int w = Font(0).GetTextExtent( &text[pos], n1-pos );
		if ( x + w >= 278 ) {
			x = TEXT_POSX1;

			// check the punctuation
			int nPunctuation = (int)tmp.find_last_of( ".,?!" );
			if ( nPunctuation != string::npos ) {
				nLastPunctuationPos = nPunctuation;
				nLastPunctuationLine = (int)display.size();
			}

			display.push_back(tmp);
			tmp.resize(0);
			if ( display.size() >= MAX_TEXTS ) {
				text = text.substr(pos);
				if ( nLastPunctuationPos >= 0 ) {
					// push back texts to m_strText
					// retrieve the text after nLastPunctuationPos to tmp
					tmp = display[nLastPunctuationLine].substr(nLastPunctuationPos+1);
					// truncate m_strDisplayTexts[nLastPunctuationLine]
					display[nLastPunctuationLine] = display[nLastPunctuationLine].substr( 0, nLastPunctuationPos+1 );
					// append all texts from [nLastPunctuationLine+1,MAX_TEXTS) in m_strDisplayTexts
					for ( int l = nLastPunctuationLine+1; l < MAX_TEXTS; l++ ) {
						tmp += display[l];
					}
					// clear texts from [nLastPunctuationLine+1,MAX_TEXTS) in m_strDisplayTexts
					display.erase( display.begin() + nLastPunctuationLine + 1, display.end() );
					// reconstruct m_strText
					text = tmp + text;
					tmp.resize(0);
				}
				return true;
			}
		}

		// handle spaces
		int n2 = (int)text.find_first_not_of( " \t", n1 );
		if ( n2 == string::npos ) {
			n2 = (int)text.size();
		}

		for ( int n3 = n1; n3 < n2; n3++ ) {
			// replace '\t' to ' '
			text[n3] = ' ';
		}

		x += w + (n2-n1) * w_space;
		tmp += text.substr( pos, n2 - pos );
		pos = n2;
	}

	text.resize(0);
	if ( tmp.size() > 0 ) {
		display.push_back(tmp);
	}

	return display.size() > 0;
}

bool CConversation::UpdateDisplayTexts()
{
	// check if there is the second NPC talking
	if ( m_strText2.size() > 0 ) {
		if ( UpdateDisplayTexts( m_strText2, m_strDisplayTexts2 ) )
			return true;
	}

	// otherwise, check the first NPC talking
	if ( m_strText.size() > 0 ) {
		return UpdateDisplayTexts( m_strText, m_strDisplayTexts );
	}

	return false;
}

void CConversation::Continue( int x, int y )
{
	// when execute code 0x04 - start conversation, show answers
	// and wait for an input
	if ( m_bShowAnswers ) {
        for ( int i = 0; i < (int)m_rcChoices.size(); i++ ) {
			RECT& rc = m_rcChoices[i];
			if ( x >= rc.left && x < rc.right && y >= rc.top && y < rc.bottom )
			{
				m_strText.clear();
				m_strUserChoice = m_AnswerChoices[i];
				m_bShowAnswers = false;
				Usecode().ContinueConversation(this);
				break;
			}
		}
	}
	// otherwise, the code 0x33(say) is excuted, show texts until finished.
	else {
		if ( !UpdateDisplayTexts() ) // no more texts should be update
			Usecode().ContinueConversation(this);
	}
}


