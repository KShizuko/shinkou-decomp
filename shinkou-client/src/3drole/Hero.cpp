#include "basefunc.h"
#include "3DGameMap.h"
#include "GameMsg.h"
#include "Hero.h"
#include "GamePlayerSet.h"
#include "GameDataSet.h"
#include "AllMsg.h"
#include "MsgAllot.h"
#include "ImgNumCounter.h"
#include "3DRoleData.h"
#include "Pet.h"
#include "NetCmd.h"
#include "Shop.h"
extern UINT g_uStatus;

CHero g_objHero;

CHero::CHero()
{
	m_nType = MAP_HERO;

	m_dwMoney		=0;
	m_timeDie		=0;
	m_timeGhost		=0;
	m_idAccount		=ID_NONE;

	m_posAlign.x	=-1;
	m_posAlign.y	=-1;

	m_nPkMode = PKMODE_FREE;
	m_dwTimeAction72 = 0;

	m_setFriend.clear();
	m_nHeightCanJump = 200;

	for (int i=0; i<_MAX_EQUIPMENT; i++)
		m_pEquipment[i] = NULL;

	m_dwXpStartTime = (DWORD)-1;
	this->ResetXpFullTime();

	m_setSingleHandWeaponSkill.clear();
	m_setDoubleHandWeaponSkill.clear();
	m_setOtherWeaponSkill.clear();
	m_bMagicAttackBusy = false;
	this->CreateLevelExp();
	m_bFriendQueryBusy = false;
	m_idFriendQuery = ID_NONE;
	m_bFriendQueryReturn = false;
	strcpy(m_szSyndicateAnnounce, "NULL");
	this->SetRoleType(_ROLE_HERO);
	m_dwTimeSynWarReportLastFlash = ::TimeGet();

	memset(m_szWanted, 0L, sizeof(m_szWanted));
	memset(m_szPoliceWanted, 0L, sizeof(m_szPoliceWanted));
	m_dwBeginUseTransformMagicTime = ::TimeGet();

	m_dwTransformBegin = ::TimeGet();
	m_dwTransformDuration = 0;
	m_dwLastBump = 0;
	m_bShowAbortTransformDialog = false;
	m_nSynListIndex = -1;
	m_dwKoXpAdd = 0;
	m_bChargeUp = false;

	m_dwLastTalk = 0;
	m_idWhoAttackMe	=	ID_NONE;
	m_idMyTarget	=	ID_NONE;
	m_idSpecialTarget	=	ID_NONE;
	m_idFriendLastApply =	ID_NONE;
	strcpy(m_szActionMessageBox, "");
	strcpy(m_szFriendLastApplyInfo, "");
	strcpy(m_szFriendLastAcceptInfo, "");
	m_idTaskDialog = ID_NONE;

	m_idLastSynAlly	= ID_NONE;
	strcpy(m_szLastSynAllyName, "");
	strcpy(m_szSyndicateAnnounceLogin, "");
	m_bShowHpBar = true;
	m_dwRemainTime = 0;
	m_dwRemainTimeBegin = ::TimeGet();
	m_dwReserved0 = 0;
	m_bTaskDialogOpen = false;
	m_bTradeLeft = false;
	m_bShopLeft = false;
	this->ResetStudentInfo();
}

CHero::~CHero()
{
	this->Reset();
}

void CHero::Init(void)
{
	m_nType = MAP_HERO;

	m_dwMoney		=0;
	m_timeDie		=0;
	m_timeGhost		=0;
	m_idAccount		=ID_NONE;

	m_posAlign.x	=-1;
	m_posAlign.y	=-1;

	m_nPkMode = PKMODE_FREE;

	m_setFriend.clear();
	m_nHeightCanJump = 200;

	for (int i=0; i<_MAX_EQUIPMENT; i++)
		m_pEquipment[i] = NULL;

	m_dwXpStartTime = (DWORD)-1;
	this->ResetXpFullTime();

	m_setSingleHandWeaponSkill.clear();
	m_setDoubleHandWeaponSkill.clear();
	m_setOtherWeaponSkill.clear();
	m_bMagicAttackBusy = false;
	m_bFriendQueryBusy = false;
	m_idFriendQuery = ID_NONE;
	m_bFriendQueryReturn = false;
	strcpy(m_szSyndicateAnnounce, "NULL");
	this->SetRoleType(_ROLE_HERO);
	m_dwTimeSynWarReportLastFlash = ::TimeGet();

	memset(m_szWanted, 0L, sizeof(m_szWanted));
	memset(m_szPoliceWanted, 0L, sizeof(m_szPoliceWanted));
	this->SetData(CPlayer::_PLAYER_CURRENTLIFE, 0);
	m_bTaskDialogOpen = false;
	m_bTradeLeft = false;
	m_bShopLeft = false;
	this->ResetStudentInfo();
}

void CHero::Reset()
{
	this->ClearFriendList();
	this->ClearEnemyList();
	this->DestroyWeaponSkill();
	this->ClearItem();
	this->DestroyMagicSet();
	this->ClearSynWarReport();
	g_objPlayerSet.DelAllPlayer();
	m_objTeam.Destroy();

	this->Init();
	memset(&m_infoPlayer, 0L, sizeof(m_infoPlayer));
	strcpy(m_szCryOut, "");
	const DWORD MaxPhysicalForce = 100;
	m_infoPlayer.dwMaxPhysicalForce = MaxPhysicalForce;
	this->ClearSynMember();
	m_bShowAbortTransformDialog = false;
	this->m_objEffect.Clear();
	this->m_objDiceManager.Close(false);
	::PostCmd(CMD_RESET);
	m_objCheck.Reset();
	m_idWhoAttackMe	=	ID_NONE;
	m_idMyTarget	=	ID_NONE;
	m_idSpecialTarget	=	ID_NONE;

	this->ClearPet();
	m_objDummy.ClearEquipment();
	m_Info.usHair = ID_NONE;
	m_Info.usFace = ID_NONE;
	m_Info.idLWeaponType = ID_NONE;
	m_Info.idRWeaponType = ID_NONE;
	m_Info.idArmorType = ID_NONE;
	m_Info.idArmetType = ID_NONE;
	m_Info.idMountType = ID_NONE;
	m_infoPlayer.setMedal.clear();
	m_infoPlayer.setHonorTitle.clear();

	m_idFriendLastApply =	ID_NONE;
	strcpy(m_szActionMessageBox, "");
	strcpy(m_szFriendLastApplyInfo, "");
	strcpy(m_szFriendLastAcceptInfo, "");
	strcpy(m_szSyndicateAnnounceLogin, "");
	m_dwRemainTime = 0;
	m_dwRemainTimeBegin = ::TimeGet();
	m_infoPlayer.idShowSyndicate = ID_NONE - 1;
	m_dwTimeAction72 = 0;
	m_bTaskDialogOpen = false;
	m_bTradeLeft = true;
	m_bShopLeft = false;
	this->ResetStudentInfo();
}

void CHero::Walk(int nPosX, int nPosY)
{
	this->StopCutMeat();
	this->StopChargeUp();
	int nCommandType = this->GetCommandType();
	if(nCommandType == _COMMAND_ATTACK ||
		nCommandType == _COMMAND_ACTION ||
		nCommandType == _COMMAND_EMOTION ||
		nCommandType == _COMMAND_WOUND ||
		nCommandType == _COMMAND_DEFEND)
		this->ResetActionData();

	if(this->GetCommandType() == _COMMAND_ATTACK)
		this->ResetActionData();
	if(m_objBoothManager.IsActive())
		return;
	extern UINT	g_uStatus;
	if (_STATUS_NORMAL != g_uStatus)
		return;

	this->AbortIntone();
	if (this->IsDead() && !this->TestStatus(USERSTATUS_GHOST))
		return;

	CCommand* pcmdNow	=this->GetCommand();
	if(_COMMAND_WALK == pcmdNow->iType)
	{
		if(nPosX ==  pcmdNow->posTarget.x &&
				nPosY ==  pcmdNow->posTarget .y)
			return;
	}

	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(nPosX, nPosY);
	if ((pPlayer && !pPlayer->IsDead()))
		return;

	CCommand cmd;
	cmd.iType			=_COMMAND_WALK;
	cmd.iStatus			=_CMDSTATUS_BEGIN;
	cmd.posTarget.x		=nPosX;
	cmd.posTarget.y		=nPosY;

	this->SetCommand(&cmd);
}

void CHero::Run(int nPosX, int nPosY)
{
	this->StopCutMeat();
	this->StopChargeUp();
	int nCommandType = this->GetCommandType();
	if(nCommandType == _COMMAND_ATTACK ||
		nCommandType == _COMMAND_ACTION ||
		nCommandType == _COMMAND_EMOTION ||
		nCommandType == _COMMAND_WOUND ||
		nCommandType == _COMMAND_DEFEND)
		this->ResetActionData();
	if(this->GetCommandType() == _COMMAND_ATTACK)
		this->ResetActionData();
	if(m_objBoothManager.IsActive())
		return;
	extern UINT	g_uStatus;
	if (_STATUS_NORMAL != g_uStatus)
		return;

	this->AbortIntone();
	if (this->IsDead())
	{
		if (this->TestStatus(USERSTATUS_GHOST))
			this->Walk(nPosX, nPosY);

		return;
	}

	CCommand* pcmdNow	=this->GetCommand();
	if(_COMMAND_RUN == pcmdNow->iType)
	{
		if(nPosX ==  pcmdNow->posTarget.x &&
				nPosY ==  pcmdNow->posTarget .y)
			return;
	}

	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(nPosX, nPosY);
	if (pPlayer && !pPlayer->IsDead())
		return;

	CCommand cmd;
	cmd.iType			=_COMMAND_RUN;
	cmd.iStatus			=_CMDSTATUS_BEGIN;
	cmd.posTarget.x		=nPosX;
	cmd.posTarget.y		=nPosY;

	this->SetCommand(&cmd);
}

void CHero::Direction(int nPosX, int nPosY)
{
	if (this->IsDead() && !this->TestStatus(USERSTATUS_GHOST))
		return;

	CMyPos posTarget;
	posTarget.x	=nPosX;
	posTarget.y	=nPosY;

	int nDir	=this->GetDir(posTarget);
	this->SetDir(nDir);

	CMyPos posHero;
	this->GetPos(posHero);

	CMsgAction msg;
	if (msg.Create(this->GetID(), posHero.x, posHero.y, nDir, actionChgDir))
		msg.Send();
}

void CHero::Reject(int nType)
{
	char szMsg[64]="ERROR";
	char szName[64]="ERROR";

	switch(nType)
	{
	case REJECT_FRIEND:
		strcpy(szMsg, "a");
		strcpy(szName, this->GetNameFriendLastApply());
		break;
	case REJECT_TRADE:
		strcpy(szMsg, "b");
		strcpy(szName, this->m_objTrade.GetLastApplyPlayerName());
		break;
	case REJECT_TEAM:
		strcpy(szMsg, "c");
		strcpy(szName, this->GetTeamApplyerName());
		break;
	default:
		return;
	}
	if(strlen(szName) >= _MAX_NAMESIZE)
		return;
	this->Talk(szName, szMsg, NULL, 0xffffffff, _TXTATR_REJECT);
}
void CHero::SetSyndicateAnnounceLogin(char* pszWord, BOOL bSend)
{
	if(!pszWord)
		return;
	if(bSend)
	{
		this->Talk(this->GetName(), pszWord, NULL, 0xffffffff, _TXTATR_SYNANNOUNCEL, _TXT_NORMAL);
		return;
	}
	strcpy(m_szSyndicateAnnounceLogin, pszWord);
	::PostCmd(CMD_FLASH_SYNDICATE_WORD);
}
void CHero::Talk(const char* pszTarget, const char* pszWords, const char* pszEmotion,
				 DWORD dwColor, unsigned short unAttribute, unsigned short unStyle)
{
	if (!pszTarget || !pszWords)
		return;

	if (this->IsGhost())
		unAttribute = _TXTATR_GHOST;

	if (pszWords[0] == '/')
	{
		const char* pszCmdLine = pszWords+1;

		char szCmd[256] = "";

		if (1 == sscanf(pszCmdLine, "%s", szCmd))
		{
			if (0 == stricmp(szCmd, "scrshot"))
			{
				char szFile[256] = "";
				if (2 == sscanf(pszCmdLine, "%s %s", szCmd, szFile))
				{
					CMyBitmap::ScreenShot(szFile);
					return;
				}
			}

			if (0 == strcmp(szCmd, "开除"))
			{
				char szName[256] = "";
				if (2 == sscanf(pszCmdLine, "%s %s", szCmd, szName))
				{
					CNetCmd::SynFireMember(szName);
					return;
				}
			}
			if (0 == strcmp(szCmd, "sprite"))
			{
				DWORD dwLook, dwLevel;
				if (3 == sscanf(pszCmdLine, "%s %u %u", szCmd, &dwLook, &dwLevel))
					g_objHero.SetSprite(dwLook, dwLevel);
			}
			if(0 == stricmp(szCmd, "setmantle"))
			{
				DWORD dwMantle;
				if (2 == sscanf(pszCmdLine, "%s %d", szCmd, &dwMantle))
					g_objHero.SetMantle(dwMantle);
			}
			if (0 == stricmp(szCmd, "setmount"))
			{
				DWORD dwMount;
				if (2 == sscanf(pszCmdLine, "%s %d", szCmd, &dwMount))
				{
					g_objHero.SetMount(dwMount);
				}
			}
			if (g_objHero.IsPM() && 0 == stricmp(szCmd, "cutmeat") && g_objHero.CanCutMeat())
				g_objHero.CHero::ReplaceStatus(USERSTATUS_CUTMEAT);
			if(0 == stricmp(szCmd, "Add"))
			{
				char szIndex[256];
				if (2 == sscanf(pszCmdLine, "%s %s", szCmd, szIndex))
				{
					g_objHero.m_objEffect.Add(szIndex, false, 0);
				}
			}
#ifdef _ANALYSIS_ON
			if(0 == stricmp(szCmd, "analysis"))
			{
				g_bShowAnalysisInfo = !g_bShowAnalysisInfo;
			}
#endif
		}
	}
	if (_TXTATR_ACTION == unAttribute)
	{
		CONST DWORD INTERVAL_TALK = 5000;

		DWORD dwTimeNow = ::TimeGet();
		if (dwTimeNow - m_dwLastTalk > INTERVAL_TALK)
		{
			m_dwLastTalk = dwTimeNow;

			CMsgTalk msg;
			if (msg.Create((char*)this->GetName(), (char*)pszTarget, (char*)pszWords, (char*)pszEmotion, dwColor, unAttribute, unStyle))
				msg.Send();
		}
	}
	else
	{
		CMsgTalk msg;
		if (msg.Create((char*)this->GetName(), (char*)pszTarget, (char*)pszWords, (char*)pszEmotion, dwColor, unAttribute, unStyle))
			msg.Send();
	}

	g_objGameMsg.AddMsg((char*)this->GetName(), (char*)pszTarget, (char*)pszEmotion, (char*)pszWords, dwColor, unStyle, unAttribute, ::SysTimeGet());

	if (unAttribute != _TXTATR_ACTION &&
			unAttribute != _TXTATR_PRIVATE &&
			unAttribute != _TXTATR_REJECT &&
			unAttribute != _TXTATR_SYNANNOUNCEG &&
			unAttribute != _TXTATR_SYNANNOUNCEL)
		this->Say(pszWords);
}

void CHero::Talk(CPlayer* pTarget, const char* pszWords, const char* pszEmotion,
				 DWORD dwColor, unsigned short unAttribute, unsigned short unStyle)
{
	if (!pszWords)
		return;

    char szSender[256];
	strcpy (szSender, this->GetName());

	char szTarget[256];
	const OBJID idEveryOne = 100026;
	if (!pTarget)
        strcpy(szTarget, g_objGameDataSet.GetStr(idEveryOne));
	else
		strcpy(szTarget, pTarget->GetName());

	this->Talk(szTarget, pszWords, pszEmotion, dwColor, unAttribute, unStyle);
}

BOOL CHero::CanPk(CPlayer* pTarget)
{
	if (!pTarget)
		return false;

	if (!pTarget->IsNpc() && g_objHero.GetEnemy(pTarget->GetID()))
		return true;

	switch(m_nPkMode)
	{
		case PKMODE_SYNDICATE:
			{
				if (!pTarget->IsNpc())
				{
					if (this->GetDistance(pTarget) == 1)
					{
						if(this->GetSyndicate() == ID_NONE)
						{
							return true;
						}
						else if(this->GetSyndicate() == pTarget->GetSyndicate())
						{
							const OBJID idCanNotPk = 100027;
							g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idCanNotPk));
							return false;
						}
					}
				}
			}
		break;
		case PKMODE_ARRESTMENT:
			{
				if (!pTarget->IsNpc() && !pTarget->IsBaddy())
				{
					if (this->GetDistance(pTarget) == 1)
					{
						const OBJID idCanNotPk = 100027;
						g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idCanNotPk));
					}
					return false;
				}
				if (pTarget->IsPet() && !pTarget->IsBaddy())
				{
					if (this->GetDistance(pTarget) == 1)
					{
						const OBJID idCanNotPk = 100027;
						g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idCanNotPk));
					}
					return false;
				}
			}
			break;
		case PKMODE_MONSTERONLY:
			{
				if (!pTarget->IsNpc())
				{
					if (this->GetDistance(pTarget) == 1)
					{
						const OBJID idCanNotPk = 100027;
						g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idCanNotPk));
					}
					return false;
				}
			}
			break;

		case PKMODE_TMEXCLUDE:
			{
				if (this->IsTeamMember(pTarget->GetID()))
				{
					if (this->GetDistance(pTarget) == 1)
					{
						const OBJID idCanNotPkTeamMember = 100072;
						g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idCanNotPkTeamMember));
					}
					return false;
				}

				if (0 == strcmp(this->GetMate(), pTarget->GetName()))
					return false;
			}
			break;

		default:
			break;
	}

	return true;
}

void CHero::TeamFollow()
{
	this->AbortIntone();
	TeamMemberInfo* pInfo = this->GetTeamMemberInfo(0);
	if(!pInfo)
		return;
	if(pInfo->id == this->GetID())
		return;
	CPlayer* pTarget = g_objPlayerSet.GetPlayer(pInfo->id);
	if(!pTarget)
		return;
	CCommand cmd;
	cmd.iType		=_COMMAND_TEAMFOLLOW;
	cmd.iStatus		=_CMDSTATUS_BEGIN;
	cmd.idTarget	=pTarget->GetID();
	int nAmount = this->GetTeamMemberAmount();
	for(int i = 0; i < nAmount; i ++)
	{
		TeamMemberInfo* pInfo = this->GetTeamMemberInfo(i);
		if(pInfo && pInfo->id == this->GetID())
		{
			cmd.dwData = i;
			break;
		}
	}

	CMyPos posTarget;
	pTarget->GetPos(posTarget);
	cmd.posTarget.x = m_Info.posMap.x - posTarget.x;
	cmd.posTarget.y = m_Info.posMap.y - posTarget.y;

	cmd.nDir	=this->GetDir(posTarget);

	this->SetCommand(&cmd);
}
void CHero::CutMeat(CPlayer* pTarget, BOOL bForced)
{
	if(!this->CanCutMeat())
		return;
	this->StopCutMeat();
	if(!pTarget)
		return;
	if(!pTarget->IsNpc())
	{
		CMyPos posHero;
		this->GetPos(posHero);
		if(!g_objGameMap.IsPkRegion(posHero))
		{
			g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(100157));
			return;
		}
	}
	this->AbortIntone();
	if(this->IsDead())
		return;

	CCommand cmd;
	cmd.iType		=_COMMAND_APPROACH;
	cmd.iStatus		=_CMDSTATUS_BEGIN;
	cmd.idTarget	=pTarget->GetID();
	this->SetCommand(&cmd);
}
void CHero::LockAttack (CPlayer* pTarget, BOOL bForced, BOOL bMove)
{
	this->StopCutMeat();
	if (!pTarget)
		return;
	if (!pTarget->IsNpc())
	{
		CMyPos posHero;
		this->GetPos(posHero);
		if (!g_objGameMap.IsPkRegion(posHero))
		{
			const OBJID idStr = 100157;
			g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idStr));
			return;
		}
	}
	if(this->HaveBow())
	{
		if(this->GetLWeapon() == ID_NONE)
		{
			OBJID idArrowType = (this->GetRWeapon()/1000%1000 == 501) ? _DART : _ARROW;
			int nAmount = this->GetItemAmount();
			for(int i = 0; i < nAmount; i ++)
			{
				CItem* pItem = this->GetItemByIndex(i);
				if(pItem && pItem->GetTypeID() == idArrowType)
				{
					this->UseItem(pItem->GetID());
					break;
				}
			}
			if(this->GetLWeapon() == ID_NONE)
			{
				const OBJID idStr = 100140;
				g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idStr));
			}
			return;
		}
	}

	if (g_objGameMap.GetType() & MAPTYPE_BOOTH_ENABLE)
		return;
	this->AbortIntone();

	if (this->IsDead() || pTarget->IsDead())
		return;

	if (!this->CanPk(pTarget))
	{
		CMyPos posTarget;
		pTarget->GetPos(posTarget);

		int nDir = this->GetDir(posTarget);
		posTarget.x -= _DELTA_X[nDir];
		posTarget.y -= _DELTA_Y[nDir];

		this->Walk(posTarget.x, posTarget.y);
	}
	else
	{
		const OBJID idGuard = 100028;
		if (pTarget->IsNpc() && strstr(pTarget->GetName(), g_objGameDataSet.GetStr(idGuard)))
		{
			if (!(bForced && PKMODE_FREE == this->GetPkMode()))
			{
				const OBJID idCanNotPkGuard = 100029;
				g_objGameMsg.AddMsg(_TXTATR_SYSTEM, g_objGameDataSet.GetStr(idCanNotPkGuard));
				return;
			}
		}

		if (pTarget->IsPlayer() &&
				this->GetSydicateID() != ID_NONE &&
					pTarget->GetSydicateID() == this->GetSydicateID() &&
						!bForced)
		{
			OBJID idStr = 100126;
			g_objGameMsg.AddMsg(_TXTATR_SYSTEM, g_objGameDataSet.GetStr(idStr));
			return;
		}
		{
			CCommand cmd;
			cmd.iType		=_COMMAND_LOCKATK;
			cmd.iStatus		=_CMDSTATUS_BEGIN;
			cmd.idTarget	=pTarget->GetID();
			this->SetCommand(&cmd);

			m_bFirstAtk = true;
		}
	}
}

void  CHero::LockBooth(CPlayer* pTarget)
{
	this->StopCutMeat();
	if (!pTarget)
		return;
	BOOL bEnable = true;
	if (this->GetLev() < 60 && pTarget->GetLook() == 100)
		bEnable = false;
	if (this->GetLev() < 40 && (pTarget->GetLook() == 100 || pTarget->GetLook() == 101))
		bEnable = false;
	if (this->GetLev() < 20 && (pTarget->GetLook() == 100 || pTarget->GetLook() == 101 || pTarget->GetLook() == 102))
		bEnable = false;
	if (!bEnable)
		return;
	CCommand cmd;
	cmd.iType		=_COMMAND_LOCKBOOTH;
	cmd.iStatus		=_CMDSTATUS_BEGIN;
	cmd.idTarget	=pTarget->GetID();
	cmd.nDir		=pTarget->GetDir();
	this->SetCommand(&cmd);
}

BOOL CHero::CanBooth(CPlayer* pTarget)
{
	if(this->m_objBoothManager.IsActive())
		return false;
	if(!pTarget)
		return false;
	CMyPos posTarget;
	pTarget->GetPos(posTarget);
	int nDir = pTarget->m_pIRoleView->GetVariable(_VAR_DIR);
	CMyPos posBooth;
	posBooth.x = posTarget.x + _DELTA_X[nDir]*2;
	posBooth.y = posTarget.y + _DELTA_Y[nDir]*2;
	CPlayer* pPlayer=g_objPlayerSet.GetPlayer(posBooth.x, posBooth.y);
	CMyPos posHero;
	this->GetPos(posHero);
	if(posHero.x == posBooth.x && posHero.y == posBooth.y)
		return false;
	if(pPlayer)
		return false;
	return true;
}

void CHero::Emotion	(int nEmotionType, CPlayer* pTarget)
{
	this->StopCutMeat();
	if (this->IsDead())
		return;

	this->AbortIntone();
	if (nEmotionType == _ACTION_DANCE1 &&
			(m_pEquipment[ITEMPOSITION_WEAPONR-1] || m_pEquipment[ITEMPOSITION_WEAPONL-1]))
	{
		const OBJID idCanNotDanceWithWeapon = 100030;
		g_objGameMsg.AddMsg(_TXTATR_SYSTEM, g_objGameDataSet.GetStr(idCanNotDanceWithWeapon));
		return;
	}

	CCommand cmd;
	cmd.iType		=_COMMAND_EMOTION;
	cmd.iStatus		=_CMDSTATUS_BEGIN;
	cmd.nData		=nEmotionType;

	if (pTarget)
	{
		CMyPos posTarget;
		pTarget->GetPos(posTarget);

		cmd.nDir	=this->GetDir(posTarget);
	}
	else
		cmd.nDir	=this->GetDir();

	this->SetCommand(&cmd);

	if (_ACTION_COOLPOSE == nEmotionType)
	{
		if (this->IsAllEquipmentNonsuch())
			this->AddProfessionalCoolposEffect(this->GetProfession(), true);
		else
		{
			if ((this->GetArmor()%10) == 9)
				this->AddProfessionalCoolposEffect(this->GetProfession(), false);
		}
	}
}

void CHero::Stop(void)
{
	CCommand cmd;
	cmd.iType		=_COMMAND_STOP;
	cmd.iStatus		=_CMDSTATUS_BEGIN;

	this->SetCommand(&cmd);
}

int nAcxcount = 0;
DWORD CHero::SetCommand(CCommand* pCommand)
{
	if (!pCommand)
		return false;

	if(this->IsMoving() && _COMMAND_ATTACK == pCommand->iType)
		return 1;
	if(pCommand->iType == _COMMAND_INTONE || pCommand->iType == _COMMAND_EMOTION || pCommand->iType == _COMMAND_ACTION)
	{
		if(((pCommand->nData == _ACTION_BRUISE0) || (pCommand->nData == _ACTION_DODGE0)) && (this->m_Info.cmdProc.iType == _COMMAND_EMOTION) &&
			(m_Info.cmdProc.nData == 500 || m_Info.cmdProc.nData == 501))
			return 1;
	}
	if (_COMMAND_STANDBY != pCommand->iType)
	{
		if(_COMMAND_ATTACK == m_Info.cmdProc.iType ||
			_COMMAND_SHOOT == m_Info.cmdProc.iType ||
			_COMMAND_WOUND == m_Info.cmdProc.iType||
			_COMMAND_DEFEND == m_Info.cmdProc.iType ||
			_COMMAND_ACTION == m_Info.cmdProc.iType)

		{
			if(pCommand->iType == _COMMAND_WALK ||
				pCommand->iType == _COMMAND_RUN ||
				pCommand->iType == _COMMAND_JUMP)
				this->ResetActionData();
		}

		if (_COMMAND_STANDBY == m_Info.cmdProc.iType
				|| _COMMAND_EMOTION == m_Info.cmdProc.iType
				|| _COMMAND_INTONE == m_Info.cmdProc.iType)
			this->ResetActionData();

		if (_CMDSTATUS_ACCOMPLISH == m_Info.cmdProc.iStatus)
		{
			if (_ACTION_STANDBY == m_Info.iActType
				    || _ACTION_ALERT == m_Info.iActType
					|| _ACTION_REST1 == m_Info.iActType
					|| _ACTION_REST2 == m_Info.iActType
					|| _ACTION_REST3 == m_Info.iActType)
				this->ResetActionData();
		}

		if (_COMMAND_DIE == pCommand->iType)
			this->ResetActionData();
	}

	if(pCommand->iType == _COMMAND_EMOTION)
	{
		if(pCommand->nData == 500)
		{
			nAcxcount ++;
		}
	}

	memcpy(&(m_Info.cmdProc), pCommand, sizeof(CCommand));
	return 1;
}

BOOL CHero::ProcessCommand(void)
{
	int iPosX, iPosY;
	this->GetPos(iPosX, iPosY);
	if(_COMMAND_JUMP == m_Info.cmdProc.iType)
	{
		if(_CMDSTATUS_BEGIN == m_Info.cmdProc.iStatus)
		{
			CMsgAction msg;
			if(msg.Create(this->GetID(), iPosX, iPosY, m_Info.cmdProc.nDir, actionJump, m_Info.cmdProc.posTarget.x, m_Info.cmdProc.posTarget.y, m_Info.cmdProc.dwData))
 				msg.Send();
		}
	}

	if(_COMMAND_EMOTION == m_Info.cmdProc.iType)
	{
		if(_CMDSTATUS_BEGIN == m_Info.cmdProc.iStatus && m_Info.cmdProc.bHeroSendMsg)
		{
			CMsgAction	msg;
			if(msg.Create(this->GetID(), iPosX, iPosY, m_Info.cmdProc.nDir, actionEmotion, m_Info.cmdProc.nData))
				msg.Send();
		}
	}

	if(_COMMAND_ATTACK == m_Info.cmdProc.iType)
	{
		if(_CMDSTATUS_BEGIN == m_Info.cmdProc.iStatus)
		{
			CMsgInteract msg;
			if(msg.Create(INTERACT_ATTACK, this->GetID(), m_Info.cmdProc.idTarget, iPosX, iPosY))
				msg.Send();
		}
	}

	if(_COMMAND_SHOOT == m_Info.cmdProc.iType)
	{
		if(_CMDSTATUS_BEGIN == m_Info.cmdProc.iStatus)
		{
			m_Info.cmdProc.iType = _COMMAND_ATTACK;
			CMsgInteract msg;
			if(msg.Create(INTERACT_SHOOT, this->GetID(), m_Info.cmdProc.idTarget, m_Info.cmdProc.dwData))
			{
				msg.Send();
				CMagicEffect* pEffect = CMagicEffect::CreateNewArrow(this->GetID(), m_Info.cmdProc.idTarget, m_Info.cmdProc.nData);
				g_objGameMap.AddMagicEffect(pEffect);
			}
		}
	}

	if(_COMMAND_RUSHATK == m_Info.cmdProc.iType)
	{
		if(_CMDSTATUS_BEGIN == m_Info.cmdProc.iStatus)
		{
			CMsgInteract msg;
			if(msg.Create(INTERACT_RUSHATK, this->GetID(), m_Info.cmdProc.idTarget, iPosX, iPosY, m_Info.cmdProc.posTarget.x, m_Info.cmdProc.posTarget.y, m_Info.cmdProc.idTarget))
				msg.Send();
		}
	}

	BOOL bAcomplished	=CRole::ProcessCommand();
	this->GetPos(iPosX, iPosY);

	switch(this->GetActionType())
	{
	case _ACTION_PICKUP:
		{
			CMsgMapItem msg;
			if(msg.Create(m_Info.cmdProc.idTarget, iPosX, iPosY))
				msg.Send();
		}
		break;

	case _ACTION_BUMP:
		{
			CONST int MAGIC_BUMP = 1051;
			CMagic* pMagic = this->GetMagic(MAGIC_BUMP);
			if (pMagic)
			{
				int nDir = this->GetDir();
				CMsgInteract msg;
				OBJID idUser = this->GetID();
				unsigned short usMagicType = MAGIC_BUMP;
				OBJID idTarget = 0;
				int nPosX = iPosX;
				int nPosY = iPosY;

				ENCODE_MAGICATTACK(idUser, usMagicType, nDir, nPosX, nPosY)

				IF_SUC (msg.Create( INTERACT_MAGICATTACK,
									idUser,
									nDir,
									nPosX,
									nPosY,
									usMagicType,
									pMagic->m_infoMagicType.dwLevel,
									nDir))
					msg.Send();
			}
		}
		break;

	case _ACTION_WALKL:
	case _ACTION_WALKR:
		{
			CMsgWalk msg;
			if(msg.Create(this->GetID(),this->GetDir()+8*::RandGet(31)))
				msg.Send();
		}
		break;

	case _ACTION_RUNL:
	case _ACTION_RUNR:
		{
			CMsgWalk msg;
			if(msg.Create(this->GetID(),this->GetDir()+8*::RandGet(31), m_Info.nNextStep))
				msg.Send();
		}
		break;
	}

	if (m_Info.cmdProc.iType == _COMMAND_APPROACH &&
			m_Info.cmdProc.iStatus == _CMDSTATUS_ACCOMPLISH)
	{
		CMyPos posHero;
		this->GetPos(posHero);
		if (!this->IsMoving())
			this->ResetActionData();
		CMsgAction msg;
		if (msg.Create(this->GetID(), posHero.x, posHero.y, this->GetDir(), actionChgDir))
			msg.Send();
		CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_Info.cmdProc.idTarget, true);
		if (pPlayer && pPlayer->TestStatus(USERSTATUS_DIE) && !pPlayer->TestStatus(0x00000800))
		{
			CMyPos posTarget;
			pPlayer->GetPos(posTarget);
			g_objHero.Direction(posTarget.x, posTarget.y);
			CMsgInteract msgInteract;
			if (msgInteract.Create(INTERACT_CUTMEAT, this->GetID(), m_Info.cmdProc.idTarget, posHero.x, posHero.y))
				msgInteract.Send();
			this->SetCutMeat();
		}
	}
	if (this->GetLastCommand() == _COMMAND_LOCKBOOTH &&
			this->GetCommandStatus() == _CMDSTATUS_ACCOMPLISH)
	{
		CMyPos posHero;
		this->GetPos(posHero);
		this->m_objBoothManager.Open();
		CMsgAction msg;
		if (msg.Create(this->GetID(), posHero.x, posHero.y, this->GetDir(), actionChgDir))
			msg.Send();
	}
	if (this->GetLastCommand() == _COMMAND_LOCKATK &&
			this->GetCommandStatus() == _CMDSTATUS_ACCOMPLISH)
	{
		if(!this->HaveBow())
		{
			CMsgInteract msg;
			if (msg.Create(INTERACT_ATTACK, this->GetID(), m_Info.cmdProc.idTarget, iPosX, iPosY))
				msg.Send();
		}
		else
		{
			CMsgInteract msg;
			if(msg.Create(INTERACT_SHOOT, this->GetID(), m_Info.cmdProc.idTarget, m_Info.cmdProc.dwData))
				msg.Send();
		}
	}

	return bAcomplished;
}

void CHero::SetAlignPos(int nPosX, int nPosY)
{
	CMyPos posHeroAlign	=g_objHero.GetAlignPos();
	g_objPlayerSet.ProcessManager(posHeroAlign.x, posHeroAlign.y);
	g_objGameMap.ProcessManager();
	m_posAlign.x	=nPosX;
	m_posAlign.y	=nPosY;
	g_objGameMap.ProcessRegion(m_posAlign);
}

DWORD	CHero::GetDef()
{
	float fDef = 0.0f;
	fDef += this->GetHealth()*0.5f;

	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		if(m_pEquipment[i])
		{
			fDef += m_pEquipment[i]->GetDefense();
		}
	}

	fDef += 0.5f ;
	return fDef;
}
DWORD	CHero::GetMagicDef()
{
	float fDef = 0.0f;
	switch(this->GetProfessionSort())
	{
	case PROFSORT_SOLDIER:
		fDef += this->GetHealth()*0.5f;
		break;

	case PROFSORT_ARCHER:
		fDef += this->GetSoul()*0.5f;
		break;

	case PROFSORT_MAGICIAN:
		fDef += this->GetSoul()*0.5f;
		break;
	}

	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		if(m_pEquipment[i])
		{
			fDef += m_pEquipment[i]->GetMagicDefence();
		}
	}

	fDef += 0.5f;

	return fDef;
}

DWORD CHero::GetMaxMagicAtk()
{
	float fAtk = 0.0f;
	switch(this->GetProfessionSort())
	{
	case PROFSORT_MAGICIAN:
		fAtk += this->GetSoul()*0.5f;
		break;
	}
	int nAttack = fAtk + 0.5f;
	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		if(m_pEquipment[i])
		{
			nAttack += m_pEquipment[i]->GetMaxMagicAttack();
		}
	}

	return __max(0, nAttack);
}
DWORD CHero::GetMinMagicAtk()
{
	float fAtk = 0.0f;
	switch(this->GetProfessionSort())
	{
	case PROFSORT_MAGICIAN:
		fAtk += this->GetSoul()*0.5f;
		break;
	}
	int nAttack = fAtk + 0.5f;
	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		if(m_pEquipment[i])
		{
			nAttack += m_pEquipment[i]->GetMinMagicAttack();
		}
	}

	return __max(0, nAttack);
}
DWORD	CHero::GetAdditionAtk()
{
	int nAttack = 0;
	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		CItem* pItem = m_pEquipment[i];
		if(pItem && !pItem->TestStatus(_ITEM_STATUS_MAGIC_ADD))
		{
			if ( i + 1 == ITEMPOSITION_SPRITE )
			{
				if ( pItem->GetProfessionRequired() == _SPRITE_ADDITION_PATK )
				{
					nAttack += pItem->GetAmountLimit() ;
				}
			}
			else if(i+1 == ITEMPOSITION_WEAPONR || i+1 == ITEMPOSITION_RINGR ||  i+1 == ITEMPOSITION_SHOES)
				nAttack += m_pEquipment[i]->GetAddition();
		}
	}
	return nAttack;
}
DWORD	CHero::GetAdditionDef()
{
	int nDef = 0;
	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		CItem* pItem = m_pEquipment[i];
		if(pItem && !pItem->TestStatus(_ITEM_STATUS_MAGIC_ADD))
		{
			if ( i + 1 == ITEMPOSITION_SPRITE )
			{
				if ( pItem->GetProfessionRequired() == _SPRITE_ADDITION_PDEF )
				{
					nDef += pItem->GetAmountLimit() ;
				}
			}
			else if(i+1 == ITEMPOSITION_ARMOR || i+1 == ITEMPOSITION_HELMET
					||  i+1 == ITEMPOSITION_NECKLACE || i+1 == ITEMPOSITION_WEAPONL)
				nDef += m_pEquipment[i]->GetAddition();
		}
	}
	return nDef;
}
DWORD	CHero::GetAdditionMAtk()
{
	int nAttack = 0;
	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		CItem* pItem = m_pEquipment[i];
		if(pItem && pItem->TestStatus(_ITEM_STATUS_MAGIC_ADD))
		{
			if ( i + 1 == ITEMPOSITION_SPRITE )
			{
				if ( pItem->GetProfessionRequired() == _SPRITE_ADDITION_MATK )
				{
					nAttack += pItem->GetAmountLimit() ;
				}
			}
			else if(i+1 == ITEMPOSITION_WEAPONR || i+1 == ITEMPOSITION_RINGR ||  i+1 == ITEMPOSITION_SHOES)
				nAttack += m_pEquipment[i]->GetAddition();
		}
	}
	return nAttack;
}
DWORD	CHero::GetAdditionMDef()
{
	int nDef = 0;
	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		CItem* pItem = m_pEquipment[i];
		if(pItem && pItem->TestStatus(_ITEM_STATUS_MAGIC_ADD))
		{
			if ( i + 1 == ITEMPOSITION_SPRITE )
			{
				if ( pItem->GetProfessionRequired() == _SPRITE_ADDITION_MDEF )
				{
					nDef += pItem->GetAmountLimit() ;
				}
			}
			else if(i+1 == ITEMPOSITION_ARMOR || i+1 == ITEMPOSITION_HELMET
						||  i+1 == ITEMPOSITION_NECKLACE || i+1 == ITEMPOSITION_WEAPONL)
				nDef += m_pEquipment[i]->GetAddition();
		}
	}
	return nDef;
}

DWORD CHero::GetMaxAtk()
{
	float fAtk = 0.0f;
	switch(this->GetProfessionSort())
	{
	case PROFSORT_SOLDIER:
		fAtk += this->GetForce()*1.0f;
		break;

	case PROFSORT_ARCHER:
		fAtk += this->GetSpeed()*0.5f;
		break;

	case PROFSORT_MAGICIAN:
		fAtk += this->GetForce()*0.5f;
		break;
	}
	int nAttack = fAtk + 0.5f;

	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		if(m_pEquipment[i])
		{
			nAttack += m_pEquipment[i]->GetMaxAttack();
		}
	}

	return __max(0, nAttack);
}

DWORD CHero::GetMinAtk()
{
	float fAtk = 0.0f;
	switch(this->GetProfessionSort())
	{
	case PROFSORT_SOLDIER:
		fAtk += this->GetForce()*1.0f;
		break;

	case PROFSORT_ARCHER:
		fAtk += this->GetSpeed()*0.5f;
		break;

	case PROFSORT_MAGICIAN:
		fAtk += this->GetForce()*0.5f;
		break;
	}
	int nAttack = fAtk + 0.5f;

	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		if(m_pEquipment[i] && i != ITEMPOSITION_MANTLE-1)
		{
			nAttack += m_pEquipment[i]->GetMinAttack();
		}
	}

	return __max(0, nAttack);
}

DWORD CHero::GetMaxLife()
{
	int nStep = 0;
	switch(this->GetProfessionSort())
	{
	case PROFSORT_SOLDIER:
		nStep = 5;
		break;

	case PROFSORT_ARCHER:
		nStep = 7;
		break;

	case PROFSORT_MAGICIAN:
		nStep = 6;
		break;
	}
	int nLife = (this->GetLev() - 1) * 3 + this->GetHealth() * nStep + 30;
	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		if(m_pEquipment[i])
			nLife += m_pEquipment[i]->GetLife();
	}

	return __max(0, nLife);
}

DWORD CHero::GetMaxMana()
{
	int nStep = 0;
	int nLevStep = 0;
	switch(this->GetProfessionSort())
	{
	case PROFSORT_SOLDIER:
		nStep = 5;
		nLevStep = 3;
		break;

	case PROFSORT_ARCHER:
		nStep = 5;
		nLevStep = 3;
		break;

	case PROFSORT_MAGICIAN:
		nStep = 5;
		nLevStep = 3;
		break;
	}
	int nMaxMana = this->GetSoul() * nStep + (this->GetLev() - 1) * nLevStep;
	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		if(m_pEquipment[i])
			nMaxMana += m_pEquipment[i]->GetMana();
	}
	return __max(0, nMaxMana);
}

void CHero::ReBorn()
{
	if (this->IsMoving())
	{
		const OBJID idCanNotReBorn = 100034;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idCanNotReBorn));
		return;
	}

	if (!this->TestStatus(USERSTATUS_GHOST))
		return;

	CMsgAction msg;
	if (msg.Create(this->GetID(), 0, 0, 0, actionReborn))
		msg.Send();
}

BOOL CHero::ProcessChgMap(void)
{
	if (this->IsDead() || this->IsGhost())
		return false;

	if (_CMDSTATUS_ACCOMPLISH != this->GetCommandStatus())
		return false;
	int nActionType = this->GetActionType();
	if(_ACTION_STANDBY != nActionType &&
		_ACTION_REST1 != nActionType &&
		_ACTION_REST2 != nActionType &&
		_ACTION_REST3 != nActionType &&
		_ACTION_ALERT != nActionType &&
		_ACTION_STANDBY_I != nActionType &&
		_ACTION_FLY_STANDBY != nActionType &&
		_ACTION_FLY_ALERT != nActionType)
		return false;

	CMyPos posHero;
	this->GetPos(posHero);

	int nX[9]={0,1,-1,1,0,1,-1,-1,0};
	int nY[9]={0,1,-1,0,1,-1,1,0,-1};

	for(int i = 0; i < 9; i ++)
	{
		CMyPos posTest;
		posTest.x = posHero.x + nX[i];
		posTest.y = posHero.y + nY[i];

		if (g_objGameMap.GetExitIndex(posTest) >= 0)
		{
			CMsgAction msg;
			IF_SUC (msg.Create (this->GetID(), posHero.x, posHero.y, this->GetDir(), actionChgMap, posTest.x, posTest.y))
			{
				msg.Send();

				g_uStatus = _STATUS_WAITING;
				return true;
			}
		}
	}

	return false;
}

void CHero::ProcessReborn(void)
{
	if (this->IsGhost() && m_timeGhost != 0 && ::TimeGet()-m_timeGhost >= 20*1000)
	{
		m_timeGhost = 0;
	}

	if (this->IsDead() && m_timeDie != 0 && ::TimeGet()-m_timeDie >= 3000)
	{
		m_timeDie = 0;

		CMsgAction msg;
		if (msg.Create(this->GetID(), 0, 0, 0, actionGhost))
			msg.Send();
	}
}

void CHero::Process(void* pInfo)
{
	if (m_bTaskDialogOpen && this->IsMoving())
	{
		m_bTaskDialogOpen = false;
		::PostCmd(CMD_NORMAL + 99);
	}
	if (!m_bTradeLeft && this->IsMoving())
	{
		m_bTradeLeft = true;
		::PostCmd(CMD_NORMAL + 98);
	}
	if (g_objShop.IsActive() && !m_bShopLeft && this->IsMoving())
	{
		m_bShopLeft = true;
		::PostCmd(CMD_NORMAL + 105);
	}
	if (!g_objShop.IsActive())
		m_bShopLeft = false;
	m_Info.bAdjustRun = (this->GetPhysicalForce() == 0);

	m_objCheck.Process();
	CPlayer::Process(pInfo);

	if (::TimeGet() - m_dwTimeAction72 > 600000)
	{
		m_dwTimeAction72 = ::TimeGet();
		CMsgAction msg;
		if (msg.Create(this->GetID(), m_Info.posMap.x, m_Info.posMap.y, this->GetDir(), actionStudentApply))
			msg.Send();
	}

	m_objTeam.Process();
	m_objDummy.ProcessDummy();
	m_objPlayerDummy.ProcessDummy();
	this->ProcessMagicBusy();
	this->ProcessReborn();
	this->ProcessXp();
	this->ProcessChgMap();
	this->ProcessFriend();
	this->ProcessEnemy();
	this->ProcessMousePlayer();
	this->ProcessMagic();
	this->ProcessAbortTransformDialog();
	this->ProcessLifeForeCast();
	m_objDiceManager.Process();

	int nLife = this->GetData(CPlayer::_PLAYER_LIFE);
	int nCurLife = this->GetData(CPlayer::_PLAYER_CURRENTLIFE);
	int nMaxLife = this->GetMaxLife();
	if(nCurLife < nLife)
	{
		if(nMaxLife >= 80)
			nCurLife += nMaxLife/80;
		else
			nCurLife ++;
	}
	if(nCurLife > nLife)
		nCurLife = nLife;
	this->SetData(CPlayer::_PLAYER_CURRENTLIFE, nCurLife);

	this->SetCurLife(::RandGet(INT_MAX));

	int nMana = this->GetMana();
	int nCurMana = this->GetCurMana();
	int nMaxMana = this->GetMaxMana();
	if(nCurMana < nMana)
	{
		if(nMaxMana >= 80)
			nCurMana += nMaxMana/80;
		else
			nCurMana ++;
	}
	if(nCurMana > nMana)
		nCurMana = nMana;
	{
		DWORD dwKey[4] = {::RandGet(INT_MAX), ::RandGet(INT_MAX), ::RandGet(INT_MAX), ::RandGet(INT_MAX)};
		this->m_infoPlayer.dataCurMana.set_key(dwKey, 4);
		this->SetCurMana(nCurMana);
	}
	{
		DWORD dwKey[4] = {::RandGet(INT_MAX), ::RandGet(INT_MAX), ::RandGet(INT_MAX), ::RandGet(INT_MAX)};
		this->m_infoPlayer.dataMana.set_key(dwKey, 4);
		this->SetMana(nMana);
	}
}

void CHero::DoLevelUp()
{
	OBJID idLevelUp = 100035;
	g_objGameMsg.AddMsg(_TXTATR_SYSTEM, g_objGameDataSet.GetStr(idLevelUp));

	CPlayer::DoLevelUp();
	::PostCmd(CMD_LEVELUP);
}

void CHero::AllotPoint(int nForce, int nSpeed, int nHealth, int nSoul)
{
	int nAddPoint = this->GetAddPoint();
	if (nAddPoint <= 0)
		return;

	int nAddSpeed	= (nSpeed - this->GetSpeed());
	int nAddForce	= (nForce - this->GetForce());
	int nAddHealth	= (nHealth - this->GetHealth());
	int nAddSoul	= (nSoul - this->GetOriginalSoul());

	if (nAddSpeed == 0 && nAddForce == 0 && nAddHealth == 0 && nAddSoul == 0)
		return;

	if ((nAddSpeed + nAddForce + nAddHealth + nAddSoul) > nAddPoint)
		return;

	this->SetSpeed(nSpeed);
	this->SetForce(nForce);
	this->SetSoul(nSoul);
	this->SetHealth(nHealth);

	this->SetAddPoint(nAddPoint-(nAddSpeed + nAddForce + nAddHealth + nAddSoul));

	CMsgAllot msg;
	if(msg.Create(nAddForce, nAddSpeed, nAddHealth, nAddSoul))
		msg.Send();
}

void CHero::Show(void* pInfo)
{
	CPlayer::Show(pInfo);
	this->ShowChargeUp();
}

void CHero::ShowXp(void)
{
}

void CHero::ProcessXp(void)
{
}

void CHero::ResetXpFullTime()
{
	this->SetXP(0);
	m_tmXpAdd.Startup(3000);
	m_objEffect.Delete((char*)"CircleUp");
}

BOOL CHero::AddXp(int nXp)
{
	DWORD nNewXp = this->GetXP() + nXp;
	if (nNewXp > 100)
		nNewXp = 100;
	this->SetXP(nNewXp);
	return (int)nNewXp >= 100;
}
void CHero::StopCutMeat()
{
	this->ReplaceStatus(this->GetStatus() & ~USERSTATUS_CUTMEAT);
}
void CHero::SetCutMeat()
{
	this->ReplaceStatus(this->GetStatus() | USERSTATUS_CUTMEAT);
	if (!this->IsMoving())
		this->ResetActionData();
}
void CHero::AddKoCount()
{
}

void CHero::ReplaceStatus(DWORD dwStatus)
{
	if (!this->TestStatus(USERSTATUS_RED))
	{
		if ((dwStatus&USERSTATUS_RED) != 0)
		{
		}
	}

	if (!this->TestStatus(USERSTATUS_DARKRED))
	{
		if ((dwStatus&USERSTATUS_DARKRED) != 0)
		{
		}
	}

	if (this->TestStatus(USERSTATUS_RED))
	{
		if ((dwStatus&USERSTATUS_RED) == 0)
		{
		}
	}

	if (this->TestStatus(USERSTATUS_DARKRED))
	{
		if ((dwStatus&USERSTATUS_DARKRED) == 0)
		{
		}
	}

	if (!this->TestStatus(USERSTATUS_GHOST))
	{
		if (dwStatus&USERSTATUS_GHOST)
		{
			m_timeGhost = ::TimeGet();

			::PostCmd(CMD_GHOST_BEGIN);
		}
	}
	else
	{
		if ((dwStatus&USERSTATUS_GHOST) == 0)
		{
			::PostCmd(CMD_REBORN);
			::PostCmd(CMD_GHOST_END);
			g_objImgNumCounter.End();
		}
	}

	if (this->TestStatus(USERSTATUS_DIE))
	{
		if (0 == (dwStatus&USERSTATUS_DIE))
		{
			this->ResetXpFullTime();
		}
	}
	else
	{
		if (0 != (dwStatus&USERSTATUS_DIE))
		{
			m_timeDie = ::TimeGet();
			this->QuitTrade();
			this->CloseTrade(false);
		}
	}

	CPlayer::ReplaceStatus(dwStatus);
}

void CHero::CreateLevelExp()
{
	const char szPass[]="★就这样被你蒸熟★";
	char szDataFile[]="ini/LevelExp.dat";
	FILE* fp = fopen(szDataFile, "rb");
	MYASSERT(fp);
	fread(m_setLevelExp, sizeof(DWORD), _LEVELEXP_AMOUNT, fp);

	for(int i = 0; i < _LEVELEXP_AMOUNT; i++)
	{
		m_setLevelExp[i] = m_setLevelExp[i] ^ szPass[i%strlen(szPass)];
	}
	fclose(fp);
}
DWORD CHero::GetNextLevelExp()
{
	if(this->GetLev() < 1)
		return 0;
	if(this->GetLev() >= _MAX_LEVEL)
		return 0;
	return m_setLevelExp[this->GetLev()-1];
}
void CHero::DeleteRole(void)
{
	CMyPos posHero;
	this->GetPos(posHero);

	CMsgAction msg;
	if (msg.Create(this->GetID(), posHero.x, posHero.y, this->GetDir(), actionDelRole))
		msg.Send();
}

char* CHero::GetProfessionalName(DWORD dwIndex)
{
	return m_objProfessional.GetProfessionalName(dwIndex);
}
void CHero::SetPkMode(int nPkMode, BOOL bSubmit)
{
	if(bSubmit)
	{
		CMsgAction msg;
		if(msg.Create(g_objHero.GetID(), 0, 0, 0, actionSetPkMode, nPkMode))
			msg.Send();
	}
	else
	{
		m_nPkMode = nPkMode;
		::PostCmd(CMD_CHANGEPKMODE);
	}
}
void CHero::AbortIntone()
{
	return;
	if(this->GetCommandType() == _COMMAND_INTONE)
	{
		if(this->GetCommandFlag())
			this->ResetActionData();
		CMsgInteract msg;
		if(msg.Create(INTERACT_ABORTMAGIC, this->GetID(), ID_NONE, 0, 0))
			msg.Send();
	}
}
void CHero::ChangeFace(int nFace)
{
	if (this->GetMoney() < 500)
	{
		OBJID idMoneyNotEnough = 100037;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idMoneyNotEnough));
		return;
	}

	CMsgAction msgAction;
	if(msgAction.Create(this->GetID(), 0, 0, 0, actionChangeFace, nFace))
		msgAction.Send();
}
void CHero::SetSyndicateRank(DWORD dwRank)
{
	if(this->GetSyndicateRank() != dwRank)
		::PostCmd(CMD_FLASH_SYNDICATE);
	this->CPlayer::SetSyndicateRank(dwRank);
}
void CHero::ProcessMousePlayer()
{
	if(!n_bMousePlayerTerrain)
	{
		CPlayer* pPlayer = g_objPlayerSet.GetPlayer(MOUSE_PLAYER_ID);
		if(pPlayer)
		{
			pPlayer->Process(NULL);
			if(!m_bMousePlayerFixed)
			{
				CMyPos posMouseCell, posMouseScr, posMouseWorld;
				::MouseCheck(posMouseScr.x, posMouseScr.y);
				g_objGameMap.Mouse2Cell(posMouseScr.x, posMouseScr.y, posMouseCell.x, posMouseCell.y);
				pPlayer->SetPos(posMouseCell);

				g_objGameMap.Cell2World(posMouseCell.x, posMouseCell.y, posMouseWorld.x, posMouseWorld.y);
				pPlayer->SetWorldPos(posMouseWorld);
			}
		}
	}
	else
	{
		if(!m_bMousePlayerFixed)
		{
			CMyPos posMouseCell, posMouseScr;
			::MouseCheck(posMouseScr.x, posMouseScr.y);
			g_objGameMap.Mouse2Cell(posMouseScr.x, posMouseScr.y, posMouseCell.x, posMouseCell.y);
			g_objGameMap.SetTerrainNpcPos(MOUSE_PLAYER_ID, posMouseCell);
		}
	}
}
void CHero::FixMousePlayer()
{
	m_bMousePlayerFixed = true;
	::PostCmd(CMD_OPEN_PLACE_NPC_MODIFY_DIALOG);
}
void CHero::CreateMousePlayer(int nLookType, BOOL bTerrain)
{
	n_bMousePlayerTerrain = bTerrain;

	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(MOUSE_PLAYER_ID);
	if(pPlayer)
		g_objPlayerSet.DelPlayer(MOUSE_PLAYER_ID);
	g_objGameMap.DeleteTerrainNpc(MOUSE_PLAYER_ID);
	m_bMousePlayerFixed = false;
	if(!bTerrain)
	{
		pPlayer	=new CPlayer;
		MYASSERT (pPlayer);
		pPlayer->SetID(MOUSE_PLAYER_ID);
		pPlayer->SetName("");
		pPlayer->Create(nLookType, _ROLE_VIEW_TASKNPC);

		pPlayer->SetRoleType(_ROLE_MOUSE_NPC);
		NpcTypeInfo* pInfo = g_obj3DRoleData.GetNpcTypeInfo(nLookType/10);
		MYASSERT(pInfo);
		pPlayer->SetDir(nLookType%10);
		pPlayer->m_objEffect.Add(pInfo->szEffectIndex);
		this->ProcessMousePlayer();
		g_objPlayerSet.AddPlayer(pPlayer);
	}
	else
	{
		CMyPos posCell;
		CMyPos posMouse;
		::MouseCheck(posMouse.x, posMouse.y);
		g_objGameMap.Screen2Cell(posMouse.x, posMouse.y, posCell.x, posCell.y);
		g_objGameMap.AddTerrainNpc(nLookType/10, nLookType%10, MOUSE_PLAYER_ID, posCell);
	}
	::PostCmd(CMD_OPEN_PLACE_NPC_INFO_DIALOG);
}
void CHero::SetMousePlayerDir(int nDir)
{
	if(!n_bMousePlayerTerrain)
	{
		CPlayer* pPlayer = g_objPlayerSet.GetPlayer(MOUSE_PLAYER_ID);
		if(pPlayer)
			pPlayer->m_pIRoleView->SetVariable(_VAR_DIRECT_DIR, nDir);
	}
	else
	{
		g_objGameMap.SetTerrainNpcDir(MOUSE_PLAYER_ID, nDir);
	}
}
void CHero::PutMousePlayer()
{
	if(!n_bMousePlayerTerrain)
	{
		CPlayer* pPlayer = g_objPlayerSet.GetPlayer(MOUSE_PLAYER_ID);
		if(pPlayer)
		{
			CMsgNpcInfo msg;
			CMyPos posNpc;
			pPlayer->GetPos(posNpc);
			if(msg.Create(posNpc, pPlayer->m_pIRoleView->GetVariable(_VAR_LOOK)))
				msg.Send();
			this->DelMousePlayer();
		}
	}
	else
	{
		CMyPos posCell;
		g_objGameMap.GetTerrainNpcPos(MOUSE_PLAYER_ID, posCell);
		int nLook = g_objGameMap.GetTerrainNpcLook(MOUSE_PLAYER_ID);

		CMsgNpcInfo msg;
		if(msg.Create(posCell, nLook))
			msg.Send();
		this->DelMousePlayer();
	}
}
void CHero::DelMousePlayer()
{
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(MOUSE_PLAYER_ID);
	if(pPlayer)
		g_objPlayerSet.DelPlayer(MOUSE_PLAYER_ID);
	g_objGameMap.DeleteTerrainNpc(MOUSE_PLAYER_ID);
	m_bMousePlayerFixed = true;
}
void CHero::DelNpc(OBJID idNpc)
{
	CMsgNpc msg;
	if(msg.Create(EVENT_DELNPC, idNpc))
		msg.Send();
}
BOOL CHero::IsTransform()
{
	if(!m_pIRoleView)
		return false;
	return m_pIRoleView->GetVariable(_VAR_LOOKCLONE);
}
void CHero::BeginTransForm(DWORD dwMagicType, DWORD dwLevel)
{
	MagicTypeInfo infoMagic;
	if(!CMagic::s_objMagicData.GetMagicTypeInfo(dwMagicType, dwLevel, infoMagic))
		return;
	if(infoMagic.dwActionSort != MAGICSORT_TRANSFORM)
		return;
	m_dwTransformDuration = infoMagic.dwDuration*1000;
	m_dwTransformBegin = ::TimeGet();
}
void  CHero::BeginFly(DWORD dwMagicType, DWORD dwLevel)
{
	MagicTypeInfo infoMagic;
	if(!CMagic::s_objMagicData.GetMagicTypeInfo(dwMagicType, dwLevel, infoMagic))
		return;
	m_dwFlyDuration = infoMagic.dwDuration*1000;
	m_dwFlyBegin = ::TimeGet();
}

void CHero::ProcessAbortTransformDialog()
{
	BOOL bShow = true;

	if(! this->IsTransform() || this->m_pIRoleView->GetVariable(_VAR_LOOKCLONE) == 98 || this->m_pIRoleView->GetVariable(_VAR_LOOKCLONE) == 99)
		bShow = false;
	if(this->IsDead())
		bShow = false;
	DWORD dwTimePass = ::TimeGet()-m_dwTransformBegin;
	const DWORD dwShowDelay = 30*1000;
	if(dwTimePass < dwShowDelay)
		bShow = false;
	if(m_bShowAbortTransformDialog != bShow)
	{
		m_bShowAbortTransformDialog = bShow;
		if(!bShow)
		{
			::PostCmd(CMD_CLOSE_ABORT_TRANSFORM_DLG);
		}
		else
		{
			::PostCmd(CMD_OPEN_ABORT_TRANSFORM_DLG);
		}
	}
}

void CHero::ApplyLanding()
{
}
OBJID	CHero::GetSpecialTarget()
{
	return m_idSpecialTarget;
}
void	CHero::AddPet(OBJID idPet)
{
	int nAmount = m_setPetInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		if(m_setPetInfo[i] == idPet)
			return;
	}
	m_setPetInfo.push_back(idPet);
}
void	CHero::DelPet(OBJID idPet)
{
	int nAmount = m_setPetInfo.size();
	for(int i = nAmount-1; i >= 0; i --)
	{
		if(m_setPetInfo[i] == idPet)
		{
			m_setPetInfo.erase(m_setPetInfo.begin() + i);
		}
	}
}
void	CHero::ClearPet()
{
	m_setPetInfo.clear();
}
BOOL	CHero::CheckPet(OBJID idPet)
{
	int nAmount = m_setPetInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		OBJID idMyPet = m_setPetInfo[i];
		if(idMyPet == idPet)
			return true;
	}
	return false;
}
void	CHero::SetActionMessage(const char* pszStr)
{
	if(!pszStr)
		return;
	if(strlen(pszStr) >= _MAX_STRING)
		return;
	strcpy(m_szActionMessageBox, pszStr);
}
char*	CHero::GetActionMessage()
{
	return m_szActionMessageBox;
}
void CHero::SelectMedal(DWORD dwMedalSelect)
{
	CMyPos posHero;
	this->GetPos(posHero);
	CMsgAction msg;
	if(msg.Create(this->GetID(), posHero.x, posHero.y, this->GetDir(), actionSelectMedal, dwMedalSelect))
	{
		msg.Send();
		CPlayer::SetMedalSelect(dwMedalSelect);
	}
}
void CHero::SelectHonorTitle(DWORD dwSelectedTitle)
{
	CMyPos posHero;
	this->GetPos(posHero);
	CMsgAction msg;
	if(msg.Create(this->GetID(), posHero.x, posHero.y, this->GetDir(), actionSelectHonorTitle, dwSelectedTitle))
	{
		msg.Send();
		CPlayer::SetMedalSelect(dwSelectedTitle);
	}
}
DWORD	CHero::GetOriginalSoul()
{
	return m_infoPlayer.dwSoul;
}
DWORD	CHero::GetAdditionalSoul()
{
	DWORD dwSoul = 0;
	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		if(m_pEquipment[i])
		{
			if ( i + 1 == ITEMPOSITION_SPRITE )
			{
				if ( m_pEquipment[i]->GetProfessionRequired() == _SPRITE_ADDITION_SOUL )
				{
					dwSoul += m_pEquipment[i]->GetAmountLimit() ;
				}
			}
			else
			{
				dwSoul += m_pEquipment[i]->GetSoul();
			}
		}
	}
	return dwSoul;
}
DWORD	CHero::GetSoul()
{
	DWORD dwSoul = m_infoPlayer.dwSoul;
	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		if(m_pEquipment[i])
		{
			dwSoul += m_pEquipment[i]->GetSoul();
		}
	}
	return dwSoul;
}
DWORD	CHero::GetMonsterNameColor(int nMonsterLevel)
{
	int nPlayerLevel = g_objHero.GetLev();
	if(nPlayerLevel >= nMonsterLevel)
	{
		int nDeltaLevel = nPlayerLevel - nMonsterLevel;
		if(nPlayerLevel <= 19)
		{
			if(nDeltaLevel < 3)
				return _COLOR_WHITE;
			else
				return _COLOR_GREEN;
		}
		if(nPlayerLevel <= 49)
		{
			if(nDeltaLevel < 5)
				return _COLOR_WHITE;
			else
				return _COLOR_GREEN;
		}
		if(nPlayerLevel <= 85)
		{
			if(nDeltaLevel < 4)
				return _COLOR_WHITE;
			else
				return _COLOR_GREEN;
		}
		if(nPlayerLevel <= 112)
		{
			if(nDeltaLevel < 3)
				return _COLOR_WHITE;
			else
				return _COLOR_GREEN;
		}
		if(nDeltaLevel < 2)
			return _COLOR_WHITE;
		else
			return _COLOR_GREEN;
	}
	else
	{
		int nDeltaLevel = nMonsterLevel - nPlayerLevel;
		if(nPlayerLevel <= 19)			
		{
			if(nDeltaLevel < 3)
				return _COLOR_WHITE;
			if(nDeltaLevel < 6)
				return _COLOR_RED;
			return _COLOR_BLACK;
		}
		if(nPlayerLevel <= 49)			
		{
			if(nDeltaLevel < 5)
				return _COLOR_WHITE;
			if(nDeltaLevel < 10)
				return _COLOR_RED;
			return _COLOR_BLACK;
		}
		if(nPlayerLevel <= 85)			
		{
			if(nDeltaLevel < 4)
				return _COLOR_WHITE;
			if(nDeltaLevel < 8)
				return _COLOR_RED;
			return _COLOR_BLACK;
		}
		if(nPlayerLevel <= 112)			
		{
			if(nDeltaLevel < 3)
				return _COLOR_WHITE;
			if(nDeltaLevel < 6)
				return _COLOR_RED;
			return _COLOR_BLACK;
		}
		if(nDeltaLevel < 2)
			return _COLOR_WHITE;
		if(nDeltaLevel < 4)
			return _COLOR_RED;
		return _COLOR_BLACK;
	}
}
void	CHero::ProcessLifeForeCast()
{
	if(m_dwLifeForeCast != this->GetData(CPlayer::_PLAYER_LIFE) && (::TimeGet() - m_dwLastLifeSync > 3000))
		m_dwLifeForeCast = this->GetData(CPlayer::_PLAYER_LIFE);
}
void	CHero::SetData(DWORD dwDataType, DWORD dwData)
{
	if(dwDataType == CPlayer::_PLAYER_LIFE)
	{
		DWORD dwOldLife = this->GetData(CPlayer::_PLAYER_LIFE);
		if(dwOldLife < dwData)
		{
			m_dwLastLifeSync = ::TimeGet();
		}
		if(dwOldLife > dwData)
		{
			m_dwLifeForeCast -= (dwOldLife - dwData);
		}
	}
	CPlayer::SetData(dwDataType, dwData);
}
DWORD CHero::GetRemainTime()
{
	DWORD dwPass = (::TimeGet() - m_dwRemainTimeBegin) / 1000;
	if(dwPass > m_dwRemainTime)
		return 0;
	return m_dwRemainTime - dwPass;
}
void CHero::SetRemainTime(DWORD dwSeconds)
{
	m_dwRemainTime = dwSeconds;
	m_dwRemainTimeBegin = ::TimeGet();
}
BOOL CHero::IsPM()
{
	return strstr(g_objHero.GetName(), "[PM]") != NULL;
}
BOOL CHero::SendDataArray(OBJID id0, OBJID id1, OBJID id2, OBJID id3, OBJID id4)
{
	if(id0 == ID_NONE)
		return false;
	if(id1 == ID_NONE && id2 == ID_NONE && id3 == ID_NONE && id4 == ID_NONE)
		return false;
	CItem* pItem = this->GetItem(id0);
	if(!pItem)
		return false;
	if(pItem->GetAmount() < pItem->GetAmountLimit())
		return false;
	int nSort = pItem->GetSort();
	if(nSort <= 0 || nSort > 8)
		return false;
	if(id1 != ID_NONE)
	{
		CItem* pItem1 = this->GetItem(id1);
		if(!pItem1 || !pItem1->IsComposeItem())
			return false;
	}
	if(id2 != ID_NONE)
	{
		CItem* pItem2 = this->GetItem(id1);
		if(!pItem2 || !pItem2->IsComposeItem())
			return false;
	}
	if(id3 != ID_NONE)
	{
		CItem* pItem3 = this->GetItem(id1);
		if(!pItem3 || !pItem3->IsComposeItem())
			return false;
	}
	if(id4 != ID_NONE)
	{
		CItem* pItem4 = this->GetItem(id1);
		if(!pItem4 || !pItem4->IsComposeItem())
			return false;
	}
	CMsgDataArray msgDataArray;
	if(msgDataArray.Create(id0, id1, id2, id3, id4))
		msgDataArray.Send();
	return true;
}
BOOL CHero::CanCutMeat()
{
	if (m_Info.idMountType != ID_NONE)
		return false;
	OBJID idWeapon = m_Info.idRWeaponType;
	if ((idWeapon >= 420011 && idWeapon <= 420019) || (idWeapon >= 420001 && idWeapon <= 420009))
		return true;
	return false;
}
