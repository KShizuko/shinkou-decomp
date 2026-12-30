#include "Team.h"
#include "Player.h"
#include "GamePlayerSet.h"
#include "Hero.h"
#include "gamedataset.h"
#include "3DGameMap.h"
#include "AllMsg.h"

CTeam::CTeam()
{
	m_setMember.clear();
	this->OpenTeam();
	m_nFocusIndex = 0;
	m_dwTimeBegin = ::TimeGet();
	m_nFocusIndex = -1;
}

CTeam::~CTeam()
{
	this->Destroy();
}
void CTeam::Destroy()
{
	int nAmount = m_setMember.size();
	for(int i = nAmount-1; i >= 0; i --)
	{
		TeamMemberInfo* pInfo = m_setMember[i];
		SAFE_DELETE(pInfo);
	}
	m_setMember.clear();	
}
void CTeam::AddMember(TeamMemberInfo* pInfo)
{
	if(!pInfo)
		return;

	int nAmount = m_setMember.size();
	for(int i = 0; i < nAmount; i ++)
	{
		TeamMemberInfo* pMyInfo = m_setMember[i];
		if(pMyInfo && (pMyInfo->id == pInfo->id))
		{
			memcpy(pMyInfo, pInfo, sizeof(TeamMemberInfo));
			return;
		}
	}
	
	pInfo->m_dwQueryBegin = ::TimeGet();
	m_setMember.push_back(pInfo);
}
void CTeam::DelMember(OBJID idMember)
{
	int nAmount = m_setMember.size();
	for(int i = nAmount-1; i >= 0; i --)
	{
		TeamMemberInfo* pInfo = m_setMember[i];
		if(pInfo && (pInfo->id ==idMember))
		{
			SAFE_DELETE(pInfo);
			m_setMember.erase(m_setMember.begin() + i);
		}
	}
}
TeamMemberInfo* CTeam::GetMemberInfo(OBJID idMember)
{
	int nAmount = m_setMember.size();
	for(int i = 0; i < nAmount; i++)
	{
		TeamMemberInfo* pInfo = m_setMember[i];
		if(pInfo && (pInfo->id == idMember))
		{
			return pInfo;
		}
	}
	return NULL;
}
TeamMemberInfo* CTeam::GetMemberInfoByIndex(int nIndex)
{
	int nAmount = m_setMember.size();
	if((nIndex >= nAmount) || (nIndex < 0))
	{
		return NULL;
	}
	return m_setMember[nIndex];
}
int CTeam::GetMemberInfoAmount()
{
	return m_setMember.size();
}
BOOL CTeam::SetLastApplyID(OBJID idPlayer)
{
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idPlayer);
	if(!pPlayer)
		return false;

	m_idPlayerLastApply = pPlayer->GetID();	
	strcpy(m_szNamePlayerLastApply, pPlayer->GetName());
	return true;
}
TeamMemberInfo* CTeam::CreateNewMemberInfo(char* pszName, OBJID id, DWORD dwFace, DWORD dwHp, DWORD dwMaxHp, DWORD dwLook)
{
	if(!pszName)
		return NULL;

	TeamMemberInfo* pInfo = new TeamMemberInfo;
	if(!pInfo)
		return NULL;
	
	strcpy(pInfo->szName, pszName);
	pInfo->id = id;
	pInfo->dwFace = dwFace;
	pInfo->dwHp = dwHp;
	pInfo->dwMaxHp = dwMaxHp;
	pInfo->dwLook = dwLook;
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(pInfo->id);
	if(!pPlayer)
	{
		pInfo->bActive = false;
	}
	else
	{
		pInfo->bActive = true;
	}
	return pInfo;
}
void CTeam::Process()
{
	int nAmount = m_setMember.size();
	for(int i = 0; i < nAmount; i ++)
	{
		TeamMemberInfo* pInfo = m_setMember[i];
		if(pInfo)
		{
			if(pInfo->id != g_objHero.GetID())
			{
				CPlayer* pPlayer = g_objPlayerSet.GetPlayer(pInfo->id);
				if(!pPlayer)
				{
					pInfo->bActive = false;
				}
				else
				{
					pInfo->bActive = true;
				}
			}
		}
	}
}
