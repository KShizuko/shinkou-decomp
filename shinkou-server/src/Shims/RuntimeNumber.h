#ifndef	RUNTIMENUMBER_H
#define RUNTIMENUMBER_H

#include <stdlib.h>

inline long	RuntimeAtol(const char* pszText)
{
	const unsigned char*	p = (const unsigned char*)pszText;
	while(*p == ' ' || (*p >= 9 && *p <= 13))
		p++;

	int		c		= *p++;
	int		nSign	= c;
	if(c == '-' || c == '+')
		c = *p++;

	unsigned long	nTotal = 0;
	while(c >= '0' && c <= '9')
	{
		nTotal = 10 * nTotal + (unsigned long)(c - '0');
		c = *p++;
	}

	return (nSign == '-') ? (long)(0UL - nTotal) : (long)nTotal;
}

inline int	RuntimeAtoi(const char* pszText)
{
	return (int)RuntimeAtol(pszText);
}

#define	atoi		RuntimeAtoi
#define	atol		RuntimeAtol

#endif
