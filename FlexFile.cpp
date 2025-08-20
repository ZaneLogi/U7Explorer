#include "StdAfx.h"
#include "flexfile.h"

CFlexFile::CFlexFile(void)
{
}

CFlexFile::~CFlexFile(void)
{
	Clear();
}

void CFlexFile::Clear()
{
	std::vector< std::pair< PBYTE, DWORD > >::iterator i = m_Objs.begin();
	while ( i != m_Objs.end() )
	{
		if ( i->first != NULL && i->second > 0 )
		{
			delete i->first;
		}
		++i;
	}
	m_Objs.clear();
}

bool CFlexFile::Open( const char* pszFileName )
{
	m_strFileName = pszFileName;

	std::ifstream ifs( pszFileName, std::ios_base::in | std::ios_base::binary );

	if ( !ifs.is_open() )
		return false;

	ifs.seekg( 0, std::ios_base::end );
	DWORD dwSize = ifs.tellg();
	ifs.seekg( 0, std::ios_base::beg );
	
	return Open( ifs, dwSize );
}

bool CFlexFile::Open( std::istream& is, DWORD dwSize )
{
	Clear();

	// Read File Header
    HEADER header;

	if ( dwSize < sizeof(header) )
		return false;

	DWORD fbeg = is.tellg();
    is.read( (char*)&header, sizeof(header) );

	m_strTitle = header.title;

	// Read Object Data
	m_Objs.resize( header.count );
	for ( DWORD i = 0; i < header.count; i++ )
	{
		m_Objs[i].first = NULL;
		m_Objs[i].second = 0;

		// seek to the next reference
		is.seekg( fbeg + sizeof(HEADER) + i * sizeof(REFERENCE), std::ios_base::beg );

		// read in the reference
		REFERENCE ref;
		is.read( (char*)&ref, sizeof(ref) );

		if ( ref.offset + ref.size > dwSize ) // file error
		{
			return false;
		}
		else if ( ref.offset == 0 || ref.size == 0 ) // NULL object
		{
			m_Objs[i].first = NULL;
            m_Objs[i].second = 0;
		}
		else
		{
			BYTE* pBuf = new BYTE[ref.size];
			if ( pBuf == NULL )
				throw runtime_error("Out of memory!!! @CFlexFile::Open()");

			is.seekg( fbeg + ref.offset, std::ios_base::beg );
			is.read( (char*)pBuf, ref.size );

			m_Objs[i].first = pBuf;
			m_Objs[i].second = ref.size;
		}
	}

	return true;
}

bool CFlexFile::Save( const char* pszFileName, const char* pszTitle )
{
	std::ofstream ofs( pszFileName, std::ios_base::out | std::ios_base::binary | std::ios_base::trunc );

	if ( !ofs.is_open() )
		return false;

	return Save( ofs, pszTitle );
}

bool CFlexFile::Save( std::ostream& os, const char* pszTitle )
{
	// Write File Header
    HEADER header;
	memset( &header, 0, sizeof(header) );
	strncpy( header.title, pszTitle, sizeof(header.title) );
	header.magic1 = 0xFFFF1A00;
	header.count  = (DWORD)m_Objs.size();
	header.magic2 = 0x000000CC;

	DWORD fbeg = os.tellp();
	os.write( (char*)&header, sizeof(header) );

	DWORD dwCurFileSize = sizeof(header) + header.count * sizeof(REFERENCE);
	os.seekp( fbeg + dwCurFileSize, std::ios_base::beg );

	// Write Object Data
	for ( DWORD i = 0; i < header.count; i++ )
	{
		// seek to the next reference
		os.seekp( fbeg + sizeof(HEADER) + i * sizeof(REFERENCE), std::ios_base::beg );

		// write the reference
		if ( m_Objs[i].first == NULL || m_Objs[i].second == 0 ) { // NULL object
			REFERENCE ref = { 0, 0 };
			os.write( (char*)&ref, sizeof(ref) );
		}
        else
		{
			REFERENCE ref = { dwCurFileSize, m_Objs[i].second };
			os.write( (char*)&ref, sizeof(ref) );

			os.seekp( fbeg + ref.offset, std::ios_base::beg );
			os.write( (char*)m_Objs[i].first, ref.size );
			dwCurFileSize += ref.size;
		}
	}

	return true;
}

PBYTE CFlexFile::NewObject( DWORD size )
{
	PBYTE pBuf = new BYTE[size];
	if ( !pBuf )
		return NULL;

	m_Objs.push_back( std::make_pair(pBuf,size) );
	return pBuf;
}

bool CFlexFile::RemoveObject( DWORD index )
{
	if ( index >= m_Objs.size() )
		return false;

	if ( m_Objs[index].first != NULL && m_Objs[index].second > 0 )
		delete m_Objs[index].first;

	m_Objs.erase( m_Objs.begin() + index );

	return true;
}


