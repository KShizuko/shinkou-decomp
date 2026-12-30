#include "Allmsg.h"
#include "I_Role.h"
#include "BattleSystem.h"
#include "mapgroup.h"

const int	BOW_SHIELD_HITRATE_PERCENT			= 12;
MYHEAP_IMPLEMENTATION(CBattleSystem,s_heap)

char	szZcxKey[]			= "level";
char	szLevupexpTable[]	= _TBL_LEVEXP;

char	szTutorKey[]		= "tutor_id";
char	szTutorexpTable[]	= _TBL_TUTOREXP;

CBattleSystem::CBattleSystem(PROCESS_ID idProcess, IRole* pOwner)
{
	m_idProcess	= idProcess;
	m_pOwner	= pOwner;
	m_idTarget	= ID_NONE;
}

CBattleSystem::~CBattleSystem()
{

}

BOOL CBattleSystem::ProcAttack_Hand2Hand()
{
	DEBUG_TRY
	if (!m_pOwner || m_idTarget == ID_NONE)
		return false;

	if (!IsBattleMaintain())
		return false;

	DEBUG_CATCH("[初期调试信息]CBattleSystem::ProcAttack_Hand2Hand IsBattleMain()");

	IRole* pTarget	= m_pOwner->GetMap()->QueryRole(m_pOwner->GetPosX(), m_pOwner->GetPosY(), m_idTarget);
	if (!pTarget)
	{
		this->ResetBattle();
		return true;
	}

	if(m_pOwner->IsBowman() && !m_pOwner->GetMap()->IsTrainMap())
	{
		if(!m_pOwner->SpendArrow())
		{
			this->ResetBattle();
			return true;
		}
	}

	if (!m_pOwner->IsAtkable(pTarget))
	{
		this->ResetBattle();
		return true;
	}

	if(m_pOwner->AutoSkillAttack(pTarget))
		return true;

	CNpc* pNpc;
	pTarget->QueryObj(OBJ_NPC, IPP_OF(pNpc));
	CUser* pOwnerUser = m_pOwner->QueryOwnerUser();

	int nTargetOrgLife	= pTarget->GetLife();
	int nDamage			= m_pOwner->Attack(pTarget);
	int nTargetLifeLost = __max(0, nTargetOrgLife-pTarget->GetLife());
	int nExp = nTargetLifeLost;
	
	DEBUG_TRY
	m_pOwner->SendDamageMsg(pTarget->GetID(), nDamage);
#ifdef	PALED_DEBUG
	m_pOwner->SendSysMsg("lose life: %d - %d = %d", nTargetOrgLife, nTargetLifeLost, pTarget->GetLife());
#endif

	if(nDamage == 0)
		return true;

	if(pOwnerUser && pNpc && pNpc->IsAwardScore())
	{
		pOwnerUser->AwardSynWarScore(pNpc, nTargetLifeLost);
	}
	DEBUG_CATCH("[初期调试信息]CBattleSystem:: attack & syn score!");

	DEBUG_TRY
	if (pTarget->IsMonster() || (pNpc && pNpc->IsGoal()))
	{
		nExp = m_pOwner->AdjustExp(pTarget, nExp);
		
		int nAdditionExp = 0;
		if (!pTarget->IsAlive())
		{
			nAdditionExp = pTarget->GetMaxLife()*KILLBONUS_PERCENT/100;
			nExp += nAdditionExp;
			
			if(pOwnerUser)
			{
				CTeam* pTeam	= pOwnerUser->GetTeam();
				if (pTeam && !(pNpc && pNpc->IsGoal()))
					pTeam->AwardMemberExp(pOwnerUser->GetID(), pTarget, nAdditionExp);
			}
		}

		m_pOwner->AwardBattleExp(nExp);

		if (!pTarget->IsAlive() && nAdditionExp > 0)
		{
			if (!m_pOwner->GetMap()->IsTrainMap())
			{
				m_pOwner->SendSysMsg(STR_KILLING_EXPERIENCE, nAdditionExp);
			}
		}
	}
	DEBUG_CATCH("[初期调试信息]CBattleSystem:: Add Exp!");

	DEBUG_TRY
	m_pOwner->AdditionMagic(nTargetLifeLost, nDamage);
	DEBUG_CATCH("[初期调试信息]CBattleSystem:: AdditionMagic!");

	DEBUG_TRY
	if (!pTarget->IsAlive())
	{
		DWORD dwDieWay = m_pOwner->IsSimpleMagicAtk() ? DIE_MAGIC : DIE_NORMAL;
		if (nDamage > pTarget->GetMaxLife()/3)
			dwDieWay = DIE_CRITICALHIT;

		m_pOwner->Kill(pTarget, m_pOwner->IsBowman()?DIE_ARROWSHOOT:dwDieWay);
	}
	DEBUG_CATCH("[初期调试信息]CBattleSystem::ProcAttack_Hand2Hand Kill!");

	return true;
}

BOOL CBattleSystem::IsBattleMaintain()
{
	if(m_idTarget == ID_NONE)
		return false;

	IRole* pTarget	= RoleManager()->QueryRole(m_idTarget);
	if(!pTarget)
	{
		this->ResetBattle();
		return false;
	}

	if(!m_pOwner->IsAtkable(pTarget))
	{
		this->ResetBattle();
		return false;
	}

	if(pTarget->IsWing() && !m_pOwner->IsWing() && !(m_pOwner->IsBowman() || m_pOwner->IsSimpleMagicAtk()))
	{
		this->ResetBattle();
		return false;
	}

	int nDistance = 0;
	if (m_pOwner->IsMonster())
	{
		nDistance = m_pOwner->GetDistance(pTarget->QueryMapThing());
	}
	else
	{
		int nPosX = 0, nPosY = 0;
		pTarget->GetFootPrint(nPosX, nPosY);

		nDistance = m_pOwner->GetDistance(nPosX, nPosY);
	}

	if (nDistance > m_pOwner->GetAttackRange(pTarget->GetSizeAdd()))
	{
		this->ResetBattle();
		return false;
	}
	return true;
}

BOOL CBattleSystem::CreateBattle(OBJID idTarget)
{
	if (idTarget == ID_NONE)
		return false;

	m_idTarget	= idTarget;
	return true;
}

void CBattleSystem::ResetBattle()
{
	m_idTarget	= ID_NONE;
}

static int GetDistantMissRate(IRole* pAtker, IRole* pTarget)
{
	if (!pTarget->IsMonster() || !pAtker->QueryOwnerUser())
		return 0;

	int nGap = pTarget->GetLev() - pAtker->GetLev() - CMonster::GetNameBand(pAtker->GetLev()) + 1;
	if (nGap <= 0)
		return 0;
	return __max(0, __min(50, 5*nGap) - pAtker->GetLuck());
}

BOOL CBattleSystem::IsTargetDodged(IRole* pAtker, IRole* pTarget)
{
	if (!pAtker || !pTarget)
		return true;	

	if (pTarget->QueryMagic() && pTarget->QueryMagic()->IsInLaunch())
		return true;

	CUser* pTargetUser = NULL;
	pTarget->QueryObj(OBJ_USER, IPP_OF(pTargetUser));
	int nHitRate = 100 + (int)pAtker->GetDexterity()/2 + (int)pAtker->GetAtkHitRate() + pAtker->GetLuck() - (int)pTarget->GetDdg();
	nHitRate = ::CutRange(nHitRate, 10, 90);
	if (pAtker->IsBowman())
		nHitRate -= GetDistantMissRate(pAtker, pTarget);
	nHitRate = ::CutRange(pAtker->AdjustHitRate(nHitRate), 0, 100);

#ifdef _DEBUG
	CUser* pAtkerUser = NULL;
	pAtker->QueryObj(OBJ_USER, IPP_OF(pAtkerUser));
	
	if (pAtkerUser)
		pAtkerUser->SendSysMsg(_TXTATR_NORMAL, "HitRate: %d", nHitRate);

	if (pTargetUser)
		pTargetUser->SendSysMsg(_TXTATR_NORMAL, "Monster HitRate: %d", nHitRate);
#endif

	return  (::RandGet(100) >= nHitRate);
}

int CBattleSystem::CalcPower(int nMagic, IRole* pAtker, IRole* pTarget, int* pAdjustAtk, bool bCanDodge)
{
	int	nPower	= 0;

	if (nMagic != MAGICTYPE_NONE && ::RandGet(100) < GetDistantMissRate(pAtker, pTarget))
		return 0;
	if (!(bCanDodge && CBattleSystem::IsTargetDodged(pAtker, pTarget)))
	{
		if(nMagic == MAGICTYPE_NONE)
		{
			nPower += CBattleSystem::CalcAttackPower(pAtker, pTarget, pAdjustAtk);
		}
		else
		{
			nPower += CMagic::CalcMagicPower(pAtker, pTarget, pAdjustAtk);

			if (nMagic == MAGICTYPE_XPSKILL)
			{
				CUser* pUser = NULL;
				if (pTarget->QueryObj(OBJ_USER, IPP_OF(pUser)))
					nPower /= 50;
			}
		}
	}

	if (nPower > 0)
	{
		CMonster* pMonster = NULL;
		if (pAtker->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
		{
			nPower = pMonster->AdjustFrenzy2Dmg(nPower);
		}

		IStatus* pStatus = NULL;
		if (pStatus = pAtker->QueryStatus(STATUS_TEAMATTACK))
		{
			nPower	+= nPower*pStatus->GetPower()/100;
		}
		if (pStatus = pAtker->QueryStatus(STATUS_FRENZY))
		{
			if (pAtker->GetLife()*100/pAtker->GetMaxLife() < 50)
				nPower = ::MulDiv(nPower, 100+pStatus->GetPower(), 100);
		}
		if (pStatus = pAtker->QueryStatus(STATUS_EXTRA_POWER))
		{
			int nMultiple	= 2;
			if (pTarget->IsMonster())
				nMultiple	= 10;
			nPower *= nMultiple;
		}
		
		if (pStatus = pAtker->QueryStatus(STATUS_ATKER_DAMAGE))
		{
			nPower = ::CutTrail(0, CRole::AdjustDataEx(nPower, pStatus->GetPower()));
		}

		if (pStatus = pTarget->QueryStatus(STATUS_DAMAGE))
		{
			nPower = ::CutTrail(0, CRole::AdjustDataEx(nPower, pStatus->GetPower()));
		}

		if (pStatus = pTarget->QueryStatus(STATUS_FRENZY))
		{
			if (pTarget->GetLife()*100/pTarget->GetMaxLife() < 50)
				nPower -= __min(nPower, nPower*pStatus->GetPower()/100);
		}
		if (pStatus = pTarget->QueryStatus(STATUS_TEAMDEFENCE))
		{
			nPower	= nPower*__max(0, 100-(int)pStatus->GetPower())/100;
		}

		if (pStatus = pAtker->QueryStatus(STATUS_TRUCULENCE))
		{
			int nPercent = 150;
			nPercent -= (pAtker->GetMaxLife()-pAtker->GetLife())*100 / pAtker->GetMaxLife();
			nPower	= MulDiv(nPower, nPercent, 100);
		}

		if (pStatus = pTarget->QueryStatus(STATUS_TEAMSPIRIT))
		{
			CUser* pUser = NULL;
			pTarget->QueryObj(OBJ_USER, IPP_OF(pUser));

			if (pUser)
			{
				CTeam* pTeam = pUser->GetTeam();
				if (pTeam)
				{
					nPower	= pTeam->ShareDamage(nPower, pTarget->GetID());
				}
			}
		}
	}
	
	return nPower;
}

int CBattleSystem::CalcAttackPower(IRole* pAtker, IRole* pTarget, int* pAdjustAtk, int* pAdjustDef)
{
	CHECKF(pAtker && pTarget);

	CUser* pUser = NULL;
	pAtker->QueryObj(OBJ_USER, IPP_OF(pUser));

	int nMaxRand = 50 + pAtker->GetLuck();
	int nAtk = 0;
	if(::RandGet(100) < nMaxRand)
		nAtk = pAtker->GetMaxAtk() - ::RandGet((pAtker->GetMaxAtk()-pAtker->GetMinAtk()) / 2);
	else
		nAtk = pAtker->GetMinAtk() + ::RandGet((pAtker->GetMaxAtk()-pAtker->GetMinAtk()) / 2);

	if (pUser)
	{
#ifdef _DEBUG
		pUser->SendSysMsg(_TXTATR_NORMAL, "atk org value: %d", nAtk);
#endif
	}

	nAtk	= pAtker->AdjustAttack(nAtk);
	if(pAdjustAtk)
	{
		if(*pAdjustAtk)
			nAtk = ::CutTrail(0, CRole::AdjustDataEx(nAtk, *pAdjustAtk));
		
		*pAdjustAtk = nAtk;
	}

	int nRawDef	= pTarget->GetDef();
#ifdef _DEBUG
	if (pUser)
		pUser->SendSysMsg(_TXTATR_NORMAL, "target row def: +%d", nRawDef);
#endif

	int nDef = pTarget->AdjustDefence(nRawDef);
	if(pAtker->IsBowman())
		nDef = pTarget->AdjustBowDefence(nDef);
#ifdef	PALED_DEBUG
#endif

	if(pAdjustDef)
	{
		if(*pAdjustDef)
			nDef = ::CutTrail(0, CRole::AdjustDataEx(nDef, *pAdjustDef));
		
		*pAdjustDef	= nDef;
	}

	int	nDamage	= nAtk - nDef;
	if (pAtker->QueryOwnerUser() && pTarget->IsMonster())
	{
		CMonster* pMonster;
		if(pTarget->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)) && !pMonster->IsEquality())
			nDamage	= CBattleSystem::CalcDamageUser2Monster(nAtk, nDef, pAtker->GetLev(), pTarget->GetLev());
		nDamage = pTarget->AdjustWeaponDamage(nDamage);
		nDamage	= CBattleSystem::AdjustMinDamageUser2Monster(nDamage, pAtker, pTarget);
	}
	else if(pAtker->IsMonster() && pTarget->QueryOwnerUser())
	{
		CMonster* pMonster;
		if(pAtker->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)) && !pMonster->IsEquality())
			nDamage	= CBattleSystem::CalcDamageMonster2User(nAtk, nDef, pAtker->GetLev(), pTarget->GetLev());
		nDamage = pTarget->AdjustWeaponDamage(nDamage);
		nDamage	= CBattleSystem::AdjustMinDamageMonster2User(nDamage, pAtker, pTarget);
	}
	else
	{
		nDamage	= pTarget->AdjustWeaponDamage(nDamage);
	}

	return ::CutTrail(0, nDamage);
}

int	CBattleSystem::AdjustMinDamageUser2Monster(int nDamage, IRole* pAtker, IRole* pTarget)
{
	int nMinDamage = 1;
	nMinDamage += pAtker->GetLev() / 10;

	CUser* pUser;
	if(!pAtker->QueryObj(OBJ_USER, IPP_OF(pUser)))
		return ::CutTrail(nMinDamage, nDamage);

	CItem* pItem = pUser->GetWeaponR();
	if(pItem)
	{
		nMinDamage += pItem->GetQuality();
	}

	return ::CutTrail(nMinDamage, nDamage);
}

int	CBattleSystem::AdjustMinDamageMonster2User(int nDamage, IRole* pAtker, IRole* pTarget)
{
	int nMinDamage = 7;

	if(nDamage >= nMinDamage || pTarget->GetLev() <= 15)
		return nDamage;

	CUser* pUser;
	if(!pTarget->QueryObj(OBJ_USER, IPP_OF(pUser)))
		return ::CutTrail(nMinDamage, nDamage);

	for(int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		switch(i)
		{
		case	ITEMPOSITION_HELMET:
		case	ITEMPOSITION_NECKLACE:
		case	ITEMPOSITION_ARMOR:
			{
				CItem* pItem = pUser->GetEquipItemByPos(i);
				if(pItem)
				{
					nMinDamage -= pItem->GetQuality() / 5;
				}
			}
			break;
		}
	}
	nMinDamage = ::CutTrail(1, nMinDamage);

	return ::CutTrail(nMinDamage, nDamage);
}

int CBattleSystem::CalcDamageUser2Monster(int nAtk, int nDef, int nAtkLev, int nDefLev)
{
	if(nAtkLev > 120)
		nAtkLev = 120;

	int nBand = CMonster::GetNameBand(nAtkLev);
	int nDeltaLev = nAtkLev - nDefLev;
	if (nDeltaLev >= 2*nBand)
		nAtk = nAtk*3/2;
	else if (nDeltaLev >= nBand)
		nAtk = nAtk*6/5;

	return ::CutTrail(0, nAtk-nDef);
}
int CBattleSystem::CalcDamageMonster2User(int nAtk, int nDef, int nAtkLev, int nDefLev)
{
	if(nAtkLev > 120)
		nAtkLev = 120;

	int nBand = CMonster::GetNameBand(nAtkLev);
	int nAdd = nAtkLev <= 19 ? 14 : nAtkLev <= 49 ? 50 : nAtkLev <= 85 ? 96 : nAtkLev <= 112 ? 140 : 165;
	int nDeltaLev = nAtkLev - nDefLev;
	if (nDeltaLev >= 2*nBand)
		nAtk += 2*nAdd;
	else if (nDeltaLev >= nBand)
		nAtk += nAdd;

	return ::CutTrail(0, nAtk-nDef);
}
int CBattleSystem::AdjustExp(int nDamage, int nAtkLev, int nDefLev)
{
	if(nAtkLev > 120)
		nAtkLev = 120;

	int nExp = nDamage;

	int nNameType = CMonster::GetNameType(nAtkLev, nDefLev);
	int nDeltaLev = nAtkLev - nDefLev;
	if (nNameType == NAME_GREEN)
	{
		if (nDeltaLev < 2*CMonster::GetNameBand(nAtkLev))
			nExp = nExp * 70 / 100;
		else if (nDeltaLev <= 10)
			nExp = nExp * 20 / 100;
		else if (nDeltaLev > 10 && nDeltaLev <= 20)
			nExp = nExp * 10 / 100;
		else if (nDeltaLev > 20)
			nExp = nExp * 5 / 100;
	}
	else if (nNameType == NAME_RED)
	{
		nExp *= 1.3;
	}
	else if (nNameType == NAME_BLACK)
	{
		if (nDeltaLev >= -10)
			nExp *= 1.5;
		else if (nDeltaLev >= -20 && nDeltaLev < -10)
			nExp *= 1.8;
		else if (nDeltaLev < -20)
			nExp *= 2.3;
	}

	return ::CutTrail(0, nExp);
}

int CBattleSystem::AdjustDrop(int nDrop, int nAtkLev, int nDefLev)
{
	if(nAtkLev > 120)
		nAtkLev = 120;

	if(nAtkLev - nDefLev > 0)
	{
		int nDeltaLev = nAtkLev - nDefLev;
		if(1<nAtkLev && nAtkLev<=19)
		{
			if(nDeltaLev<3)
				;
			else if(3 <= nDeltaLev && nDeltaLev < 6)
				nDrop=nDrop/5;
			else
				nDrop=nDrop/10;
		}
		else if(19<nAtkLev && nAtkLev<=49)
		{
			if(nDeltaLev<5)
				;
			else if(5 <= nDeltaLev && nDeltaLev < 10)
				nDrop=nDrop/5;
			else
				nDrop=nDrop/10;
		}
		else if(49<nAtkLev && nAtkLev<=85)
		{
			if(nDeltaLev<4)
				;
			else if(4 <= nDeltaLev && nDeltaLev < 8)
				nDrop=nDrop/5;
			else
				nDrop=nDrop/10;
		}
		else if(85<nAtkLev && nAtkLev<=112)
		{
			if(nDeltaLev<3)
				;
			else if(3 <= nDeltaLev && nDeltaLev < 6)
				nDrop=nDrop/5;
			else
				nDrop=nDrop/10;
		}
		else if(112<nAtkLev && nAtkLev<=120)
		{
			if(nDeltaLev<2)
				;
			else if(2 <= nDeltaLev && nDeltaLev < 4)
				nDrop=nDrop/5;
			else
				nDrop=nDrop/10;
		}
	}

	return ::CutTrail(0, nDrop);
}
