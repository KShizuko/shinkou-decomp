#include "AllMsg.h"
#include "basefunc.h"
#include "MapGroup.h"
#include "SynManager.h"

CMsgSyndicate::CMsgSyndicate()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgSyndicate::~CMsgSyndicate()
{
}

BOOL	CMsgSyndicate::Create(unsigned short usAction, OBJID idTarget, unsigned short usMantle)
{
	if(usAction == ACTION_NONE)
	{
		ASSERT(!"CMsgSyndicate::Create()");
		return false;
	}

	this->Init();

	m_pInfo->usAction	=usAction;
	m_pInfo->idTarget	=idTarget;
	m_pInfo->usMantle	=usMantle;
	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_SYNDICATE;

	return true;
}

BOOL	CMsgSyndicate::Create		(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;

	if(_MSG_SYNDICATE != this->GetType())
		return false;

	return true;
}

void	CMsgSyndicate::Process		(CGameSocket* pSocket)
{

	ASSERT(pSocket);
	if(!pSocket)
		return;

	CUserPtr pUser = UserManager()->GetUser(this);
	IF_NOT(pUser)
		return;
	OBJID idUser = pUser->GetID();
	IF_NOT(idUser != ID_NONE)
		return;

	if(!pUser->IsAlive() && m_pInfo->usAction != QUERY_SYN_NAME)
	{
		pUser->SendSysMsg(STR_DIE);
		return ;
	}

	switch(m_pInfo->usAction)
	{
	case	APPLY_JOIN:
		{
			if(m_pInfo->idTarget == ID_NONE || m_pInfo->idTarget == idUser)
				return;

			CUserPtr pTarget = g_UserManager.GetUser(m_pInfo->idTarget);
			if(!pTarget)
				return ;

			OBJID	idSyn	= pUser->GetSynID();
			int		nRank	= pUser->GetSynRank();
			OBJID	idTargetSyn = pTarget->GetSynID();
			int		nTargetRank	= pTarget->GetSynRank();

			if(idSyn != ID_NONE || idTargetSyn == ID_NONE || nTargetRank < RANK_SUBLEADER)
			{
				pUser->SendSysMsg(STR_SYN_APPLY_JOIN_FAILED);
				return;
			}

			CSyndicate* pTargetSyn = SynManager()->QuerySyndicate(idTargetSyn);
			if (!pTargetSyn)
				return;

			if (pTargetSyn->GetInt(SYNDATA_MONEY) < SYN_MONEY_BASELINE)
			{
				pUser->SendSysMsg(STR_TOO_LOWER_SYN_MONEY);
				return;
			}

			if(!pTarget->FetchApply(CUser::APPLY_INVITE_JOIN_SYN, idUser))
			{
				pUser->SetApply(CUser::APPLY_JOIN_SYN, m_pInfo->idTarget);
				IF_OK_(Create(APPLY_JOIN, idUser))
					pTarget->SendMsg(this);
				return;
			}

			nRank = RANK_NEWBIE;
			if( pUser->GetLev() < SYN_CONDITION_NEWBIE)
				nRank = RANK_RESERVED;
			
			pUser->QuerySynAttr()->JoinSyn(idTargetSyn, nRank);
			pUser->SendSysMsg(STR_JOIN_SYN_s, pTargetSyn->GetMasterSyn()->GetStr(SYNDATA_NAME));
		}
		break;
	case	INVITE_JOIN:
		{
			if(m_pInfo->idTarget == ID_NONE || m_pInfo->idTarget == idUser)
				return;

			CUserPtr pTarget = g_UserManager.GetUser(m_pInfo->idTarget);
			if(!pTarget)
				return ;

			OBJID	idSyn	= pUser->GetSynID();
			int		nRank	= pUser->GetSynRank();
			OBJID	idTargetSyn = pTarget->GetSynID();
			int		nTargetRank	= pTarget->GetSynRank();
			if(idSyn == ID_NONE || nRank < RANK_SUBLEADER || idTargetSyn != ID_NONE)
			{
				pUser->SendSysMsg(STR_JOIN_SYN_FAILED);
				return;
			}

			CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
			if (!pSyn)
				return;
			if(pSyn->GetInt(SYNDATA_MONEY) < SYN_MONEY_BASELINE)
			{
				pUser->SendSysMsg(STR_TOO_LOWER_SYN_MONEY);
				return;
			}

			if(!pTarget->FetchApply(CUser::APPLY_JOIN_SYN, idUser))
			{
				pUser->SetApply(CUser::APPLY_INVITE_JOIN_SYN, m_pInfo->idTarget);
				IF_OK_(Create(INVITE_JOIN, idUser))
					pTarget->SendMsg(this);
				return;
			}

			nRank = RANK_NEWBIE;
			if( pTarget->GetLev() < SYN_CONDITION_NEWBIE)
				nRank = RANK_RESERVED;
			
			pTarget->QuerySynAttr()->JoinSyn(idSyn, nRank);
			pTarget->SendSysMsg(STR_JOIN_SYN_s, pSyn->GetMasterSyn()->GetStr(SYNDATA_NAME));
		}
		break;

	case	QUERY_SYN_NAME:
		{
			OBJID idSyn	= m_pInfo->idTarget;
			CSynPtr pSyn = SynManager()->QuerySyndicate(idSyn);
			if(!pSyn)
			{
				return;
			}

			CSynPtr pMasterSyn = pSyn->GetMasterSyn();
			CHECK(pMasterSyn);

			CMsgName	msg;
			IF_OK(msg.Create(NAMEACT_SYNDICATE, pMasterSyn->GetStr(SYNDATA_NAME), idSyn))
			{
				if(pSyn->GetID() != pMasterSyn->GetID())
				{
					ASSERT(msg.AppendStr(pSyn->GetStr(SYNDATA_NAME)));
				}
				pUser->SendMsg(&msg);
			}
		}
		break;
	case	DONATE_MONEY:
		{
			if(pUser->GetSynID() == ID_NONE)
				return ;

			int nMoney = m_pInfo->idTarget;

			pUser->QuerySynAttr()->DonateMoney(nMoney);
		}
		break;
	case	QUERY_SYNATTR:
		{
			pUser->QuerySynAttr()->SendInfoToClient();
		}
		break;
	default:
		ASSERT(!"switch MsgSyndicate");
		return;
	}
}
