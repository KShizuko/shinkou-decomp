#include "AllMsg.h"
#include "NpcWorld.h"

CMsgMagicEffect::CMsgMagicEffect()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgMagicEffect::~CMsgMagicEffect()
{

}

BOOL CMsgMagicEffect::Create(OBJID idUser, int nType, int nLevel, OBJID idTarget, DWORD dwData)
{
	CHECKF(idUser != ID_NONE && idTarget != ID_NONE);

	this->Init();

	m_unMsgSize		= sizeof(MSG_Info);
	m_unMsgType		= _MSG_MAGICEFFECT;

	m_pInfo->idUser			= idUser;
	m_pInfo->usType			= nType;
	m_pInfo->usLevel		= nLevel;
	m_pInfo->idTarget		= idTarget;
	m_pInfo->ucEffectNum	= 0;

	{
		m_unMsgSize		+= sizeof(EffectRoleStruct);
		m_pInfo->setEffectRole[m_pInfo->ucEffectNum].idRole	= idTarget;
		m_pInfo->setEffectRole[m_pInfo->ucEffectNum].dwData	= dwData;
		m_pInfo->ucEffectNum++;
	}

	return true;
}
BOOL CMsgMagicEffect::CreateByPos(OBJID idUser, int nType, int nLevel, int x, int y, OBJID idTarget, DWORD dwData)
{
	CHECKF(idUser != ID_NONE);

	this->Init();

	m_unMsgSize		= sizeof(MSG_Info);
	m_unMsgType		= _MSG_MAGICEFFECT;

	m_pInfo->idUser			= idUser;
	m_pInfo->usType			= nType;
	m_pInfo->usLevel		= nLevel;
	m_pInfo->usPosX			= x;
	m_pInfo->usPosY			= y;
	m_pInfo->ucEffectNum	= 0;

	if(idTarget != ID_NONE)
	{
		m_unMsgSize		+= sizeof(EffectRoleStruct);
		m_pInfo->setEffectRole[m_pInfo->ucEffectNum].idRole	= idTarget;
		m_pInfo->setEffectRole[m_pInfo->ucEffectNum].dwData	= dwData;
		m_pInfo->ucEffectNum++;
	}

	return true;
}

BOOL CMsgMagicEffect::CreateCollide(OBJID idUser, int nType, int nLevel, OBJID idTarget, DWORD dwData, int nCollideDir)
{
	CHECKF(idUser != ID_NONE && idTarget != ID_NONE);

	this->Init();

	m_unMsgSize		= sizeof(MSG_Info);
	m_unMsgType		= _MSG_MAGICEFFECT;

	m_pInfo->idUser			= idUser;
	m_pInfo->usType			= nType;
	m_pInfo->usLevel		= nLevel;
	m_pInfo->ucCollideDir	= nCollideDir;
	m_pInfo->ucEffectNum	= 0;

	{
		m_unMsgSize		+= sizeof(EffectRoleStruct);
		m_pInfo->setEffectRole[m_pInfo->ucEffectNum].idRole	= idTarget;
		m_pInfo->setEffectRole[m_pInfo->ucEffectNum].dwData	= dwData;
		m_pInfo->ucEffectNum++;
	}

	return true;
}

BOOL CMsgMagicEffect::AppendRole(OBJID idRole, DWORD dwData)
{
	CHECKF(idRole != ID_NONE);

	m_unMsgSize		+= sizeof(EffectRoleStruct);
	m_pInfo->setEffectRole[m_pInfo->ucEffectNum].idRole	= idRole;
	m_pInfo->setEffectRole[m_pInfo->ucEffectNum].dwData	= dwData;
	m_pInfo->ucEffectNum++;

	return true;
}

BOOL CMsgMagicEffect::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_MAGICEFFECT != this->GetType())
		return false;

	return true;
}

void CMsgMagicEffect::Process(CGameSocket* pSocket)
{
	CNpcPtr pNpc = NpcManager()->QueryNpc(m_pInfo->idUser);
	if(pNpc)
		pNpc->AttackOnce();

	IRole* pRole = UserManager()->QueryRole(m_pInfo->idUser);
	if(pRole && m_pInfo->usType != SIMPLEMAGIC_RECRUIT)
	{
		OBJID idTarget = m_pInfo->idTarget;
		if(idTarget && idTarget != pRole->GetID())
		{
			CNpcPtr pNpc = NpcManager()->QueryNpc(idTarget);
			if(pNpc)
				pNpc->BeAttack(pRole);
		}

		for(int i = 0; i < m_pInfo->ucEffectNum && i < (int)((GetSize() - 16) / sizeof(EffectRoleStruct)); i++)
		{
			OBJID idRole = m_pInfo->setEffectRole[i].idRole;

			if(idRole != idTarget)
			{
				CNpcPtr pNpc = NpcManager()->QueryNpc(idRole);
				if(pNpc)
					pNpc->BeAttack(pRole);
			}
		}
	}

	CUserPtr pUser = UserManager()->QueryUser(m_pInfo->idUser);
	if(!pUser)
		return;

	switch(m_pInfo->usType)
	{
	case	MAGICSORT_JUMPATTACK:
		{
			pUser->JumpPos(m_pInfo->usPosX, m_pInfo->usPosY, 0);
		}
		break;
	case	MAGICSORT_RANDOMTRANS:
		{
			pUser->JumpPos(m_pInfo->usPosX, m_pInfo->usPosY, 0);
		}
		break;
	case	MAGICSORT_COLLIDE:
		{
		}
		break;
	}
}
