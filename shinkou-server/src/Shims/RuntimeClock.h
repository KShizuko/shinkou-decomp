#ifndef	RUNTIMECLOCK_H
#define RUNTIMECLOCK_H

#include <time.h>

clock_t				RuntimeClockFrom(unsigned __int64 nNow, unsigned __int64 nStart);
unsigned __int64	RuntimeClockStart();

#endif
