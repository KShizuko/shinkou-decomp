#ifndef	TYPEDEF_H
#define	TYPEDEF_H

#include "define.h"

#define	BETA

#define	GAME_TITLE			"Era of Faith Game Server"

const int	THREADDELAY_MS			= 400;
const int	MAPGROUP_ONTIMER_MS		= 500;
const int	SOCKETKERNEL_ONTIMER_MS	= 1000;
const int	WORLDKERNEL_ONTIMER_MS	= 1000;
const int	TIMER_OFFSET_LIMIT		= 10;
const int	SOCKET_PROCESS_INTERVAL	= 40;
const int	CLOSETHREAD_MILLISECS	= 30000;

const int	TEXTWINDOW_SIZE		= 8;

#define		LOGFILE_DIR				"syslog"
#define		LOGFILE_FILENAME		"syslog\\SZ_SERVER"
#define		ONLINE_FILENAME			"Game server online.txt"

struct ST_CONFIG{
	int		MAPGROUP_SIZE;
};

extern ST_CONFIG	CONFIG;

#endif
