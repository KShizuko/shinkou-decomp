#include "AllMsg.h"
#include "3dGameMap.h"
#include "GamePlayerSet.h"
#include "Hero.h"
#include "GameDataSet.h"
#include "GameMsg.h"
#include "MagicData.h"
#include "NDsound.h"

CMsgInteract::CMsgInteract()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgInteract::~CMsgInteract()
{

}

BOOL CMsgInteract::Create(USHORT usType, OBJID idSender, OBJID idTarget, USHORT usPosX, USHORT usPosY, USHORT usData0, USHORT usData1, OBJID idCopy)
{
	if (idSender == ID_NONE)
		return false;

	m_pInfo->unMsgSize		=sizeof(MSG_Info);
	m_pInfo->unMsgType		=_MSG_INTERACT;

	m_pInfo->dwTimeStamp	=::TimeGet();
	m_pInfo->usData0		=usData0;
	m_pInfo->usData1		=(usData1+0x100*(m_pInfo->dwTimeStamp%0x100))^0x3721;
	m_pInfo->idSender		=idSender;
	m_pInfo->idTarget		=idTarget;
	m_pInfo->unPosX			=usPosX;
	m_pInfo->unPosY			=usPosY;
	m_pInfo->unType			=usType;

	switch(usData0)
	{
	case 1000:
	case 1001:
	case 1002:
	case 1030:
	case 1125:
	case 1150:
	case 1165:
	case 1160:
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idCopy, true);
			if (pPlayer->IsMouseFocus())
				m_pInfo->usData1 ^= 0x6279;
		}
		break;
	}

	return true;
}

BOOL CMsgInteract::Create(USHORT usType, OBJID idSender, OBJID idTarget, OBJID idBullet)
{
	if (idSender == ID_NONE || idTarget == ID_NONE)
		return false;

	m_pInfo->unMsgSize		=sizeof(MSG_Info);
	m_pInfo->unMsgType		=_MSG_INTERACT;

	m_pInfo->dwTimeStamp	=::TimeGet();
	m_pInfo->idSender		=idSender;
	m_pInfo->idTarget		=idTarget;
	m_pInfo->unType			=usType;
	m_pInfo->idBullet		=idBullet;

	return true;
}

BOOL CMsgInteract::Create(USHORT usType, OBJID idSender, OBJID idTarget, USHORT usPosX, USHORT usPosY, DWORD dwData)
{
	if (idSender == ID_NONE || idTarget == ID_NONE)
		return false;

	m_pInfo->unMsgSize		=sizeof(MSG_Info);
	m_pInfo->unMsgType		=_MSG_INTERACT;

	m_pInfo->dwTimeStamp	=::TimeGet();
	m_pInfo->idSender		=idSender;
	m_pInfo->idTarget		=idTarget;
	m_pInfo->unPosX			=usPosX;
	m_pInfo->unPosY			=usPosY;
	m_pInfo->unType			=usType;
	m_pInfo->dwData			=dwData;

	return true;
}

BOOL CMsgInteract::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;
	if(_MSG_INTERACT != this->GetType())
		return false;

	return true;
}

void CMsgInteract::Process(void* pInfo)
{
#ifdef _MSGDEBUG
	::LogSave("Process MsgSteal, idStealer:%u, idTarget:%u, CurPos:(%d,%d)",
						m_pInfo->idSender,
						m_pInfo->idTarget,
						m_pInfo->unPosX,
						m_pInfo->unPosY);
#endif

	BOOL bIncludeHero = true;
	CPlayer* pSender = g_objPlayerSet.GetPlayer(m_pInfo->idSender, bIncludeHero);
	if (!pSender)
	{
		CMyPos posHero = g_objHero.GetAlignPos();
		if (abs(posHero.x-(int)m_pInfo->unPosX) <= 20
			&& abs(posHero.y-(int)m_pInfo->unPosY) <= 20)
		{
			CMsgAction msg;
			if (msg.Create(g_objHero.GetID(), posHero.x, posHero.y, g_objHero.GetDir(), actionQueryPlayer, m_pInfo->idSender))
				msg.Send();
		}

	}

	CPlayer* pTarget	=g_objPlayerSet.GetPlayer(m_pInfo->idTarget, bIncludeHero);

	switch(m_pInfo->unType)
	{
	case INTERACT_MAGICATTACK:
		{
			MagicTypeInfo infoMagicType;
			if(!CMagic::s_objMagicData.GetMagicTypeInfo(m_pInfo->usData0, m_pInfo->usData1, infoMagicType))
				return;
			if(m_pInfo->idSender == g_objHero.GetID())
			{
				g_objHero.StartMagicBusy(infoMagicType.dwIntoneDuration + infoMagicType.dwMagicBreak + 2000);
				return;
			}
			if(infoMagicType.dwSenderAction == 501)
			{
				CCommand cmd;
				cmd.iType		=_COMMAND_EMOTION;
				cmd.iStatus		=_CMDSTATUS_BEGIN;
				cmd.nData		=500;
				if(pSender && pTarget)
				{
					CMyPos posSender, posTarget;
					pSender->GetPos(posSender);
					pTarget->GetPos(posTarget);
					cmd.nDir = (g_objGameMap.GetDirection(posSender.x, posSender.y, posTarget.x, posTarget.y)+1)%7;
				}
				pSender->SetCommand(&cmd);
				pSender->m_objEffect.Add(infoMagicType.szIntoneEffect);
			}
		}
		break;

	case INTERACT_COURT:
		{
			if (g_objPlayerSet.GetPlayer(m_pInfo->idSender))
				::PostCmd(CMD_BECOURT, m_pInfo->idSender);
		}
		break;

	case INTERACT_BUMP:
		{
			if(pSender && pTarget )
			{
				if ( pTarget->GetID() == g_objHero.GetID())
					g_objHero.SetIDWhoAttackMe(pSender->GetID());
			}
			if(pSender && pTarget && pSender->GetID() == g_objHero.GetID())
				g_objHero.SetIDMyTarget(pTarget->GetID());
			int nForward	= m_pInfo->dwData/0x10000000;
			int	nDir		= (m_pInfo->dwData/0x01000000)%0x0f;
			CMyPos posTarget = { m_pInfo->unPosX, m_pInfo->unPosY };

			if (pSender)
			{
				if (pSender->GetID() != g_objHero.GetID())
				{
					pSender->ResetStepDir();

					CMyPos posSender;
					pSender->GetPos(posSender);

					if (nDir >= _MAX_DIRECTION)
					{
						pSender->SetPos(posTarget.x, posTarget.y);
					}
					else
					{
						DWORD dwType = 1;
						if (nForward > 0)
							dwType = 0;

						pSender->SetActionCmd(_ACTION_BUMP, nDir, dwType);

						if (posSender.x != posTarget.x-_DELTA_X[nDir]
								|| posSender.y != posTarget.y-_DELTA_Y[nDir])
						{
							pSender->SetPos(posTarget.x-_DELTA_X[nDir], posTarget.y-_DELTA_Y[nDir]);
						}
					}
				}
				else
				{
					g_objHero.SetAlignPos(posTarget.x, posTarget.y);
				}
			}

			if (pTarget)
			{
				DWORD dwDamage	= m_pInfo->dwData&0x00ffffff;
				if (pTarget->GetID() == g_objHero.GetID())
				{
					if (dwDamage > 0)
					{
						if (nDir < _MAX_DIRECTION)
						{
							CMyPos posHero;
							g_objHero.GetPos(posHero);

							if (posHero.x == posTarget.y
									|| posHero.y == posTarget.y)
							{
								if (!g_objHero.IsMoving())
									g_objHero.ResetActionData();

								g_objHero.SetActionCmd(_ACTION_POPOFF, nDir, 1);

								g_objHero.SetAlignPos(posHero.x+_DELTA_X[nDir], posHero.y+_DELTA_Y[nDir]);
							}
							else
							{
								CMsgAction msg;
								IF_SUC (msg.Create(g_objHero.GetID(), 0, 0, g_objHero.GetDir(), actionSynchro, posHero.x, posHero.y))
									msg.Send();
							}
						}
						else
						{
							if (!g_objHero.IsMoving())
							{
								g_objHero.ResetActionData();
								if (g_objHero.GetData(CPlayer::_PLAYER_LIFE) < g_objHero.GetMaxLife()/2)
									g_objHero.SetActionCmd(_ACTION_BRUISE0, g_objHero.GetDir(pSender));
							}
						}
						g_objHero.AddZoomNum(dwDamage, _COLOR_RED, 300, 30);
					}
				}
				else
				{
					if (dwDamage > 0)
					{
						pTarget->ResetStepDir();

						if (nDir < _MAX_DIRECTION)
							pTarget->SetActionCmd(_ACTION_POPOFF, nDir, 1);
						else
							pTarget->SetActionCmd(_ACTION_BRUISE0, pTarget->GetDir(pSender));

						pTarget->AddZoomNum(dwDamage, _COLOR_YELLOW, 300, 30);

						if (pTarget->IsNpc())
						{
							int nLife = (int)pTarget->GetData(CPlayer::_PLAYER_LIFE)-(int)dwDamage;
							pTarget->SetData(CPlayer::_PLAYER_LIFE, __max(0, nLife));
						}
					}
				}
			}
		}
		break;

	case INTERACT_ATTACK:
		{
			if(pSender && pTarget )
			{
				if ( pTarget->GetID() == g_objHero.GetID())
					g_objHero.SetIDWhoAttackMe(pSender->GetID());
			}
			if(pSender && pTarget && pSender->GetID() == g_objHero.GetID())
				g_objHero.SetIDMyTarget(pTarget->GetID());

			int nAction = _ACTION_ATTACK0+::RandGet(3);
			if (pSender)
			{
				if (g_objHero.GetID() == pSender->GetID())
				{
					if (g_objHero.m_bFirstAtk)
					{
						g_objHero.m_bFirstAtk = false;
					}
					else
					{
						int nDir	= g_objHero.GetDir(pTarget);
						g_objHero.SetActionCmd(nAction, nDir);
					}
				}
				else
				{
					pSender->ResetStepDir();
					int nDir	= pSender->GetDir(pTarget);
					pSender->SetActionCmd(nAction, nDir);
				}
				if (pTarget && m_pInfo->dwData > 0)
				{
					const char* pszEffect = g_objGameDataSet.GetHitEffect(nAction + 1000*((pSender->GetRWeapon()%1000000)/1000));
					if (pszEffect)
						pTarget->m_objEffect.Add((char*)pszEffect, true, (pSender->GetDir()+4)%8);
				}
			}

			if (pTarget)
			{
				int nDir = pTarget->GetDir();
				if(pSender)
					nDir = pTarget->GetDir(pSender);
				if (pTarget->GetID() == g_objHero.GetID())
				{
					if (m_pInfo->dwData > 0)
					{
						g_objHero.AddZoomNum(m_pInfo->dwData, _COLOR_RED, 300, 30);
						if (!g_objHero.IsMoving()
								&& !g_objHero.IsAttacking()
								&& g_objHero.GetData(CPlayer::_PLAYER_LIFE) < g_objHero.GetMaxLife()/2)
							g_objHero.SetActionCmd(_ACTION_BRUISE0, nDir);
					}
					else
					{
						if (!g_objHero.IsMoving()
								&& !g_objHero.IsAttacking())
							g_objHero.SetActionCmd(_ACTION_DODGE0, nDir);
					}
				}
				else
				{
					if (m_pInfo->dwData > 0)
					{
						pTarget->AddZoomNum(m_pInfo->dwData, _COLOR_YELLOW, 300, 30);
						if (!pTarget->IsAttacking())
						{
							pTarget->ResetStepDir();
							pTarget->SetActionCmd(_ACTION_BRUISE0, nDir);
						}
						if (pTarget->IsNpc())
						{
							int nLife = (int)pTarget->GetData(CPlayer::_PLAYER_LIFE)-(int)m_pInfo->dwData;
							pTarget->SetData(CPlayer::_PLAYER_LIFE, __max(0, nLife));
						}
					}
					else
					{
						if (!pTarget->IsAttacking())
						{
							pTarget->ResetStepDir();
							if (!pTarget->IsNpc())
								pTarget->SetActionCmd(_ACTION_DODGE0, nDir);
						}
					}
				}
			}
		}
		break;

	case INTERACT_RUSHATK:
		{
			if (pSender)
			{
			}
		}
		break;

	case INTERACT_KILL:
		{
			if (pTarget)
			{
				pTarget->SetData(CPlayer::_PLAYER_LIFE, 0);
				pTarget->ResetStepDir();

				if (g_objHero.GetID() == m_pInfo->idTarget)
				{
					pTarget->SetPos(m_pInfo->unPosX, m_pInfo->unPosY);
					::PostCmd(CMD_DIE);
				}

				CCommand cmd;
				cmd.iType	= _COMMAND_DIE;
				cmd.iStatus	= _CMDSTATUS_BEGIN;
				cmd.nDir		=pTarget->GetDir();
				cmd.dwData		=m_pInfo->usData0;

				pTarget->SetCommand(&cmd);

				if (pSender && !pTarget->IsNpc() && pTarget->GetID() == g_objHero.GetID())
				{
					const OBJID idMsgDie = 100123;
					g_objGameMsg.AddMsg(_TXTATR_SYSTEM, g_objGameDataSet.GetStr(idMsgDie), pTarget->GetName());
				}
			}

			if (pSender)
			{
				if (pSender->GetID() == g_objHero.GetID() && pTarget && pTarget->IsMonster())
				{
					g_objHero.AddKoCount();
				}
				pSender->SetKoAmount(m_pInfo->usData1);
				if (!pSender->IsNpc())
				{
					CMagicEffect* pEffect =
						CMagicEffect::CreateNew(m_pInfo->idTarget, m_pInfo->idSender,
						0, 0, MAGICEFFECT_SOUL);
					if(pEffect)
					{
						g_objGameMap.AddMagicEffect(pEffect);
					}
				}
			}
		}
		break;

	case INTERACT_ABORTMAGIC:
		{
			if(pSender && !pSender->IsMoving() && pSender->GetID() == g_objHero.GetID())
				g_objHero.SetActionCmd(_ACTION_STANDBY);
		}
		break;
	case INTERACT_SHOOT:
		{
			if (!pSender)
				break;
			if(pSender && pTarget )
			{
				if ( pTarget->GetID() == g_objHero.GetID())
					g_objHero.SetIDWhoAttackMe(pSender->GetID());
				if (pSender->GetID() == g_objHero.GetID())
					g_objHero.SetIDMyTarget(pTarget->GetID());
			}
			BOOL bFirst = g_objHero.m_bFirstAtk;
			if (pTarget && g_objHero.GetID() == pSender->GetID())
			{
				if (g_objHero.m_bFirstAtk)
				{
					g_objHero.m_bFirstAtk = false;
				}
				else
				{
					int nAction = _ACTION_ATTACK0+::RandGet(3);
					int nDir	= g_objHero.GetDir(pTarget);
					g_objHero.SetActionCmd(nAction, nDir);

					CMagicEffect* pEffect = CMagicEffect::CreateNew(pSender->GetID(), pTarget->GetID(), pSender->GetRWeapon(), 0);
					g_objGameMap.AddMagicEffect(pEffect);
					pEffect->AddRoleInfo(m_pInfo->idTarget, m_pInfo->dwData);
					return;
				}
			}
			else
			{
				pSender->ResetStepDir();

				int nAction = _ACTION_ATTACK0+::RandGet(3);
				int nDir	= pSender->GetDir(pTarget);
				pSender->SetActionCmd(nAction, nDir);
			}
			if (g_objHero.GetID() == pSender->GetID() && bFirst && pTarget)
			{
				if (m_pInfo->dwData > 0)
				{
					if (!pTarget->IsAttacking())
						pTarget->SetActionCmd(_ACTION_BRUISE0, pTarget->GetDir(pSender));

					DWORD dwColor = _COLOR_YELLOW;
					if (g_objHero.GetID() == pTarget->GetID())
						dwColor = _COLOR_RED;
					pTarget->AddZoomNum(m_pInfo->dwData, dwColor, 300, 30);

					if (pTarget->IsNpc() )
					{
						int nLife = (int)pTarget->GetData(CPlayer::_PLAYER_LIFE)-(int)m_pInfo->dwData;
						pTarget->SetData(CPlayer::_PLAYER_LIFE, __max(0, nLife));
						pTarget->SetLife(__max(0, nLife));
					}
				}
				else
				{
					pTarget->AddZoomNum(m_pInfo->dwData, _COLOR_YELLOW, 300, 30);
					if (!pTarget->IsAttacking() && !pTarget->IsNpc())
						pTarget->SetActionCmd(_ACTION_DODGE0, pTarget->GetDir(pSender));
				}

			}
			else
			{
				pSender->ResetStepDir();

				if (!pSender->IsMoving())
				{
					pSender->ResetActionData();
				}

				int nAction = _ACTION_ATTACK0+::RandGet(3);
				int nDir	= pSender->GetDir(pTarget);
				pSender->SetActionCmd(nAction, nDir);
				if(pTarget)
				{
					CMagicEffect* pEffect = CMagicEffect::CreateNew(pSender->GetID(), pTarget->GetID(), pSender->GetRWeapon(), 0);
					g_objGameMap.AddMagicEffect(pEffect);
					pEffect->AddRoleInfo(m_pInfo->idTarget, m_pInfo->dwData);
				}
			}
		}
		break;
	default:
		break;
	}
}
