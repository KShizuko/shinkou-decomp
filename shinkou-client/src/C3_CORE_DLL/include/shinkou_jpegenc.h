#pragma once

#include <windows.h>

BOOL Shinkou_JpegEncode24 ( const char *lpJpegName, DWORD dwWidth, DWORD dwHeight, const unsigned char *lpRows, BOOL bBgr, DWORD dwQuality );
