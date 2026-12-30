#include <stddef.h>
#include "AllMsg.h"
#include "mapgroup.h"
#include "User.h"
#include "AiNpc.h"

const int	STATUARY_LIFE_SCALE					= 100;
CMsgPlayer::CMsgPlayer()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;

	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}

CMsgPlayer::~CMsgPlayer()
{

}

BOOL CMsgPlayer::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_PLAYER != this->GetType())
		return false;

	return true;
}

BOOL CMsgPlayer::Create(IRole* pRole)
{
	DEBUG_CREATEMSG("CMsgPlayer",pRole->GetID(),pRole->IsUser(),"",pRole->GetPosX(),pRole->GetPosY())
	if (!pRole)
		return false;

	this->Init();

	m_pInfo->id				= pRole->GetID();
	m_pInfo->dwLookFace		= pRole->GetLookFace();
	m_pInfo->dwStatus		= pRole->GetEffect() & 0xFFFFFFFF;
	m_pInfo->dwSynID_Rank	= (pRole->GetSynRankShow()<<MASK_RANK_SHIFT) | (pRole->GetSynID()&MASK_SYNID);
	m_pInfo->dwArmorType	= pRole->GetArmorTypeID();
	m_pInfo->dwWeaponRType	= pRole->GetWeaponRTypeID();
	m_pInfo->dwWeaponLType	= pRole->GetWeaponLTypeID();
	m_pInfo->usPosX			= pRole->GetPosX();
	m_pInfo->usPosY			= pRole->GetPosY();
	m_pInfo->usHair			= (USHORT)pRole->GetHair();
	m_pInfo->ucDir			= pRole->GetDir();
	m_pInfo->ucPose			= pRole->GetPose();
	m_pInfo->ucSprite		= 0xFF;

	CUser* pUser = NULL;
	if (pRole->QueryObj(OBJ_USER, IPP_OF(pUser)))
	{
		const int MANTLE_BASE = 999000;
		int nMantle = pUser->GetMantleTypeID();

		m_pInfo->dwMountType		= pUser->GetMountTypeID();
		m_pInfo->usMantle			= (nMantle > MANTLE_BASE && nMantle <= MANTLE_BASE + 0xFFFF) ? nMantle - MANTLE_BASE : 0;
		m_pInfo->ucMedalSelect		= pUser->GetInfo()->dwMedal_select;
		m_pInfo->ucHonorTitleSelect	= pUser->GetInfo()->dwTitle_select;
		m_pInfo->ucSprite			= pUser->GetSpriteFace();
	}
	else if (IsSceneID(pRole->GetID()))
	{
		CNpc* pNpc;
		IF_OK(pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		{
			if(pNpc->GetType()==_STATUARY_NPC)
			{
				m_pInfo->usStatuaryLife	 = pRole->GetLife() / STATUARY_LIFE_SCALE;
				m_pInfo->usStatuaryFrame = pNpc->GetInt(STATUARYDATA_FRAME);
			}
			else
			{
				m_pInfo->dwMountType = 0;
			}
		}
	}
	else
	{
		if (pRole->GetID() >= 400001 && pRole->GetID() <= 499999)
		{
			m_pInfo->usLife	 = __min(0xFFFF, pRole->GetLife());
			m_pInfo->usLevel = pRole->GetLev();
		}
		else
			m_pInfo->dwMountType = 0;
	}

	BOOL bSucMake	=true;
	bSucMake	&=m_StrPacker.AddString((char*)pRole->GetName());

	m_unMsgType	=_MSG_PLAYER;
	m_unMsgSize	=offsetof(MSG_Info, szBuf)+m_StrPacker.GetSize();

	return true;
}

void CMsgPlayer::Process(void *pInfo)
{
	return;
	CUser* pUser = g_UserManager.GetUser(this);
	pUser->BroadcastRoomMsg(this, EXCLUDE_SELF);

#ifdef _MSGDEBUG
	::LogMsg("Process CMsgPlayer, id:%u", m_pInfo->id);
#endif

	char szName[_MAX_NAMESIZE]		="";
	char szMate[_MAX_NAMESIZE]		="";
	char szSyndicate[_MAX_NAMESIZE]	="";
	char szTitle[_MAX_NAMESIZE]		="";

	m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);
	m_StrPacker.GetString(1, szMate, _MAX_NAMESIZE);
	m_StrPacker.GetString(2, szSyndicate, _MAX_NAMESIZE);
	m_StrPacker.GetString(3, szTitle, _MAX_NAMESIZE);
}
