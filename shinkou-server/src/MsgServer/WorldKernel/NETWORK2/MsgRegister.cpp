#include "AllMsg.h"
#include "basefunc.h"
using namespace world_kernel;
#include "worldkernel.h"

CMsgRegister::CMsgRegister()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgRegister::~CMsgRegister()
{

}

BOOL CMsgRegister::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_REGISTER != this->GetType())
		return false;

	return true;
}

void CMsgRegister::Process(void *pInfo)
{
	if(GetSize() < sizeof(MSG_Info) || !GameWorld()->IsRegister(GetSocketID(), m_pInfo->idAccount))
	{
		LOGWARNING("CMsgRegister refused: socket [%d] did not log in to account [%u]", GetSocketID(), GetSize() < sizeof(MSG_Info) ? 0 : m_pInfo->idAccount);
		return;
	}
	m_pInfo->szAccount[_MAX_NAMESIZE-1]	= 0;
	m_pInfo->szName[_MAX_NAMESIZE-1]	= 0;
	m_pInfo->szPassword[_MAX_NAMESIZE-1]	= 0;

	if(!StringCheck(m_pInfo->szAccount))
	{
		CMsgTalk	msg;
		if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, STR_ERROR_ILLEGAL_ACCOUNT, NULL, _COLOR_WHITE, _TXTATR_REGISTER))
			SendMsg(&msg);
		return;
	}

	if(!StringCheck(m_pInfo->szPassword))
	{
		CMsgTalk	msg;
		if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, STR_ERROR_ILLEGAL_PASSWORD, NULL, _COLOR_WHITE, _TXTATR_REGISTER))
			SendMsg(&msg);
		return;
	}

	if(!NameStrCheck(m_pInfo->szName))
	{
		CMsgTalk	msg;
		if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, STR_ERROR_ILLEGAL_NAME, NULL, _COLOR_WHITE, _TXTATR_REGISTER))
			SendMsg(&msg);
		return;
	}

	if(g_UserList.CreateNewPlayer(m_pInfo->szName, m_pInfo->unLook, m_pInfo->unData, m_pInfo->idAccount,
					m_pInfo->ucForce, m_pInfo->ucHealth, m_pInfo->ucDexterity, m_pInfo->ucSoul))
	{
		GameWorld()->DelRegister(GetSocketID());
		CMsgTalk	msg;
		if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, REPLAY_OK_STR, NULL, _COLOR_WHITE, _TXTATR_REGISTER))
			SendMsg(&msg);
	}
	else
	{
		CMsgTalk	msg;
		if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, STR_ERROR_DUPLICATE_NAME, NULL, _COLOR_WHITE, _TXTATR_REGISTER))
			SendMsg(&msg);
	}
}
