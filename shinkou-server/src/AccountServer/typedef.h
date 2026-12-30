#ifndef _TYPEDEF_H
#define _TYPEDEF_H

#include "Define.h"

#define	ENCRYPT
#define	SERVERNAME			"Era of Faith Account Server"
#define	INDEXOPTIMIZE
#define	RC5ENCRYPT

#define	ACCOUNTVERSION		(0xC200+19)

const unsigned char RC5PASSWORD_KEY[16] = {	0x3C, 0xDC, 0xFE, 0xE8, 0xC4, 0x54, 0xD6, 0x7E, 
											0x16, 0xA6, 0xF8, 0x1A, 0xE8, 0xD0, 0x38, 0xBE };

#define POINT_KEY1				0x92502490
#define POINT_KEY2				0xc03310fc
#define ACCOUNT_KEY1			0xa61fce5e
#define ACCOUNT_KEY2			0x443ffc04

#define	ONLINEFILE			"Online.txt"
#define LOGFILE				"AccountServer"
#ifdef	ENCRYPT
	#define	SERVERTITLE			SERVERNAME "(x)"
#else
	#define	SERVERTITLE			SERVERNAME
#endif
#define IPSTRSIZE		16
#define RECVREPEATTIMES		3
#define MAXGAMESERVERS		100
#define	MAXCONNECTS			(FD_SETSIZE - MAXGAMESERVERS - 10)
#define SERVERNAMESIZE		1024
extern	char	SERVERKEY[];
extern	int		LOGINLOOPDELAY;
extern	int		POINTLOOPDELAY;
extern	int		REBUILDLISTENDELAYSEC;
extern	int		LOGINLISTENPORT;
extern	int		POINTLISTENPORT;
extern	int		POINTSOCKETSNDBUF;
extern	int		MAXBANIPS;
extern	int		BANERRORS;
extern	int		BANERRORSECS;
extern	int		BANSECS;
extern	int		ONLINETABLESIZE;
extern	int		HEARTBEATINTERVALSECS;
extern	int		HEARTBEATKICKSECS;
extern	int		ONLINEHEARTBEATSECS;
extern	int		POINTFEEINTERVALSECS;
extern	int		ENABLELOGINDELAY;
extern	int		OUTPUTONLINESECS;
extern	int		REJOINTIMEWAITSECS;
extern	int		COUNTFILESECS;
extern	int		SERVER_BUSY_DELAY_SECS;
extern	int		SERVER_FULL_DELAY_SECS;
extern	int		MAX_GM_ID;
extern	int		STAT_SERIAL;
extern	char	SERVER_TITLE[];

extern	char	DBHOSTNAME[];
extern	char	DATABASENAME[];
extern	char	LISTENADDRESS[];

bool	GetConfig();
bool	GetServerAccount();

#undef	ASSERT
#define	ASSERT(x)	{if(!(x)) LOGERROR("ASSERT(" #x ") in %d line of %s", __LINE__, __FILE__); }
#define LOCKTHREAD		CSingleLock xLock(&m_xCtrl, true); ASSERT(xLock.IsLocked());

#endif
