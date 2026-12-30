#include "AllMsg.h"
#include "mapgroup.h"
#include "WantedList.h"
#include "PoliceWanted.h"
#include "BetOutside.h"

CMsgName::CMsgName()
{
	Init();
	m_pInfo	=(MSG_Info* )m_bufMsg;

	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}

CMsgName::~CMsgName()
{

}

BOOL CMsgName::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_NAME != this->GetType())
		return false;

	return true;
}

BOOL CMsgName::Create(int nType, const char* pszName, DWORD dwData)
{
	if ((nType == NAMEACT_MAPEFFECT || nType == NAMEACT_ROLEEFFECT || nType == NAMEACT_PLAYER_WAVE) && pszName && strlen(pszName) >= _MAX_NAMESIZE)
		LOGERROR("CMsgName %d: [%s] is longer than the client reads", nType, pszName);
	if (nType == NAMEACT_NONE || !pszName)
		return false;

	this->Init();

	m_pInfo->ucType	= nType;
	m_pInfo->dwData	= dwData;

	m_StrPacker.AddString(pszName);

	m_unMsgType	=_MSG_NAME;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();

	return true;
}

BOOL CMsgName::Create(int nType, const char* pszName, USHORT usPosX, USHORT usPosY)
{
	if ((nType == NAMEACT_MAPEFFECT || nType == NAMEACT_ROLEEFFECT || nType == NAMEACT_PLAYER_WAVE) && pszName && strlen(pszName) >= _MAX_NAMESIZE)
		LOGERROR("CMsgName %d: [%s] is longer than the client reads", nType, pszName);
	if (nType == NAMEACT_NONE || !pszName)
		return false;

	this->Init();

	m_pInfo->ucType	= nType;
	m_pInfo->usPosX	= usPosX;
	m_pInfo->usPosY	= usPosY;

	m_StrPacker.AddString(pszName);

	m_unMsgType	=_MSG_NAME;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();

	return true;
}

BOOL CMsgName::	AppendStr(const char* pszName)
{
	CHECKF(pszName);

	m_StrPacker.AddString(pszName);
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();

	return true;
}

void CMsgName::Process(void *pInfo)
{
	CUserPtr pUser = UserManager()->GetUser(this);
	if(!pUser)
		return;

	char szName[_MAX_WORDSSIZE];
	m_StrPacker.GetString(0, szName, sizeof(szName));

	switch(m_pInfo->ucType)
	{
	case	NAMEACT_QUERY_WANTED:
		{
			CWantedData* pWanted = CWantedList::s_WantedList.GetWanted(pUser->WantedInfo().idWanted);
			if (pWanted)
			{
				CUser* pTarget = UserManager()->GetUser(pWanted->GetStr(DATA_TARGET_NAME));
				if (pTarget && pUser->FindAroundUser(pTarget->GetID()))
					pUser->SendSysMsg(_TXTATR_NORMAL, STR_FOND_WANTED, pTarget->GetName());
			}
		}
		break;

	case	NAMEACT_QUERY_POLICEWANTED:
		{
			OBJID idWanted = pUser->PoliceWantedID();
			PoliceWantedStruct* pInfo = PoliceWanted().GetWanted(idWanted);

			if (pUser->FindAroundUser(idWanted) && pInfo)
				pUser->SendSysMsg(_TXTATR_NORMAL, STR_FOND_POLICEWANTED, pInfo->strName.c_str());
		}
		break;

	case	NAMEACT_MEMBERLIST:
		{
			OBJID idSyn = pUser->GetSynID();
			CHECK(idSyn != ID_NONE);
			SetTransData(idSyn);
			MapGroup(PID)->QueryIntraMsg()->TransmitWorldMsg(this);
		}
		break;
	case	NAMEACT_QUERY_MATE:
		{
			CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(pTarget)
			{
				IF_OK(Create(NAMEACT_QUERY_MATE, pTarget->GetMate(), m_pInfo->idTarget))
					SendMsg(this);
			}
		}
		break;
	case	NAMEACT_ADDDICE_PLAYER:
		{
			IRole* pRole = pUser->FindAroundRole(m_pInfo->idTarget);
			CNpc* pNpc;
			if(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)) && pNpc->IsBetNpc())
			{
				pNpc->QueryBet()->JoinBet(pUser);
			}
		}
		break;
	case	NAMEACT_DELDICE_PLAYER:
		{
			CMsgName	msg;
			IF_OK(msg.Create(NAMEACT_DELDICE_PLAYER, pUser->GetName(), m_pInfo->idTarget))
				pUser->SendMsg(&msg);

			IRole* pRole = RoleManager()->QueryRole(m_pInfo->idTarget);
			CNpc* pNpc;
			if(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)) && pNpc->IsBetNpc())
			{
				pNpc->QueryBet()->LeaveBet(pUser);
			}
		}
		break;
	}
}
