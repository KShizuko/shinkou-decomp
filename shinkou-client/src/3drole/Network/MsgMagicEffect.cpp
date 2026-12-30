#include "MsgMagicEffect.h"
#include "3DGameMap.h"
#include "Magic.h"
#include "Hero.h"
#include "GamePlayerSet.h"
#include "MsgAction.h"

CMsgMagicEffect::CMsgMagicEffect()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgMagicEffect::~CMsgMagicEffect()
{

}

BOOL CMsgMagicEffect::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_MAGICEFFECT != this->GetType())
		return false;

	return true;
}

void CMsgMagicEffect::Process(void* pInfo)
{
	MagicTypeInfo infoMagicType;
	if(m_pInfo->idUser == g_objHero.GetID())
	{
		g_objHero.EndMagicBusy();
		g_objHero.StartMagicBusy(g_objHero.GetMagicDelay());
		g_objHero.BeginTransForm(m_pInfo->usType, m_pInfo->usLevel);
		g_objHero.BeginFly(m_pInfo->usType, m_pInfo->usLevel);
	}
	CPlayer* pSender = g_objPlayerSet.GetPlayer(m_pInfo->idUser, true);
	if(!CMagic::s_objMagicData.GetMagicTypeInfo(m_pInfo->usType, m_pInfo->usLevel, infoMagicType))
		return;

	if(infoMagicType.dwActionSort == MAGICSORT_RANDOMTRANS && m_pInfo->idUser == g_objHero.GetID())
	{
		int nPosX = m_pInfo->usPosX;
		int nPosY = m_pInfo->usPosY;
		g_objHero.ResetActionData();
		g_objHero.AbortIntone();
		g_objHero.SetPos(nPosX, nPosY);
		g_objHero.SetAlignPos(nPosX, nPosY);
		CMsgAction msg;
		if(msg.Create(g_objHero.GetID(), 0, 0, g_objHero.GetDir(), actionSynchro, nPosX, nPosY))
			msg.Send();
	}

	const int nMagic = 1501;
	if(m_pInfo->usType == 1501)
	{
		if(m_pInfo->idTarget == m_pInfo->idUser)
		{
			CPlayer* pSender = g_objPlayerSet.GetPlayer(m_pInfo->idUser, true);
			if(!pSender)
				return;
			if(m_pInfo->ucEffectNum == 0)
				return;

			int nLife = (int)pSender->GetData(CPlayer::_PLAYER_LIFE)-(int)m_pInfo->setEffectRole[0].dwData;
			pSender->SetData(CPlayer::_PLAYER_LIFE, __max(0, nLife));
			DWORD dwColor = _COLOR_YELLOW;
			if (g_objHero.GetID() == pSender->GetID())
				dwColor = _COLOR_RED;
			pSender->AddZoomNum(m_pInfo->setEffectRole[0].dwData, dwColor, 300, 30);
			return;
		}
	}

	if(infoMagicType.dwCrime > 0)
	{
		if(m_pInfo->idUser == g_objHero.GetID())
		{
			g_objHero.SetIDMyTarget(m_pInfo->setEffectRole[0].idRole);
		}
		else
		{
			for(int i = 0; i < m_pInfo->ucEffectNum; i ++)
			{
				if(m_pInfo->setEffectRole[i].idRole == g_objHero.GetID())
					g_objHero.SetIDWhoAttackMe(m_pInfo->idUser);
			}
		}
	}

	if(infoMagicType.dwSenderAction == _ACTION_TM_FAST_SHOOT || infoMagicType.dwSenderAction == _ACTION_TM_DISPERSION_SHOOT)
	{
		CPlayer* pSender = g_objPlayerSet.GetPlayer(m_pInfo->idUser, true);
		CPlayer* pTarget = g_objPlayerSet.GetPlayer(m_pInfo->idTarget, true);
		if(!pSender)
			return;

		pSender->ResetStepDir();
		if (!pSender->IsMoving())
		{
			pSender->ResetActionData();
		}
		int nDir = pSender->GetDir();
		if(pTarget)
			nDir	= pSender->GetDir(pTarget);

		switch(infoMagicType.dwSenderAction )
		{
		case _ACTION_TM_FAST_SHOOT:
			{
				pSender->SetActionCmd(_ACTION_FAST_SHOOT, nDir);
				int nAmount = infoMagicType.dwLevel +2;
				if(m_pInfo->ucEffectNum > 0)
				{
					int nLife = m_pInfo->setEffectRole[0].dwData;
					int nLifeLost = nLife/nAmount;
					int nLastLifeLost = nLife - (nAmount-1)*nLifeLost;
					DWORD dwDelay = 0;
					for(int i = 0; i < nAmount; i ++)
					{
						CMagicEffect* pEffect = CMagicEffect::CreateNewArrow(pSender->GetID(), m_pInfo->setEffectRole[0].idRole, pSender->GetLWeapon(), dwDelay);
						if(pEffect)
						{
							g_objGameMap.AddMagicEffect(pEffect);
							if(i != nAmount -1)
								pEffect->AddRoleInfo(m_pInfo->setEffectRole[0].idRole,
									nLifeLost);
							else
								pEffect->AddRoleInfo(m_pInfo->setEffectRole[0].idRole,
									nLastLifeLost);
						}
						dwDelay += 150;
					}
				}
			}
			return;
		case _ACTION_TM_DISPERSION_SHOOT:
			{
				pSender->SetActionCmd(_ACTION_ATTACK0+::RandGet(3), nDir);
				for(int i = 0; i < m_pInfo->ucEffectNum; i ++)
				{
					CMagicEffect* pEffect = CMagicEffect::CreateNewArrow(pSender->GetID(), m_pInfo->setEffectRole[i].idRole, pSender->GetLWeapon());
					if(pEffect)
					{
						g_objGameMap.AddMagicEffect(pEffect);
						pEffect->AddRoleInfo(m_pInfo->setEffectRole[i].idRole,
							m_pInfo->setEffectRole[i].dwData);
					}
				}
			}
			return;
		default:
			pSender->SetActionCmd(_ACTION_ATTACK0+::RandGet(3), nDir);
			break;
		}

	}

	CMagicEffect* pEffect = NULL;
	if(infoMagicType.dwClientRepresent == MAGICEFFECT_BODY_TERRAIN_BODY)
	{
		CMyPos posTarget;
		posTarget.x = m_pInfo->usPosX;
		posTarget.y = m_pInfo->usPosY;

		pEffect =
			CMagicEffect::CreateNewTerrain(m_pInfo->idUser,
				posTarget, m_pInfo->usType, m_pInfo->usLevel);
	}
	else
	{
		pEffect =
			CMagicEffect::CreateNew(m_pInfo->idUser, m_pInfo->idTarget,
			m_pInfo->usType, m_pInfo->usLevel);
	}

	if(pEffect)
	{
		for(int i = 0; i < m_pInfo->ucEffectNum; i ++)
			pEffect->AddRoleInfo(m_pInfo->setEffectRole[i].idRole,
						m_pInfo->setEffectRole[i].dwData);
		g_objGameMap.AddMagicEffect(pEffect);
	}
}
