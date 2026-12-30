#ifndef _MYSTRING_H

#define EN_RES

#ifdef CN_RES
	#include "cn_ddres.h"
#elif defined EN_RES
	#include "cn_ddres.h"
	#include "En_DDRes_Undef.h"
	#include "en_ddres.h"
	#include "En_DDRes_Rest.h"
#endif

#endif
