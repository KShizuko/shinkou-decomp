#include "AllMsg.h"

CMsgRegister::CMsgRegister()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgRegister::~CMsgRegister()
{

}
BOOL CMsgRegister::Create(const char* pszAccount,
						  const char* pszName,
						  const char* pszPassword,
						  USHORT unLook,
						  USHORT unData,
						  OBJID idAccount,
						  UCHAR ucData0,
						  UCHAR ucData1,
						  UCHAR ucData2,
						  UCHAR ucData3)
{
	if(!pszAccount || _MAX_NAMESIZE <= strlen(pszAccount))
		return false;
	if(!pszName || _MAX_NAMESIZE <= strlen(pszName))
		return false;
	if(!pszPassword || _MAX_NAMESIZE <= strlen(pszPassword))
		return false;

	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_REGISTER;
	strcpy(m_pInfo->szAccount, pszAccount);
	strcpy(m_pInfo->szName, pszName);
	strcpy(m_pInfo->szPassword, pszPassword);
	m_pInfo->unLook			=unLook;
    m_pInfo->unData			=unData;
	m_pInfo->idAccount		=idAccount;
	m_pInfo->ucData0		=ucData0;
	m_pInfo->ucData1		=ucData1;
	m_pInfo->ucData2		=ucData2;
	m_pInfo->ucData3		=ucData3;
	return true;
}

BOOL CMsgRegister::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_REGISTER != this->GetType())
		return false;

	return true;
}

void CMsgRegister::Process(void* pInfo)
{
	::LogMsg("Invalid msg CMsgRegister in client.");
}
