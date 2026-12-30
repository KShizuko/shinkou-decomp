#include <windows.h>
#include <time.h>
#include "RuntimeClock.h"

#pragma warning(disable:4073)
#pragma init_seg(lib)

static unsigned __int64	RuntimeClockNow()
{
	LARGE_INTEGER	nCount, nFrequency;
	::QueryPerformanceCounter(&nCount);
	::QueryPerformanceFrequency(&nFrequency);
	return (unsigned __int64)(nCount.QuadPart / nFrequency.QuadPart * 10000000 + nCount.QuadPart % nFrequency.QuadPart * 10000000 / nFrequency.QuadPart);
}

static unsigned __int64	s_nRuntimeClockStart = RuntimeClockNow();

clock_t	RuntimeClockFrom(unsigned __int64 nNow, unsigned __int64 nStart)
{
	return (clock_t)((nNow - nStart) / 10000);
}

unsigned __int64	RuntimeClockStart()
{
	return s_nRuntimeClockStart;
}

extern "C" clock_t __cdecl clock(void)
{
	return RuntimeClockFrom(RuntimeClockNow(), s_nRuntimeClockStart);
}
