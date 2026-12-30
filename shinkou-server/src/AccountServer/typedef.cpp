#include "AllHeads.h"
#include "typedef.h"

#define	GETINTROUND(x,y,z)	x = ini.GetInt(#x);\
	if(x < (y))\
		x = (y);\
	else if(x > (z))\
		x = (z);\
	LOGMSG("config.ini->" #x " = %d", x);

#define	GETINTERROR(x,y,z)	x = ini.GetInt(#x);\
	if(x < (y) || x > (z))\
	{\
		LOGERROR("illegal " #x " in config.ini");\
		return false;\
	}\
	LOGMSG("config.ini->" #x " = %d", x);

#define	GETSTRING(x,y)	if(!ini.GetString(#x, x))\
	{\
		LOGERROR("illegal " #x " in config.ini");\
		return false;\
	}\
	if(y && x[0] == 0)\
	{\
		LOGERROR(#x "can't be NULL in config.ini");\
		return false;\
	}\
	LOGMSG("config.ini->" #x " = \"%s\"", x);

char	SERVERKEY[INIWORDSIZE];
int		LOGINLOOPDELAY;
int		POINTLOOPDELAY;
int		REBUILDLISTENDELAYSEC;
int		LOGINLISTENPORT;
int		POINTLISTENPORT;
int		POINTSOCKETSNDBUF;
int		MAXBANIPS;
int		BANERRORS;
int		BANERRORSECS;
int		BANSECS;
int		ONLINETABLESIZE;
int		HEARTBEATINTERVALSECS;
int		HEARTBEATKICKSECS;
int		ONLINEHEARTBEATSECS;
int		POINTFEEINTERVALSECS;
int		ENABLELOGINDELAY;
int		OUTPUTONLINESECS;
int		REJOINTIMEWAITSECS;
int		COUNTFILESECS;
int		SERVER_BUSY_DELAY_SECS;
int		SERVER_FULL_DELAY_SECS;
int		MAX_GM_ID;
int		STAT_SERIAL;
char	SERVER_TITLE[INIWORDSIZE];

char	DBHOSTNAME[INIWORDSIZE];
char	DATABASENAME[INIWORDSIZE];
char	LISTENADDRESS[INIWORDSIZE];

bool GetConfig()
{
	{
		CIniFile	ini("config.ini", "System");
		GETSTRING(SERVERKEY, true);
		GETINTROUND(LOGINLOOPDELAY,			10, 5000);
		GETINTROUND(POINTLOOPDELAY,			0, 500);
		GETINTROUND(REBUILDLISTENDELAYSEC,	0, 60);
		GETSTRING(LISTENADDRESS, true);
		GETINTERROR(LOGINLISTENPORT,		1024, 32767);
		GETINTERROR(POINTLISTENPORT,		1024, 32767);
		GETINTROUND(POINTSOCKETSNDBUF,		0, 1048576);
		GETINTROUND(MAXBANIPS,				1, 1000);
		GETINTROUND(BANERRORS,				1, 100);
		GETINTROUND(BANERRORSECS,			0, 86400);
		GETINTROUND(BANSECS,				0, 86400);
		GETINTROUND(ONLINETABLESIZE,		1000, 1000000);
		GETINTROUND(HEARTBEATINTERVALSECS,	10, 86400);
		GETINTROUND(HEARTBEATKICKSECS,		HEARTBEATINTERVALSECS, 86400);
		GETINTROUND(POINTFEEINTERVALSECS,	20, 86400);
		GETINTROUND(ONLINEHEARTBEATSECS,	POINTFEEINTERVALSECS*2, 86400);
		GETINTROUND(ENABLELOGINDELAY,		0, 86400);
		if(ENABLELOGINDELAY <= POINTFEEINTERVALSECS)
			LOGWARNING("Login delay ENABLELOGINDELAY must exceed point interval POINTFEEINTERVALSECS, or the online table cannot sync.");
		GETINTROUND(OUTPUTONLINESECS,		1, 86400);
		GETINTROUND(REJOINTIMEWAITSECS,		0, 3600);
		GETINTROUND(COUNTFILESECS,			1, 86400);
		GETINTROUND(SERVER_BUSY_DELAY_SECS,	0, 86400);
		GETINTROUND(SERVER_FULL_DELAY_SECS,	0, 86400);
		GETINTROUND(MAX_GM_ID,	0, 1000000);
		GETINTROUND(STAT_SERIAL,	0, 1);
		ini.GetString("SERVER_TITLE", SERVER_TITLE);

		ini.SetSection("Database");
		GETSTRING(DBHOSTNAME, true);
		GETSTRING(DATABASENAME, true);
		
	}

	return true;
}

bool	GetServerAccount()
{
	CIniFile	ini("Account.ini", "Account");

	for(int i = 1; i < MAXGAMESERVERS; i++)
	{
		char bufName[250];
		char bufString[SERVERNAMESIZE];
		sprintf(bufName, "Account%d", i);
		ini.SetSection(bufName);

		ini.GetString("SERVERNAME", bufString);
#ifdef	DUMP
		LOGSERVER("Account.ini -> SERVERNAME = \"%s\"", bufString);
#endif
		strcpy(g_aServerAccount[i].m_szServerName, bufString);

		ini.GetString("LOGINNAME", bufString);
#ifdef	DUMP
		LOGSERVER("Account.ini -> LOGINNAME = \"%s\"", bufString);
#endif
		strcpy(g_aServerAccount[i].m_szLoginName, bufString);

		ini.GetString("PASSWORD", bufString);
#ifdef	DUMP
		LOGSERVER("Account.ini -> PASSWORD = \"%s\"", bufString);
#endif
		strcpy(g_aServerAccount[i].m_szPassword, bufString);

		if(g_aServerAccount[i].m_szServerName[0] == 0 || g_aServerAccount[i].m_szLoginName[0] == 0)
			break;
		if(strlen(g_aServerAccount[i].m_szServerName) >= SERVERNAMESIZE
							|| strlen(g_aServerAccount[i].m_szLoginName) >= SERVERNAMESIZE
							|| strlen(g_aServerAccount[i].m_szPassword) >= SERVERNAMESIZE)
			break;
	}

	g_nServerAccount = i;
	LOGMSG("Read [%d] game server accounts", g_nServerAccount - 1);
	PrintText("Read %d accounts", g_nServerAccount - 1);

	sprintf(g_szCountHeadLine, "Time                | %12s", "     Total");
	for( i = 1; i < g_nServerAccount; i++)
	{
		char	buf[1024];
		sprintf(buf, " | %12s", g_aServerAccount[i].m_szServerName);
		strcat(g_szCountHeadLine, buf);
	}
	strcat(g_szCountHeadLine, "\n");

	return true;
}
