#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <crtdbg.h>
#include <ctype.h>
#include "shinkou_runtime.h"

static void __cdecl ShinkouInvalidParameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, uintptr_t)
{
	ULONG_PTR info[2] = { 0, 0 };
	::RaiseException(EXCEPTION_ACCESS_VIOLATION, 0, 2, info);
}

#ifdef _DEBUG
static int __cdecl ShinkouReportHook(int nType, wchar_t* pszMessage, int* pnReturn)
{
	if (nType == _CRT_ASSERT && pszMessage && wcsstr(pszMessage, L"\\crts\\ucrt\\"))
	{
		if (pnReturn)
			*pnReturn = 0;
		return TRUE;
	}
	return FALSE;
}
#endif

void ShinkouRuntimeInit()
{
	_set_invalid_parameter_handler(ShinkouInvalidParameter);
#ifdef _DEBUG
	static bool s_bHooked = false;
	if (!s_bHooked)
	{
		s_bHooked = true;
		_CrtSetReportHookW2(_CRT_RPTHOOK_INSTALL, ShinkouReportHook);
	}
#endif
}

int ShinkouAtoi(const char* psz)
{
	const unsigned char* p = (const unsigned char*)psz;
	while (isspace(*p))
		p++;
	int c = *p++;
	int sign = c;
	if (c == '-' || c == '+')
		c = *p++;
	unsigned int total = 0;
	while (c >= '0' && c <= '9')
	{
		total = 10 * total + (unsigned int)(c - '0');
		c = *p++;
	}
	return (sign == '-') ? (int)(0u - total) : (int)total;
}