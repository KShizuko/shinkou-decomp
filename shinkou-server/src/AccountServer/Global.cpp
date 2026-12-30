#include "AllHeads.h"

HANDLE	g_xDatabase;

long	s_nSocketCount = 0;
long	s_nLoginCount = 0;
long	s_nMaxServerTime = 0;
long	s_nAvgServerTime = 0;
long	s_nPointCount = 0;
long	s_nLoginAccept = 0;
long	s_nPointFee = 0;
long	s_nPointSum = 0;
long	s_nAllTimeSum = 0;
long	s_nDatabaseTimeSum = 0;

CCriticalSection	s_xCtrl;
char	s_bufText[4096] = "";
char	s_bufState[MAXGAMESERVERS] = "";
char	s_bufStateBackup[MAXGAMESERVERS] = "";
void	PrintText(const char * szFormat, ...)
{
	CSingleLock xLock(&s_xCtrl, true);
	ASSERT(xLock.IsLocked());

	va_list argptr;
	va_start( argptr, szFormat);

	char	buf[4096] = "";
	int		ret = vsprintf(buf, szFormat, argptr);
	ASSERT(ret < 4096-2);

	va_end( argptr );

	char *	pNew = strchr(s_bufText, '\n');
	if(pNew)
	{
		static int	nCount = 0;
		if(nCount < 11)
			nCount++;
		else
			strcpy(s_bufText, pNew+1);
	}

	strcat(s_bufText, "[");
	char szCurrTime[20];
	DateTime(szCurrTime, time(NULL));
	if(strlen(szCurrTime) >= 8)
		strcat(s_bufText, szCurrTime);
	strcat(s_bufText, ": ");
	strcat(s_bufText, buf);
	strcat(s_bufText, "]\r\n");
}

bool	LockedGetText(char * buf)
{
	CSingleLock xLock(&s_xCtrl, true);
	ASSERT(xLock.IsLocked());

	if(strlen(s_bufText))
	{
		strcpy(buf, s_bufText);
		return true;
	}
	else
	{
		return false;
	}
}

void	SetServerState(int nIndex, int nState)
{
	CSingleLock xLock(&s_xCtrl, true);
	ASSERT(xLock.IsLocked());

	if(nIndex >= 0 && nIndex < MAXGAMESERVERS)
		s_bufState[nIndex] = nState;

	if(nIndex >= 0 && nIndex < MAXGAMESERVERS && nState <= c_flagBaseMax)
		s_bufStateBackup[nIndex] = nState;
}

void	GetServerState(char * buf)
{
	CSingleLock xLock(&s_xCtrl, true);
	ASSERT(xLock.IsLocked());

	if(s_bufState[0] == 0)
	{
		memset(s_bufState, c_flagNone, MAXGAMESERVERS);
		memset(s_bufStateBackup, c_flagNone, MAXGAMESERVERS);
	}

	memcpy(buf, s_bufState, MAXGAMESERVERS);
	memcpy(s_bufState, s_bufStateBackup, MAXGAMESERVERS);
}

time_t		g_tStartServerTime = 0;

CPointThread *	g_pPointThread = NULL;
CLoginThread *	g_pLoginThread = NULL;
COnlineTable *	g_pOnlineTable = NULL;
CAccount		g_cDatabase;
bool			g_bEnableLogin = false;

CServerAccount	g_aServerAccount[MAXGAMESERVERS];
int				g_nServerAccount;
char			g_szCountHeadLine[4096];

DWORD	NewAuthenID(unsigned long nClientIP)
{
	srand(clock() * nClientIP);
	return (OBJID)((rand()+1) * (rand()+1));
}

bool	SafeCopy(char * pTarget, const char * pSource, int nBufLen)
{
	try{
		ASSERT(pTarget);
		if(pTarget)
		{
			pTarget[0] = 0;
			ASSERT(pSource);
			if(pSource)
			{
				if(nBufLen && strlen(pSource) >= nBufLen)
				{
					strncpy(pTarget, pSource, nBufLen-1);
					pTarget[nBufLen-1] = 0;
					return false;
				}
				else
				{
					strcpy(pTarget, pSource);
					return true;
				}
			}
		}
	}catch(...){
		LOGCATCH("SafeCopy(). invalid access.");
	}

	return false;
}

bool	FormatStr(char* pszBuf, int nBufLen)
{
	ASSERT(pszBuf);

	try{
		if(nBufLen)
			pszBuf[nBufLen-1] = 0;

		char* ptr = pszBuf + strlen(pszBuf) - 1;
		while(ptr >= pszBuf && *ptr == ' ')
			*(ptr--) = 0;
	}catch(...){
		LOGCATCH("FormatStr(). invalid access.");
	}
	return false;
}

bool	GetAccount(LPCTSTR szAccount, LPCTSTR szPassword, 
					OBJID& idAccount, int& nBlock)
{
	idAccount	= ID_NONE;
	::WaitForSingleObject(g_xDatabase, INFINITE);
	if(g_cDatabase.Create(szAccount, szPassword))
	{
		idAccount		= g_cDatabase.GetID();
		nBlock			= g_cDatabase.GetOnline();
		g_cDatabase.Destroy();
	}
	::ReleaseMutex(g_xDatabase);
	return	(idAccount != ID_NONE);
}
