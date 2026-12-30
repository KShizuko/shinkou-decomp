#include "Hero.h"
#include "MsgInteract.h"
#include "GamePlayerSet.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include "3dGameMap.h"
#include "AllMsg.h"
void CHero::DestroyMagicSet()
{
	int nAmount = m_setMagic.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		SAFE_DELETE(pMagic);
	}

	m_setMagic.clear();
}
void CHero::AddMagic(OBJID idMagic, DWORD dwLevel, DWORD dwExp)
{
	int nAmount = m_setMagic.size();

	int nInsertIndex = 0;
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		if(pMagic && (pMagic->m_infoMagicType.idMagicType == idMagic))
		{
			MagicTypeInfo infoMagicType;
			if(CMagic::s_objMagicData.GetMagicTypeInfo(idMagic, dwLevel, infoMagicType))
			{
				pMagic->m_infoMagicType = infoMagicType;
				pMagic->m_dwExp = dwExp;
			}

			return;
		}
		else
		{
			if (pMagic->m_infoMagicType.idMagicType < idMagic)
				nInsertIndex++;
		}
	}

	CMagic* pMagic = CMagic::CreateNew(idMagic, dwLevel, dwExp);
	if(pMagic)
	{
		m_setMagic.insert(m_setMagic.begin() + nInsertIndex, pMagic);
	}
	else
	{
		char szTemp[256];
		sprintf(szTemp, "Not found magic: id=%d, Lev=%d", idMagic, dwLevel);
		g_objGameMsg.AddMsg(szTemp);
	}
}
int CHero::GetMagicAmount()
{
	int nMagicAmount = 0;
	int nAmount = m_setMagic.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		if(pMagic && pMagic->m_infoMagicType.dwXp == TYPE_MAGIC)
		{
			nMagicAmount ++;
		}
	}
	return nMagicAmount;
}
CMagic*	CHero::GetMagicByIndex(int nIndex)
{
	if(nIndex < 0)
		return NULL;

	int nMagicAmount = 0;
	int nAmount = m_setMagic.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		if(pMagic && pMagic->m_infoMagicType.dwXp == TYPE_MAGIC)
		{
			if(nMagicAmount == nIndex)
				return pMagic;

			nMagicAmount ++;
		}
	}

	return NULL;
}

void CHero::MagicAttack(OBJID idMagicType, CMyPos posTarget)
{
	this->StopCutMeat();
	const int MAGIC_CIRCLEATK = 1115;
	if (MAGIC_CIRCLEATK == idMagicType)
	{
		CItem* pWeaponR = this->GetEquipment(ITEMPOSITION_WEAPONR);
		CItem* pWeaponL = this->GetEquipment(ITEMPOSITION_WEAPONL);
		if (!(pWeaponR && pWeaponL
				&& (pWeaponR->GetWeaponSkillType() == pWeaponL->GetWeaponSkillType())))
		{
			const OBJID idStr = 100117;
			g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idStr));
			return;
		}
	}
	if(m_bMagicAttackBusy)
	{
		OBJID idMagicAttackToFast = 100055;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idMagicAttackToFast));
		return;
	}
	CMagic* pMagic = this->GetMagic(idMagicType);
	if (!pMagic)
	{
		const OBJID idMagicTypeError = 100056;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idMagicTypeError));
		return;
	}
	CMyPos posHero;
	this->GetPos(posHero);
	if(!g_objGameMap.IsPkRegion(posHero) && pMagic->m_infoMagicType.dwCrime)
	{
		const OBJID idStr = 100157;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(100157));
		return;
	}
	this->BeginChangeUp(pMagic->GetIDType(), pMagic->GetLevel());
	if (g_objGameMap.GetType() & MAPTYPE_BOOTH_ENABLE)
	{
		if(pMagic->m_infoMagicType.dwCrime)
			return;
	}
	int nManaCost	= pMagic->m_infoMagicType.dwMpCost;
	if (this->GetMana() < nManaCost)
	{
		OBJID idLowPower = 100057;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idLowPower));
		return;
	}
	if(pMagic->m_infoMagicType.dwActionSort == MAGICSORT_TRANSFORM)
	{
		m_dwBeginUseTransformMagicTime = ::TimeGet();
	}
	int nPhysicalForceCost = pMagic->m_infoMagicType.dwUsePP;
	if (this->GetPhysicalForce() < nPhysicalForceCost)
	{
		OBJID idLowPP = 100118;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idLowPP));
		return;
	}
	int	nRange	= pMagic->m_infoMagicType.dwDistance;
	nRange += g_objHero.GetAddSize() + g_objHero.GetAtkRange();
	posHero = this->GetAlignPos();
	if (abs(posTarget.x - posHero.x) > nRange || abs(posTarget.y - posHero.y) > nRange)
	{
		OBJID idNoTarget = 100058;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idNoTarget));
		return;
	}
	int nLevel	= pMagic->m_infoMagicType.dwLevel;
	CMsgInteract msg;
	OBJID idUser = this->GetID();
	unsigned short usMagicType = (unsigned short)idMagicType;
	OBJID idTarget = ID_NONE;
	int nPosX = posTarget.x;
	int nPosY = posTarget.y;
	ENCODE_MAGICATTACK(idUser, usMagicType, idTarget, nPosX, nPosY)
	if(msg.Create(INTERACT_MAGICATTACK, idUser, idTarget, nPosX, nPosY, usMagicType, (unsigned short)nLevel, ID_NONE))
		msg.Send();
	m_objEffect.Add(pMagic->m_infoMagicType.szIntoneEffect, false, 0);
	this->StartMagicBusy(pMagic->m_infoMagicType.dwIntoneDuration+pMagic->m_infoMagicType.dwMagicBreak + 2000);
	this->SetDir(this->GetDir(posTarget));
	this->Stop();
	if(pMagic->m_infoMagicType.dwSenderAction  == 501)
	{
		CCommand cmd;
		cmd.iType		=_COMMAND_EMOTION;
		cmd.iStatus		=_CMDSTATUS_BEGIN;
		cmd.nData		=500;
		cmd.bHeroSendMsg=false;

		CMyPos posSender;
		this->GetPos(posSender);
		cmd.nDir = (g_objGameMap.GetDirection(posSender.x, posSender.y, posTarget.x, posTarget.y)+1)%7;
		g_objHero.SetCommand(&cmd);
	}
}

void CHero::StartMagicBusy(DWORD dwDuration)
{
	if (m_bMagicAttackBusy)
		return;

	m_dwMagicAttackBegin	= ::TimeGet();
	m_dwMagicAttackBusy		= dwDuration;
	m_bMagicAttackBusy		= true;
	::PostCmd(CMD_START_MAGIC_BUSY);
}
void CHero::EndMagicBusy()
{
	if(m_bMagicAttackBusy && !this->IsMoving())
		this->StandBy();
	m_bMagicAttackBusy		= false;
	::PostCmd(CMD_END_MAGIC_BUSY);
}

void CHero::MagicAttack(OBJID idMagicType, OBJID idPlayer, BOOL bForce)
{
	this->StopCutMeat();
	const int MAGIC_BUMP = 1051;
	if (MAGIC_BUMP == idMagicType)
	{
		if (_COMMAND_BUMP == this->GetCommandType())
			return;
		CMagic* pMagic = this->GetMagic(idMagicType);
		if (!pMagic)
		{
			const OBJID idMagicTypeError = 100056;
			g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idMagicTypeError));
			return;
		}
		DWORD dwTimeNow = ::TimeGet();
		if (dwTimeNow-m_dwLastBump < 1000)
			return;
		else
			m_dwLastBump = dwTimeNow;
		CPlayer* pTarget = g_objPlayerSet.GetPlayer(idPlayer);
		if (!pTarget)
			return;
		if (!this->CanPk(pTarget))
			return;
		const OBJID idGuard = 100028;
		if(pTarget->GetRoleType() == _ROLE_TASK_NPC)
			return;
		CMyPos posTarget;
		pTarget->GetPos(posTarget.x, posTarget.y);
		CMyPos posHero;
		this->GetPos(posHero);
		if(!g_objGameMap.IsPkRegion(posHero) && pMagic->m_infoMagicType.dwCrime && pTarget->IsPlayer())
		{
			const OBJID idStr = 100157;
			g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(100157));
			return;
		}
		if (pTarget->IsNpc() && strstr(pTarget->GetName(), g_objGameDataSet.GetStr(idGuard)))
		{
			if (!(bForce && PKMODE_FREE == this->GetPkMode()))
			{
				const OBJID idCanNotPkGuard = 100029;
				g_objGameMsg.AddMsg(_TXTATR_SYSTEM, g_objGameDataSet.GetStr(idCanNotPkGuard));
				return;
			}
		}
		if (pMagic->GetWeaponRequired() != 0)
		{
			CItem* pWeaponR = this->GetEquipment(ITEMPOSITION_WEAPONR);
			CItem* pWeaponL = this->GetEquipment(ITEMPOSITION_WEAPONL);
			BOOL bCanUse = FALSE;
			if ((pWeaponR && pWeaponR->GetWeaponSkillType() == pMagic->GetWeaponRequired())
					|| (pWeaponL && pWeaponL->GetWeaponSkillType() == pMagic->GetWeaponRequired()))
			{
				bCanUse = TRUE;
			}
			if (bCanUse == FALSE)
				return;
		}
		CCommand cmd;
		cmd.iType		=_COMMAND_BUMP;
		cmd.iStatus		=_CMDSTATUS_BEGIN;
		cmd.idTarget	=pTarget->GetID();
		this->SetCommand(&cmd);
		return;
	}
	const int MAGIC_CIRCLEATK = 1115;
	if (MAGIC_CIRCLEATK == idMagicType)
	{
		CItem* pWeaponR = this->GetEquipment(ITEMPOSITION_WEAPONR);
		CItem* pWeaponL = this->GetEquipment(ITEMPOSITION_WEAPONL);
		if (!(pWeaponR && pWeaponL
				&& pWeaponR->GetWeaponSkillType() == pWeaponL->GetWeaponSkillType()))
		{
			const OBJID idStr = 100117;
			g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idStr));
			return;
		}
	}
	if (m_bMagicAttackBusy)
	{
		OBJID idMagicAttackToFast = 100055;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idMagicAttackToFast));
		return;
	}
	CMagic* pMagic = this->GetMagic(idMagicType);
	if (!pMagic)
	{
		const OBJID idMagicTypeError = 100056;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idMagicTypeError));
		return;
	}
	CMyPos posTarget;
	CPlayer* pTarget = g_objPlayerSet.GetPlayer(idPlayer);
	if (!pTarget && idPlayer == this->GetID())
		pTarget = this;
	if(!pTarget)
		return;
	if(pMagic->m_infoMagicType.dwActionSort == MAGIC_SORT_RECOVER_SINGLE_HP ||
		(pMagic->m_infoMagicType.dwActionSort == MAGIC_SORT_RECOVER_SINGLE_STATUS &&
		 !pMagic->m_infoMagicType.dwCrime))
	{
		if(!pTarget->IsPlayer() && !(pTarget->GetID() == g_objHero.GetID()) )
			return;
	}
	pTarget->GetPos(posTarget.x, posTarget.y);
	CMyPos posHero;
	this->GetPos(posHero);

	if(!g_objGameMap.IsPkRegion(posHero) && pMagic->m_infoMagicType.dwCrime && pTarget->IsPlayer())
	{
		const OBJID idStr = 100157;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(100157));
		return;
	}

	this->BeginChangeUp(pMagic->GetIDType(), pMagic->GetLevel());
	if(pMagic->m_infoMagicType.dwActionSort == MAGICSORT_DANCE)
	{
		const OBJID idDance = 100030;
		if(this->GetLWeapon() == ID_NONE && this->GetRWeapon() == ID_NONE)
			this->Emotion(pMagic->m_infoMagicType.dwSenderAction);
		else
			g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(100030));
		return;
	}
	if (pMagic->GetWeaponRequired() != 0)
	{
		CItem* pWeaponR = this->GetEquipment(ITEMPOSITION_WEAPONR);
		CItem* pWeaponL = this->GetEquipment(ITEMPOSITION_WEAPONL);
		BOOL bCanUse = FALSE;
		if ((pWeaponR && pWeaponR->GetWeaponSkillType() == pMagic->GetWeaponRequired())
			|| (pWeaponL && pWeaponL->GetWeaponSkillType() == pMagic->GetWeaponRequired()))
		{
			bCanUse = TRUE;
		}
		if (bCanUse == FALSE)
			return;
	}
	if(pMagic->m_infoMagicType.dwActionSort == MAGICSORT_TRANSFORM)
	{
		m_dwBeginUseTransformMagicTime = ::TimeGet();
	}
	int nManaCost	= pMagic->m_infoMagicType.dwMpCost;
	if (this->GetMana() < nManaCost)
	{
		OBJID idLowPower = 100057;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idLowPower));
		return;
	}
	int nPhysicalForceCost = pMagic->m_infoMagicType.dwUsePP;
	if (this->GetPhysicalForce() < nPhysicalForceCost)
	{
		OBJID idLowPP = 100118;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idLowPP));
		return;
	}
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idPlayer);
	if (!pPlayer)
	{
		if (pMagic->TestTarget(MAGIC_TARGET_SELF)
				|| pMagic->TestTarget(MAGIC_TARGET_NONE))
		{
			if (this->GetID() == idPlayer)
				pPlayer = this;
		}
		if (!pPlayer)
		{
			OBJID idErrorTarget = 100059;
			g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idErrorTarget));
			return;
		}
	}
	const OBJID idGuard = 100028;
	if (pPlayer->IsNpc() && strstr(pPlayer->GetName(), g_objGameDataSet.GetStr(idGuard)))
	{
		if (!(bForce && PKMODE_FREE == this->GetPkMode()))
		{
			const OBJID idCanNotPkGuard = 100029;
			g_objGameMsg.AddMsg(_TXTATR_SYSTEM, g_objGameDataSet.GetStr(idCanNotPkGuard));
			return;
		}
	}
	const OBJID MAGIC_REBORN	= 1100;
	const OBJID XP_GETSOUL  = 1050;
	if (pPlayer->IsDead() && XP_GETSOUL != idMagicType && MAGIC_REBORN != idMagicType)
	{
		OBJID idErrorTarget = 100060;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idErrorTarget));
		return;
	}
	if (pPlayer->IsNpc() && (MAGIC_REBORN == idMagicType || XP_GETSOUL == idMagicType))
	{
		OBJID idErrorTarget = 100060;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idErrorTarget));
		return;
	}
	if (pMagic->m_infoMagicType.dwActionSort == MAGIC_SORT_ATTACK_SINGLE_HP
			&& !this->CanPk(pPlayer)
				&& (!bForce || this->GetPkMode() != PKMODE_FREE))
	{
		OBJID idCanNotPk = 100061;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idCanNotPk));
		return;
	}
	posHero = this->GetAlignPos();
	pPlayer->GetPos(posTarget);
	int	nRange	= pMagic->m_infoMagicType.dwDistance;
	nRange += g_objHero.GetAddSize() + g_objHero.GetAtkRange() + (pPlayer->GetAddSize() + 1)/2;
	if (abs(posTarget.x - posHero.x) > nRange || abs(posTarget.y - posHero.y) > nRange)
	{
		OBJID idNoTarget = 100058;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idNoTarget));
		return;
	}
	switch(idMagicType)
	{
	case 1015:
		{
		}
		break;
	case 1020:
		{
		}
		break;
	default:
		this->Stop();
		break;
	}
	int nPosX, nPosY;
	this->GetPos(nPosX, nPosY);
	if(idMagicType == MAGIC_CIRCLEATK)
	{
		nPosX = posHero.x;
		nPosY = posHero.y;
	}
	else if(pMagic->m_infoMagicType.dwActionSort == MAGIC_SORT_ATTACK_SINGLE_HP ||
			pMagic->m_infoMagicType.dwActionSort == MAGIC_SORT_ATTACK_SINGLE_STATUS)
	{
		nPosX = posTarget.x;
		nPosY = posTarget.y;
	}
	int nLevel	= pMagic->m_infoMagicType.dwLevel;
	CMsgInteract msg;
	OBJID idUser = this->GetID();
	unsigned short usMagicType = (unsigned short)idMagicType;
	OBJID idTarget = idPlayer;
	int nMyPosX = nPosX;
	int nMyPosY = nPosY;
	ENCODE_MAGICATTACK(idUser, usMagicType, idTarget, nMyPosX, nMyPosY)
	if (msg.Create( INTERACT_MAGICATTACK,
					idUser, idTarget,
					nMyPosX, nMyPosY,
					usMagicType, (unsigned short)nLevel, idPlayer))
		msg.Send();
	m_objEffect.Add(pMagic->m_infoMagicType.szIntoneEffect, false, 0);
	this->StartMagicBusy(pMagic->m_infoMagicType.dwIntoneDuration+pMagic->m_infoMagicType.dwMagicBreak + 2000);
	if(pMagic->m_infoMagicType.dwSenderAction  == 501)
	{
		CCommand cmd;
		cmd.iType		=_COMMAND_EMOTION;
		cmd.iStatus		=_CMDSTATUS_BEGIN;
		cmd.nData		=500;
		cmd.bHeroSendMsg=false;
		if(pTarget)
		{
			CMyPos posSender, posTarget;
			g_objHero.GetPos(posSender);
			pTarget->GetPos(posTarget);
			cmd.nDir = (g_objGameMap.GetDirection(posSender.x, posSender.y, posTarget.x, posTarget.y)+1)%7;
			if(this->GetID() == pTarget->GetID())
				cmd.nDir = this->GetDir();
		}
		g_objHero.SetCommand(&cmd);
	}
}

void CHero::ProcessMagicBusy()
{
	if(!m_bMagicAttackBusy)
		return;	

	if(::TimeGet() >= m_dwMagicAttackBegin + m_dwMagicAttackBusy)
		this->EndMagicBusy();
}
CMagic* CHero::GetMagic(OBJID idType)
{
	int nAmount = m_setMagic.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		if(pMagic && (pMagic->m_infoMagicType.idMagicType == idType))
		{
			return pMagic;
		}
	}
	return NULL;
}
int CHero::GetXpSkillAmount()
{
	int nMagicAmount = 0;
	int nAmount = m_setMagic.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		if(pMagic && pMagic->m_infoMagicType.dwXp == TYPE_XPSKILL)
		{
			nMagicAmount ++;
		}
	}
	return nMagicAmount;
}
CMagic* CHero::GetXpSkillByIndex(int nIndex)
{
	if(nIndex < 0)
		return NULL;

	int nXpAmount = 0;
	int nAmount = m_setMagic.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		if(pMagic && pMagic->m_infoMagicType.dwXp == TYPE_XPSKILL)
		{
			if(nXpAmount == nIndex)
				return pMagic;

			nXpAmount ++;
		}
	}
	return NULL;
}
int CHero::GetKongfuAmount()
{
	int nMagicAmount = 0;
	int nAmount = m_setMagic.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		if(pMagic && pMagic->m_infoMagicType.dwXp == TYPE_KONGFU)
		{
			nMagicAmount ++;
		}
	}
	return nMagicAmount;
}
CMagic* CHero::GetKongfuByIndex(int nIndex)
{
	if(nIndex < 0)
		return NULL;

	int nKongfuAmount = 0;
	int nAmount = m_setMagic.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		if(pMagic && pMagic->m_infoMagicType.dwXp == TYPE_KONGFU)
		{
			if (nKongfuAmount == nIndex)
				return pMagic;

			nKongfuAmount++;
		}
	}
	return NULL;
}

void CHero::ProcessMagic()
{
	BOOL bFlash = false;
	const int _SHIELD_SUBTYPE = 900;
	int nAmount, i;
	nAmount = this->GetMagicAmount();
	for(i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = this->GetMagicByIndex(i);
		if(!pMagic)
			continue;
		if(pMagic->HeroMagicProcess())
		{
			bFlash = true;
		}
	}
	nAmount = this->GetXpSkillAmount();
	for(i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = this->GetXpSkillByIndex(i);
		if(!pMagic)
			continue;
		if(pMagic->HeroMagicProcess())
		{
			bFlash = true;
		}
	}
	nAmount = this->GetKongfuAmount();
	for(i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = this->GetKongfuByIndex(i);
		if(!pMagic)
			continue;
		if(pMagic->HeroMagicProcess())
		{
			bFlash = true;
		}
	}
	if(bFlash)
		::PostCmd(CMD_FLASH_MAGIC_STATUS);
}
void CHero::AbortTransform()
{
	CMsgAction msg;
	if(msg.Create(this->GetID(), 0, 0, 0, actionAbortTransform))
		msg.Send();
}
void CHero::BeginChangeUp(OBJID idMagicType, DWORD dwDelay)
{
}
void CHero::ShowChargeUp()
{
	const int nBgSize		= 64;
	const int nBarLength	= 49;
	const int nBarHeight	= 9;
	const int nBarOffsetX	= 7;
	const int nBarOffsetY	= 27;
	const DWORD dwBarColor	= 0xff31A2FF;
	if(m_bChargeUp)
	{
		CAni* pAni = g_objGameDataSet.GetDataAni("ani/common.ani", "ChargeUp");
		if(!pAni)
			return;
		if(m_dwChargeUpTotalTime == 0)
			m_dwChargeUpTotalTime = 1;
		int nCurrentLength = nBarLength * (::TimeGet() - m_dwTimeChargeUp)/m_dwChargeUpTotalTime;
		if(nCurrentLength > nBarLength)
			nCurrentLength = nBarLength;
		CMyPos posShow;
		int nNameShowOffset = (OFFSET_NAMESHOW+80)*g_objGameMap.GetScale()/_NORMAL_SCALE;
		int nShowX	=m_Info.posScr.x-nBgSize/2;
		int nShowY	=m_Info.posScr.y-nNameShowOffset;
		posShow.x = nShowX;
		posShow.y = nShowY-this->GetOffsetY();
		int nFrame = 0;

		pAni->Show(nFrame, posShow.x, posShow.y);
		CMyBitmap::ShowBlock(posShow.x+nBarOffsetX, posShow.y+nBarOffsetY,
					posShow.x+nBarOffsetX+nCurrentLength, posShow.y+nBarOffsetY+nBarHeight, dwBarColor);
	}
}
void  CHero::StopChargeUp()
{
	m_bChargeUp = false;
}
