#ifndef	DBCOMPAT_H
#define DBCOMPAT_H

#include <string.h>
#include "mysql.h"

#define	DBCOMPAT_PORT	3306

inline bool	DbCompatConnectSettings(MYSQL* pMysql)
{
	if(!pMysql)
		return false;
	my_bool	bReconnect = 1;
	return mysql_options(pMysql, MYSQL_SET_CHARSET_NAME, "latin1") == 0
		&& mysql_options(pMysql, MYSQL_INIT_COMMAND, "SET sql_mode=''") == 0
		&& mysql_options(pMysql, MYSQL_OPT_RECONNECT, &bReconnect) == 0;
}

inline const char*	DbCompatName(const char* pszName)
{
	if(!pszName)
		return pszName;
	if(stricmp(pszName, "force") == 0)
		return "`force`";
	if(stricmp(pszName, "condition") == 0)
		return "`condition`";
	if(stricmp(pszName, "range") == 0)
		return "`range`";
	return pszName;
}

#endif
