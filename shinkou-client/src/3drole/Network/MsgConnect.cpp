#include "AllMsg.h"
#include "Hero.h"
#include "GameDataSet.h"
#include "Register.h"
#include "Entrance.h"
#include "Shop.h"

extern UINT g_uStatus;

CMsgConnect::CMsgConnect()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;

}

CMsgConnect::~CMsgConnect()
{

}

BOOL CMsgConnect::Create(OBJID idAccount, DWORD dwData, const char* pszInfo)
{
	if (!pszInfo || strlen(pszInfo) >= _MAX_NAMESIZE)
		return false;

	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_CONNECT;

	m_pInfo->idAccount		=idAccount;
	m_pInfo->dwData			=dwData;
	strcpy(m_pInfo->szInfo, pszInfo);

	return true;
}

BOOL CMsgConnect::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_CONNECT != this->GetType())
		return false;

	return true;
}

void CMsgConnect::Process(void* pInfo)
{
	if (m_pInfo->idAccount == ID_NONE)
	{
		g_uStatus	=_STATUS_EXIT;
		
		char szMsg[256];
		const OBJID idLoginInError = 100099;
		sprintf(szMsg, g_objGameDataSet.GetStr(idLoginInError), m_pInfo->szInfo);
		g_objEntrance.AddMsg(szMsg);

		return;
	}
	else
		g_objHero.m_idAccount	=m_pInfo->idAccount;

	DWORD dwEncyptCode = (m_pInfo->idAccount+m_pInfo->dwData)^0x4321;

	CMsgConnect msg;

	const char szVersionFile[]="res.dat";
	FILE* fp = fopen(szVersionFile, "r");
	char szRes[_MAX_NAMESIZE] = "ERROR";
	if(fp)
	{
		if(fscanf(fp, "%s\n", szRes))
		fclose(fp);
	}
	if (msg.Create(m_pInfo->idAccount, 0, szRes))
		msg.Send();

	{
		g_objNetwork.Destroy();

		if (!g_objNetwork.Init(m_pInfo->szInfo, _PORT_GAMESERVER))
		{
			g_uStatus	=_STATUS_EXIT;
			const OBJID idConnectError = 100100;
			g_objEntrance.AddMsg(g_objGameDataSet.GetStr(idConnectError));

			return;
		}
	}

	char szVersion[256] = "";
	sprintf(szVersion, "%u", _VERSION);

	if (msg.Create(m_pInfo->idAccount, m_pInfo->dwData, szVersion))
		msg.Send();

	g_objNetwork.ChangeCode(m_pInfo->dwData^dwEncyptCode);

	g_uStatus = _STATUS_LOGIN;
}
