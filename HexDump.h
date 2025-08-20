#pragma once

#define HDF_HEADER	0x0001
#define HDF_ADDRESS	0x0002
#define HDF_ASCII	0x0004

#define HDF_ALL		0x0007

inline void HexDump( unsigned char* pAddress, unsigned long nLength, DWORD dwFlags = HDF_ALL )
{
	const ITEMS_PER_LINE = 16;

	TCHAR buf[1024];
	TCHAR* p;

	if ( dwFlags & HDF_HEADER ) {
		OutputDebugString( _T("ADDRESS  00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F 0123456789ABCDEF\r\n") );
		OutputDebugString( _T("-------------------------------------------------------------------------\r\n") );
	}
	while ( nLength > 0 ) {
		if ( dwFlags & HDF_ADDRESS ) {
			wsprintf( buf, _T("%08X "), pAddress );
			OutputDebugString(buf);
		}

		p = buf;
		for ( unsigned i = 0; i < ITEMS_PER_LINE && i < nLength; i++ ) {
			int nChrs = wsprintf( p, _T("%02X "), pAddress[i] );
			p += nChrs;
		}
		OutputDebugString(buf);

		for ( ; i < ITEMS_PER_LINE; i++ ) {
			OutputDebugString(_T("   "));
		}

		if ( dwFlags & HDF_ASCII ) {
            p = buf;
			for ( i = 0; i < ITEMS_PER_LINE && i < nLength; i++ ) {
				if ( pAddress[i] < 32 || pAddress[i] > 127 ) {
					*p++ = _T('.');
					*p = 0;
				}
				else {
					int nChrs = wsprintf( p, _T("%c"), pAddress[i] );
					p += nChrs;
				}
			}
			OutputDebugString(buf);
		}

		OutputDebugString(_T("\r\n"));

		if ( nLength < ITEMS_PER_LINE )
			break;

		nLength -= ITEMS_PER_LINE;
		pAddress += ITEMS_PER_LINE;
	}

}
