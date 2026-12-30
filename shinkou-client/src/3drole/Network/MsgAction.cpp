#include "AllMsg.h"
#include "GamePlayerSet.h"
#include "Hero.h"
#include "3DGameMap.h"
#include "GameMsg.h"
#include "Pet.h"
#include "NDsound.h"

CMsgAction::CMsgAction()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgAction::~CMsgAction()
{

}

BOOL CMsgAction::Create(OBJID idPlayer, int nPosX, int nPosY, USHORT usDir, USHORT usAction, DWORD dwData)
{
	if (idPlayer == ID_NONE)
		return false;
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_ACTION;

	m_pInfo->dwTimeStamp	=::TimeGet();
	m_pInfo->idUser		=idPlayer;
	m_pInfo->unPosX		=(USHORT)nPosX;
	m_pInfo->unPosY		=(USHORT)nPosY;
	m_pInfo->unDir		=usDir;
	m_pInfo->dwData		=dwData;
	m_pInfo->usAction	=usAction;

	return true;
}

BOOL CMsgAction::Create(OBJID idPlayer, int nPosX, int nPosY, USHORT usDir, USHORT usAction, USHORT usTargetPosX, USHORT usTargetPosY, DWORD dwTimeStamp)
{
	if (idPlayer == ID_NONE)
		return false;
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_ACTION;

	if (0 == dwTimeStamp)
		m_pInfo->dwTimeStamp	=::TimeGet();
	else
		m_pInfo->dwTimeStamp	=dwTimeStamp;
	m_pInfo->idUser		=idPlayer;
	m_pInfo->unPosX		=(USHORT)nPosX;
	m_pInfo->unPosY		=(USHORT)nPosY;
	m_pInfo->unDir		=usDir;
	m_pInfo->usAction	=usAction;
	m_pInfo->usTargetPosX	=usTargetPosX;
	m_pInfo->usTargetPosY	=usTargetPosY;

	return true;
}

BOOL CMsgAction::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;
	if(_MSG_ACTION != this->GetType())
		return false;

	return true;
}

void CMsgAction::Process(void* pInfo)
{
#ifdef _MSGDEBUG
	::LogMsg("Process CMsgAction, idUser:%u, data:%u",
					m_pInfo->idUser,
					m_pInfo->dwData);
#endif
	if (m_pInfo->usAction == actionChangeFace)
		g_objHero.SetTeamMemberFace(m_pInfo->idUser, m_pInfo->dwData);
	if (m_pInfo->usAction == actionTeamMemeberPos)
	{
		if (!g_objHero.IsTeamLeader())
		{
			CMyPos pos = { m_pInfo->unPosX, m_pInfo->unPosY };
			g_objHero.SetTeamLeaderPos(pos);
		}
	}
	if(m_pInfo->usAction == actionQueryTeamMember)
	{
		CMyPos posTeamMember;
		posTeamMember.x = m_pInfo->unPosX;
		posTeamMember.y = m_pInfo->unPosY;
		g_objGameMap.SetFriendPos(posTeamMember);
	}
	if(m_pInfo->usAction == actionEnterMap)
	{
		m_pInfo->idUser = g_objHero.GetID();
	}

	CPlayer* pPlayer	=g_objPlayerSet.GetPlayer(m_pInfo->idUser, true);
	if (!pPlayer)
	{
		switch(m_pInfo->usAction)
		{
		case actionJump:
		case actionMine:
		case actionChgDir:
		case actionEmotion:
			{
				CMyPos posHero = g_objHero.GetAlignPos();
				if (abs(posHero.x-(int)m_pInfo->unPosX) <= 20
						&& abs(posHero.y-(int)m_pInfo->unPosY) <= 20)
				{
					CMsgAction msg;
					if (msg.Create(g_objHero.GetID(), posHero.x, posHero.y, g_objHero.GetDir(), actionQueryPlayer, m_pInfo->idUser))
						msg.Send();
				}
				if (strstr(g_objHero.GetName(), "PM"))
					g_objGameMsg.AddMsg("QueryPlayer: %u", m_pInfo->idUser);
			}
			break;
		case actionMapARGB:
			{
				g_objGameMap.SetARGB(m_pInfo->dwData);
			}
			break;
		default:
			break;
		}
		return;
	}

	switch(m_pInfo->usAction)
	{
	case actionPostCmd:
		::PostCmd(m_pInfo->dwData);
		break;
	case actionSynchro:
		{
			if (pPlayer->GetID() != g_objHero.GetID())
			{
				pPlayer->ResetStepDir();
				CMyPos posPlayer;
				pPlayer->GetPos(posPlayer);
				if (posPlayer.x != m_pInfo->usTargetPosX
						|| posPlayer.y != m_pInfo->usTargetPosY)
				{
					pPlayer->SetActionCmd(_ACTION_STANDBY);
					pPlayer->SetPos(m_pInfo->usTargetPosX, m_pInfo->usTargetPosY);
				}
			}
			else
			{
				g_objHero.ResetActionData();
				CMyPos posHero;
				g_objHero.GetPos(posHero);
				if (posHero.x != m_pInfo->usTargetPosX
						|| posHero.y != m_pInfo->usTargetPosY)
				{
					m_pInfo->usTargetPosX = posHero.x;
					m_pInfo->usTargetPosY = posHero.y;
					this->Send();
				}
			}
		}
		break;
	case actionMine:
		{
			pPlayer->ResetStepDir();
			pPlayer->SetActionCmd(_ACTION_MINE);
			int nChance = m_pInfo->dwData/30;
			if (::RandGet(5) < nChance)
			{
				int nPosX, nPosY;
				pPlayer->GetPos(nPosX, nPosY);
				const int _DELTA_X[8]={0,-1,-1,-1,0,1,1,1};
				const int _DELTA_Y[8]={1,1,0,-1,-1,-1,0,1};
				nPosX += _DELTA_X[pPlayer->GetDir()];
				nPosY += _DELTA_Y[pPlayer->GetDir()];
				CMyPos posWorld;
				g_objGameMap.Cell2World(nPosX, nPosY, posWorld.x, posWorld.y);
				g_objGameMap.Add3DMapEffect(posWorld, "Mine");
			}
		}
		break;
	case actionChgDir:
		{
			pPlayer->SetDir(m_pInfo->unDir);
		}
		break;
	case actionEmotion:
		{
			struct {
				WORD	wEmotion;
				BYTE	btProf;
				BYTE	btFlagAllNosuch;
			} infoEmotion;
			memcpy(&infoEmotion, &m_pInfo->dwData, sizeof(DWORD));
			if (g_objHero.GetID() != m_pInfo->idUser)
			{
				CCommand cmdDemo;
				cmdDemo.iType		=_COMMAND_EMOTION;
				cmdDemo.iStatus		=_CMDSTATUS_BEGIN;
				cmdDemo.nData		=infoEmotion.wEmotion;
				cmdDemo.idTarget	=ID_NONE;
				cmdDemo.nDir		=m_pInfo->unDir;
				pPlayer->SetCommand(&cmdDemo);
			}
			if (infoEmotion.btProf)
				pPlayer->AddProfessionalCoolposEffect(infoEmotion.btProf/10, infoEmotion.btFlagAllNosuch);
		}
		break;
	case actionPosition:
		{
		}
		break;
	case actionRun:
	case actionWalk:
		{
		}
		break;
	case actionJump:
		{
			if (g_objHero.GetID() == m_pInfo->idUser)
			{
				g_objHero.SetAlignPos(m_pInfo->usTargetPosX, m_pInfo->usTargetPosY);
			}
			else if(pPlayer->IsMyPet())
			{
				CPet* pPet = (CPet*)pPlayer;
				pPet->SetAlignPos(m_pInfo->usTargetPosX, m_pInfo->usTargetPosY);
			}
			else
			{
				pPlayer->ResetStepDir();
				pPlayer->SetPos(m_pInfo->usTargetPosX, m_pInfo->usTargetPosY);
			}
		}
		break;
	case actionEnterMap:
		{
			extern unsigned int	g_uStatus;
			g_uStatus	=_STATUS_NORMAL;
			{
				MYASSERT (g_objGameMap.Create(m_pInfo->dwData));
				int nPosX	=m_pInfo->unPosX;
				int nPosY	=m_pInfo->unPosY;
				g_objHero.SetPos(nPosX, nPosY);
				g_objHero.SetAlignPos(nPosX, nPosY);
				g_objHero.SetDir(m_pInfo->unDir);
				CCommand cmd;
				cmd.iType	=_COMMAND_STANDBY;
				cmd.iStatus	=_CMDSTATUS_BEGIN;
				g_objHero.SetCommand(&cmd);
				CMsgAction msg;
				MYASSERT (msg.Create(g_objHero.GetID(), 0, 0, 0, actionGetItemSet));
				msg.Send();
			}
		}
		break;
	case actionFlyMap:
		{
			MYASSERT (m_pInfo->idUser == g_objHero.GetID());
			{
				extern UINT	g_uStatus;
				g_uStatus = _STATUS_WAITING;
				MYASSERT (g_objGameMap.Create(m_pInfo->dwData));
				g_objHero.SetPos(m_pInfo->unPosX, m_pInfo->unPosY);
				g_objHero.SetAlignPos(m_pInfo->unPosX, m_pInfo->unPosY);
				g_objHero.SetDir(m_pInfo->unDir);
				int nAmount = g_objPlayerSet.GetPlayerAmount();
				for(int i = 0; i < nAmount; i ++)
				{
					CPlayer* pPlayer = g_objPlayerSet.GetPlayerByIndex(i);
					if(pPlayer && pPlayer->IsMyPet())
					{
						pPlayer->ResetActionData();
						pPlayer->ResetStepDir();
						pPlayer->SetPos(m_pInfo->unPosX, m_pInfo->unPosY);
						CPet* pPet = (CPet*)pPlayer;
						pPet->SetAlignPos(m_pInfo->unPosX, m_pInfo->unPosY);
					}
				}
				g_objHero.ResetActionData();
				CMyPos posWorld;
				g_objHero.GetWorldPos(posWorld);
				posWorld.x	-=_SCR_WIDTH/2;
				posWorld.y	-=_SCR_HEIGHT/2;
				g_objGameMap.SetViewPos(posWorld);
				CCommand cmd;
				cmd.iType	=_COMMAND_STANDBY;
				cmd.iStatus	=_CMDSTATUS_BEGIN;
				g_objHero.SetCommand(&cmd);
				g_uStatus = _STATUS_NORMAL;
			}
		}
		break;
	case actionLeaveMap:
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->idUser);
			if (pPlayer)
			{
				if (pPlayer->IsNpc() && pPlayer->IsDead())
				{
					CMyPos posWorld;
					pPlayer->GetWorldPos(posWorld);
					g_objGameMap.Add3DMapEffect(posWorld, "BodyDisapear");
				}
				BOOL bDelObj	=true;
				g_objPlayerSet.DelPlayer(m_pInfo->idUser, bDelObj);
			}
		}
		break;
	case actionGetItemSet:
		{
			CMsgAction msg;
			MYASSERT (msg.Create(g_objHero.GetID(), 0, 0, 0, actionGetGoodFriend));
			msg.Send();
			PostCmd(CMD_SETPKMODE);
		}
		break;
	case actionGetGoodFriend:
		{
			CMsgAction msg;
			MYASSERT (msg.Create(g_objHero.GetID(), 0, 0, 0, actionGetWeaponSkillSet));
			msg.Send();
		}
		break;
	case actionGetWeaponSkillSet:
		{
			CMsgAction msg;
			MYASSERT (msg.Create(g_objHero.GetID(), 0, 0, 0, actionGetMagicSet));
			msg.Send();
		}
		break;
	case actionGetMagicSet:
		{
			CMsgAction msg;
			MYASSERT (msg.Create(g_objHero.GetID(), 0, 0, 0, actionGetSynAttr));
			msg.Send();
			g_objHero.SetPhysicalForce(100);
			::PostCmd(CMD_PPCHANGE);
		}
		break;
	case actionChgMap:
		{
		}
		break;
	case actionChgWeather:
		break;
	case actionEquip:
		{
			pPlayer->SetRWeapon(m_pInfo->dwData);
		}
		break;
	case actionUnequip:
		{
			pPlayer->SetRWeapon(ID_NONE);
		}
		break;
	case actionUplev:
		{
			pPlayer->DoLevelUp();
		}
		break;
	case actionSetPkMode:
		{
			g_objHero.SetPkMode(m_pInfo->iData, false);
		}
		break;
	case actionChangeFace:
		{
			pPlayer->SetFace(m_pInfo->dwData);
			if (g_objHero.GetID() == m_pInfo->idUser)
				::PostCmd(CMD_FLASH_HERO_FACE);
		}
		break;
	case actionAbortMagic:
		{
			if(pPlayer->GetID() == g_objHero.GetID())
			{
				g_objHero.EndMagicBusy();
				g_objHero.StopChargeUp();
			}
		}
		break;
	case actionCreateBooth:
		{
			if(pPlayer->GetID() == g_objHero.GetID())
				g_objHero.m_objBoothManager.Open(m_pInfo->idTarget);
		}
		break;
	case actionResumeBooth:
		{
			if(pPlayer->GetID() == g_objHero.GetID())
				g_objHero.m_objBoothManager.Open(m_pInfo->idTarget);
		}
		break;
	case actionCombineSubSyn:
		{
			g_objHero.UniteSyn(m_pInfo->idUser, m_pInfo->idTarget);
		}
		break;
	case actionGetMoney:
		{
			if(pPlayer)
				pPlayer->AddMoneyEffect(m_pInfo->dwData);
		}
		break;
	case actionKickBack:
		{
			if(pPlayer->GetID() == g_objHero.GetID())
			{
				CMyPos posCell;
				g_objHero.GetPos(posCell);
				posCell.x = m_pInfo->unPosX;
				posCell.y = m_pInfo->unPosY;
				g_objHero.ResetActionData();
				g_objHero.ResetStepDir();
				g_objHero.SetPos(posCell);
				g_objHero.SetAlignPos(posCell.x, posCell.y);
				CMsgAction msg;
				if(msg.Create(g_objHero.GetID(), 0, 0, g_objHero.GetDir(), actionSynchro, posCell.x, posCell.y))
					msg.Send();
			}
		}
		break;
	case actionOpenDialog:
		{
			switch(m_pInfo->dwData)
			{
				case 1:
					{
						::PostCmd(CMD_NORMAL + 87);
					}
					break;
				case 2:
					{
						::PostCmd(CMD_NORMAL + 89);
					}
					break;
				case 3:
					{
						::PostCmd(CMD_NORMAL + 91);
						g_objHero.SetLastDialogPara(m_pInfo->idUser);
					}
					break;
				case 4:
					{
						::PostCmd(CMD_NORMAL + 92);
						g_objHero.SetLastDialogPara(m_pInfo->idUser);
					}
					break;
				case 5:
					{
						::PostCmd(CMD_NORMAL + 93);
						g_objHero.SetLastDialogPara(m_pInfo->idUser);
					}
					break;
				case 6:
					{
						::PostCmd(CMD_NORMAL + 103);
						g_objHero.SetLastDialogPara(m_pInfo->idUser);
					}
					break;
				case 7:
					{
						::PostCmd(CMD_NORMAL + 104);
						g_objHero.SetLastDialogPara(m_pInfo->idUser);
					}
					break;
			}
		}
		break;
	case actionAddMedal:
		{
			pPlayer->AddMedaleTitle(m_pInfo->dwData);
			::PostCmd(CMD_NORMAL + 94);
		}
		break;
	case actionAddHonorTitle:
		{
			pPlayer->AddHororTitle(m_pInfo->dwData);
			::PostCmd(CMD_NORMAL + 95);
		}
		break;
	case actionTeacherApply:
		{
			CPlayer* pTeacher = g_objPlayerSet.GetPlayer(m_pInfo->dwData);
			if (pTeacher)
			{
				g_objHero.SetTeacher(m_pInfo->dwData, pTeacher->GetName());
				::PostCmd(CMD_NORMAL + 102);
			}
		}
		break;
	}
}
