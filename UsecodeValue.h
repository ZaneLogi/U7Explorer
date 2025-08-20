#pragma once

#include <stack>
#include <list>
#include <vector>
using namespace std;

class CUsecodeValue;
typedef stack<CUsecodeValue*> UsecodeStack;

class CUsecodeValue
{
public:
	virtual ~CUsecodeValue() {}
	virtual void Delete() = 0;
	virtual CUsecodeValue* Clone() const = 0;

	virtual int ID() const = 0;

	virtual long           Integer() const    { ASSERT(FALSE); return 0; }
	virtual string         String()  const    { ASSERT(FALSE); return string(); }
	virtual void*          Pointer() const    { ASSERT(FALSE); return NULL; }
	virtual CUsecodeValue* Element(int index) { ASSERT(FALSE); return NULL; }
	virtual int            Count() const      { ASSERT(FALSE); return 0; }

	virtual CUsecodeValue& operator  = ( const CUsecodeValue& v ) { ASSERT(FALSE); return *this; }
	virtual CUsecodeValue& operator += ( const CUsecodeValue& v ) { ASSERT(FALSE); return *this; }
	virtual bool operator == ( const CUsecodeValue& v ) const     { ASSERT(FALSE); return false; }

	virtual string Info() const = 0;
};

template <class ClassType>
class CUsecodeValueAllocator : public CUsecodeValue
{
protected:
	static list<ClassType> sm_Instances;
	static list<ClassType*> sm_FreeInstances;

public:
	static void Alert() { ASSERT( sm_Instances.size() == sm_FreeInstances.size() ); }

	virtual void Delete()
	{
		sm_FreeInstances.push_back((ClassType*)this);
	}
};


#define DECLARE_INSTANCE(clsname,type,id,value) \
public: \
	static C##clsname* New(##type v = value) \
	{ \
		if ( sm_FreeInstances.size() > 0 ) { \
			C##clsname* p =  sm_FreeInstances.front(); \
			sm_FreeInstances.pop_front(); \
			p->m_Value = v; \
			return p; \
		} \
		else { \
			sm_Instances.push_back( C##clsname(v) ); \
			return &sm_Instances.back(); \
		} \
	} \
	virtual C##clsname* Clone() const \
	{ \
		return C##clsname::New(m_Value); \
	} \
	virtual int ID() const \
	{ \
		return id; \
	}


#define UVID_INTEGER 0
#define UVID_STRING  1
#define UVID_POINTER 2
#define UVID_ARRAY   3

//
// class CUsecodeInteger
//
class CUsecodeInteger : public CUsecodeValueAllocator<CUsecodeInteger>
{
	DECLARE_INSTANCE(UsecodeInteger,long,UVID_INTEGER,0)

private:
	long m_Value;
	CUsecodeInteger( long v = 0 ) { m_Value = v; }

public:
	virtual long Integer() const
	{
		return m_Value;
	}

	virtual string String() const
	{
		char tmp[16];
		ltoa( m_Value, tmp, 10 );
		return string(tmp);
	}

	virtual CUsecodeValue* Element(int index)
	{
		ASSERT( index == 0 );
        return this;
	}

	virtual int Count() const
	{
		return 1;
	}

	virtual CUsecodeValue& operator = ( const CUsecodeValue& v )
	{
		m_Value = v.Integer();
		return *this;
	}

	virtual CUsecodeValue& operator += ( const CUsecodeValue& v )
	{
		m_Value += v.Integer();
		return *this;
	}

	virtual bool operator == ( const CUsecodeValue& v ) const
	{
		return m_Value == v.Integer();
	}

	virtual string Info() const
	{
		string info(15,' '); // it seems the inside buffer of the string is 16 bytes
		while(1) {
            int n = _snprintf( &info[0], info.size(), "INT(%d)", m_Value );
			if ( n < 0 ) {
				info.resize( info.size() + 16 );
			}
			else {
				info[n] = 0;
				break;
			}
		}
		return info;
	}
};

//
// class CUsecodeString
//
class CUsecodeString : public CUsecodeValueAllocator<CUsecodeString>
{
	DECLARE_INSTANCE(UsecodeString,string,UVID_STRING,"")

private:
	string m_Value;
	CUsecodeString( string v = "" ) { m_Value = v; }

public:
	virtual long Integer() const
	{
		return atol(m_Value.c_str());
	}

	virtual string String() const
	{
		return m_Value;
	}

	virtual CUsecodeValue* Element(int index)
	{
		ASSERT( index == 0 );
        return this;
	}

	virtual int Count() const
	{
		return 1;
	}

	virtual CUsecodeValue& operator = ( const CUsecodeValue& v )
	{
		m_Value = v.String();
		return *this;
	}

	virtual CUsecodeValue& operator += ( const CUsecodeValue& v )
	{
		m_Value += v.String();
		return *this;
	}

	virtual bool operator == ( const CUsecodeValue& v ) const
	{
		return m_Value == v.String();
	}

	virtual string Info() const
	{
		string info(15,' '); // it seems the inside buffer of the string is 16 bytes
		while(1) {
			int n = _snprintf( &info[0], info.size(), "STR(%s)", m_Value.c_str() );
			if ( n < 0 ) {
				info.resize( info.size() * 2 );
			}
			else {
				info[n] = 0;
				break;
			}
		}
		return info;
	}
};

//
// class CUsecodePointer
//
class CUsecodePointer : public CUsecodeValueAllocator<CUsecodePointer>
{
	DECLARE_INSTANCE(UsecodePointer,void*,UVID_POINTER,0)

private:
	void* m_Value;
	CUsecodePointer( void* v = NULL ) { m_Value = v; }

public:
	virtual void* Pointer() const
	{
		return m_Value;
	}

	virtual CUsecodeValue* Element(int index)
	{
		ASSERT( index == 0 );
        return this;
	}

	virtual int Count() const
	{
		return 1;
	}

	virtual string Info() const
	{
		string info(15,' '); // it seems the inside buffer of the string is 16 bytes
		while(1) {
            int n = _snprintf( &info[0], info.size(), "PTR(%p)", m_Value );
			if ( n < 0 ) {
				info.resize( info.size() + 16 );
			}
			else {
				info[n] = 0;
				break;
			}
		}
		return info;
	}
};

//
// class CUsecodeArray
//
class CUsecodeArray : public CUsecodeValueAllocator<CUsecodeArray>
{
private:
	enum { MAX = 16 };

	CUsecodeValue* m_Value[MAX];
	int m_nCount;

	CUsecodeArray(int nCount) : m_nCount(nCount)
	{
		ASSERT(nCount<MAX);
		for ( int i = 0; i < MAX; i++ ) {
			m_Value[i] = NULL;
		}
	}

public:
	static CUsecodeArray* New(int nCount)
	{
		ASSERT( nCount < MAX );

		if ( sm_FreeInstances.size() > 0 ) {
			CUsecodeArray* p =  sm_FreeInstances.front();
			sm_FreeInstances.pop_front();
			p->m_nCount = nCount;
			for ( int i = 0; i < MAX; i++ ) {
				ASSERT(p->m_Value[i] == NULL);
				if ( p->m_Value[i] ) {
					p->m_Value[i]->Delete();
					p->m_Value[i] = NULL;
				}
			}
			return p;
		}
		else {
			sm_Instances.push_back( CUsecodeArray(nCount) );
			return &sm_Instances.back();
		}
	}

	virtual void Delete()
	{
		for ( int i = 0; i < MAX; i++ ) {
			if ( m_Value[i] != NULL ) {
				m_Value[i]->Delete();
				m_Value[i] = NULL;
			}
		}
		sm_FreeInstances.push_back(this);
	}

	virtual CUsecodeArray* Clone() const
	{
		CUsecodeArray* p = CUsecodeArray::New(m_nCount);
		for ( int i = 0; i < m_nCount; i++ ) {
			p->m_Value[i] = m_Value[i]->Clone();
		}
		return p;
	}

	virtual CUsecodeValue* Element(int index)
	{
		ASSERT( index < m_nCount && m_Value[index] != NULL );
		return m_Value[index];
	}

	virtual int Count() const
	{
		return m_nCount;
	}

	void Set( int index, CUsecodeValue* p )
	{
		ASSERT(index<MAX && m_Value[index] == NULL);
		m_Value[index] = p;
	}

	virtual int ID() const
	{
		return UVID_ARRAY;
	}

	virtual string Info() const
	{
		string info(15,' '); // it seems the inside buffer of the string is 16 bytes
		while(1) {
            int n = _snprintf( &info[0], info.size(), "ARY(%d)", m_nCount );
			if ( n < 0 ) {
				info.resize( info.size() + 16 );
			}
			else {
				info[n] = 0;
				break;
			}
		}
		return info;
	}
};