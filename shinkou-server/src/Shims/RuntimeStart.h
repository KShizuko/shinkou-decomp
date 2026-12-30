#ifndef	RUNTIMESTART_H
#define RUNTIMESTART_H

#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

inline void __cdecl RuntimeInvalidParameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, uintptr_t)
{
	ULONG_PTR	args[2] = { 0, 0 };
	::RaiseException(EXCEPTION_ACCESS_VIOLATION, 0, 2, args);
}

inline void	RuntimeStart()
{
	_set_invalid_parameter_handler(RuntimeInvalidParameter);
	_set_printf_count_output(1);
	_set_SSE2_enable(0);
}

#endif
