#pragma once

#include <fstream>
#include <vector>

class CFlexFile
{
#pragma pack(1)

	struct HEADER				// header  = title, magic1, count, magic2, d1..d9
	{
		char	title[80];		// title   = $50 characters (optionnal, filled with 00s)
		DWORD	magic1;			// magic1  = longint (seems to be always $FFFF1A00)
		DWORD	count;			// count   = longint (number of object in table, including empty objects)
		DWORD	magic2;			// magic2  = longint (seems to be always $000000CC)
		DWORD	d[9];			// d1..d9 = longints (often set to 0, but sometimes used, meaning?)
	};

	struct REFERENCE			// reference = offset, size
	{							// note: empty objects are referenced as null offset and null size
		DWORD	offset;			// offset    = longint (relative to the beginning of the file)
		DWORD	size;			// size      = longint
	};

#pragma pack()

	std::string m_strFileName;
	std::string m_strTitle;
	std::vector< std::pair< PBYTE, DWORD > > m_Objs;

public:
	CFlexFile(void);
	~CFlexFile(void);

	void Clear();

	bool Open( const char* pszFileName );
	bool Open( std::istream& is, DWORD dwSize );

	bool Save( const char* pszFileName, const char* pszTitle );
	bool Save( std::ostream& os, const char* pszTitle );

	PBYTE NewObject( DWORD size );
	bool  RemoveObject( DWORD index );

	DWORD ObjCount() { return (DWORD)m_Objs.size(); }
	DWORD ObjSize( DWORD index ) { return m_Objs[index].second; }
	PBYTE ObjData( DWORD index ) { return m_Objs[index].first; }
};
