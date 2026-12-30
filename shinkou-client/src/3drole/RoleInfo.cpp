#pragma warning(disable:4786)
#include "basefunc.H"
#include "ani.H"
#include "3dgamemap.H"
#include "role.H"
#include "3droledata.H"
#include "Item.h"

int CRole::GetDir(CMyPos posTarget) const
{
	if (m_Info.posMap.x == posTarget.x && m_Info.posMap.y == posTarget.y)
		return this->GetDir();
	int nDir	=CGameMap::GetDirection(m_Info.posMap.x, m_Info.posMap.y, posTarget.x, posTarget.y);
	return (nDir+1)%8;
}

int CRole::GetDir(CRole* pTarget) const
{
	if (!pTarget)
		return this->GetDir();
	if (pTarget->GetID() == this->GetID())
		return this->GetDir();

	CMyPos posTarget;
	pTarget->GetPos(posTarget);

	return this->GetDir(posTarget);
}

DWORD CRole::GetDistance(CRole* pTarget)
{
	CMyPos posTarget;
	pTarget->GetPos(posTarget);

	return __max(abs(m_Info.posMap.x-posTarget.x), abs(m_Info.posMap.y-posTarget.y));
}

BOOL CRole::SetPos(int iPosX, int iPosY)
{
	{
		m_Info.posMap.x	= iPosX;
		m_Info.posMap.y	= iPosY;

		g_objGameMap.Cell2World(m_Info.posMap.x, m_Info.posMap.y, m_Info.posWorld.x,m_Info.posWorld.y);
		g_objGameMap.World2Screen(m_Info.posWorld.x, m_Info.posWorld.y, m_Info.posScr.x, m_Info.posScr.y);

		m_Info.posActionBegin = m_Info.posActionEnd = m_Info.posWorld;
	}

	return true;
}

void CRole::Say(const char* pszWords)
{
	if (!pszWords)
		return;

	m_objSayHello.SetWords(pszWords);
}

BOOL CRole::IsMouseFocus(int evtMouse)
{
	if(!m_pIRoleView)
		return false;
	int nMouseX, nMouseY;
	int evtNow	=::MouseCheck(nMouseX, nMouseY);
	if(_MOUSE_NONE != evtMouse && evtMouse != evtNow)
		return false;

	int nBgViewportX, nBgViewportY;
	g_objGameMap.GetBgViewport(nBgViewportX, nBgViewportY);
	g_objGameMap.MapScaleMousePos(nMouseX, nMouseY);
	if(this->GetRoleType() == _ROLE_BOOTH_NPC)
	{
		CMyPos posCell;
		this->GetPos(posCell);
		nBgViewportX = posCell.x;
		nBgViewportY = posCell.y;
		CMyPos posMyCell;
		g_objGameMap.Screen2Cell(nMouseX, nMouseY, posMyCell.x, posMyCell.y);
		nMouseX	= posMyCell.x;
		nMouseY = posMyCell.y;
	}

	if (!m_pIRoleView->HitTest(nMouseX, nMouseY+m_Info.nFlyOffset, nBgViewportX, nBgViewportY))
		return false;

	return true;
}

BOOL CRole::IsVisible(void)
{
	CMyPos posCell;
	this->GetPos(posCell);
	return g_objGameMap.IsPosVisible(posCell, 2);
}

BOOL CRole::IsMoving(void)
{
	BOOL bReal = false;
	switch (this->GetActionType())
	{
	case _ACTION_WALKL:
	case _ACTION_WALKR:
	case _ACTION_WALKL_I:
	case _ACTION_WALKR_I:
	case _ACTION_RUNL:
	case _ACTION_RUNL_I:
	case _ACTION_RUNR:
	case _ACTION_RUNR_I:
	case _ACTION_JUMP:
	case _ACTION_JUMP_BACK:
	case _ACTION_JUMP_RUN:
	case _ACTION_JUMP_ATK:

	case _ACTION_BUMP:
	case _ACTION_POPOFF:
		bReal = true;
		break;

	default:
		break;
	}

	return bReal;
}

BOOL CRole::IsBumpBackEnable(void)
{
	BOOL bBackEnable = false;
	switch(this->GetRoleType())
	{
	case _ROLE_PLAYER:
	case _ROLE_HERO:
	case _ROLE_MONSTER:
		bBackEnable = true;
		break;
	}

	return bBackEnable;
}

void CRole::GetPrePos(int& nPosX, int& nPosY)
{
	nPosX	=m_Info.posMap.x-_DELTA_X[m_Info.iDirection];
	nPosY	=m_Info.posMap.y-_DELTA_Y[m_Info.iDirection];
}

BOOL CRole::TestStatus(DWORD dwStatus)
{
	return ((m_dwStatus&dwStatus) == dwStatus);
}

void CRole::SetName	(const char* pszName)
{
	if (!pszName || strlen(pszName) >= _MAX_NAMESIZE)
		return;

	strcpy(m_Info.szName, pszName);
}

int CRole::TestAniEffect(const char* pszEffect)
{
	int nAmount = m_dequeAniEffect.size();
	if(nAmount == 0)
		return 0;
	for(int i = 0; i < nAmount; i ++)
	{
		CAniEffect* pAniEffect = m_dequeAniEffect[i];
		if(pAniEffect && (0 == strcmp(pszEffect, pAniEffect->GetIndex())))
			return pAniEffect->GetLoopTime();		
	}
	return 0;
}

BOOL CRole::AddAniEffect(const char* pszEffect)
{
	CAniEffect* pAniEffect	=new CAniEffect;
	if (!pAniEffect)
		return false;

	if (!pAniEffect->Create(pszEffect))
	{
		SAFE_DELETE(pAniEffect);
		return false;
	}

	m_dequeAniEffect.push_back(pAniEffect);
	return true;
}

void CRole::ProcessAniEffect()
{
	int nEffectCount	=m_dequeAniEffect.size();
	for (int i=nEffectCount-1; i>=0 ; i--)
	{
		CAniEffect* pAniEffect	=m_dequeAniEffect[i];
		if (pAniEffect)
		{
			if (!pAniEffect->Process())
			{
				m_dequeAniEffect.erase(m_dequeAniEffect.begin()+i);
				SAFE_DELETE(pAniEffect);
			}
		}
	}

	m_objEffect.Process();
}

void CRole::ShowAniEffect(int nPosX, int nPosY)
{
	int nEffectCount	=m_dequeAniEffect.size();
	for (int i=nEffectCount-1; i>=0 ; i--)
	{
		CAniEffect* pAniEffect	=m_dequeAniEffect[i];
		if (pAniEffect)
			pAniEffect->Show(nPosX, nPosY);
	}
}

void CRole::ClrAniEffect(const char* pszEffect)
{
	if (!pszEffect)
	{
		int nEffectCount	=m_dequeAniEffect.size();
		for (int i=0; i<nEffectCount; i++)
		{
			CAniEffect* pAniEffect	=m_dequeAniEffect[i];
			if (pAniEffect)
				SAFE_DELETE(pAniEffect);
		}

		m_dequeAniEffect.clear();
	}
	else
	{
		int nEffectCount	=m_dequeAniEffect.size();
		for (int i=0; i<nEffectCount; i++)
		{
			CAniEffect* pAniEffect	=m_dequeAniEffect[i];
			if (pAniEffect)
			{
				if (0 == strcmp(pszEffect, pAniEffect->GetIndex()))
					pAniEffect->Init();
			}
		}
	}
}

void CRole::SetArmor	(OBJID idType)
{
	m_Info.idArmorType = idType;
	if (m_pIRoleView)
		m_pIRoleView->SetVariable(_VAR_ARMOR, idType);
}

void CRole::SetMantle	(OBJID idType)
{
	m_Info.idMantleType = idType;
	if (m_pIRoleView)
		m_pIRoleView->SetVariable(_VAR_MANTLE, idType);
}
void CRole::SetArmet	(OBJID idType)
{
	m_Info.idArmetType = idType;
	if (m_pIRoleView)
		m_pIRoleView->SetVariable(_VAR_ARMET, idType);
}

void CRole::SetRWeapon	(OBJID idType)
{
	m_Info.idRWeaponType = idType;
	if (m_pIRoleView)
	{
		m_pIRoleView->SetVariable(_VAR_RWEAPON, idType);
	}
}

void CRole::SetLWeapon	(OBJID idType)
{
	m_Info.idLWeaponType = idType;
	if(idType == _ARROW || idType == _DART)
		return;
	if (m_pIRoleView)
	{
		m_pIRoleView->SetVariable(_VAR_LWEAPON, idType);
	}
}
void CRole::SetMount	(OBJID idType)
{
	m_Info.idMountType = idType;
	if (m_pIRoleView)
		m_pIRoleView->SetVariable(_VAR_MOUNT, idType);
}

BOOL CRole::IsAttacking(void)
{
	BOOL bTrue = false;
	switch (this->GetActionType())
	{
	case _ACTION_ATTACK0:
	case _ACTION_ATTACK1:
	case _ACTION_ATTACK2:
		bTrue = true;
		break;
	default:
		break;
	}

	return bTrue;
}

int CRole::GetIDType(OBJID id)
{
	if((id >= MONSTERID_FIRST) && (id <= MONSTERID_LAST))
		return _PLAYER_ID_MONSTER;
	if((id >= PETID_FIRST) && (id <= PETID_LAST))
		return _PLAYER_ID_PET;
	if((id >= SYSNPCID_FIRST) && (id <= SYSNPCID_LAST))
		return _PLAYER_ID_SYSNPC;
	if((id >= DYNANPCID_FIRST) && (id <= DYNANPCID_LAST))
		return _PLAYER_ID_DYNNPC;
	if((id >= CALLPETID_FIRST) && (id <= CALLPETID_LAST))
		return _PLAYER_ID_CALLPET;
	if(id >= PLAYER_ID_FIRST)
		return _PLAYER_ID_PLAYER;
	return 0;
}
