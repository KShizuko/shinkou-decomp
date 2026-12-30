#include "basefunc.h"
#include "Player.h"
#include "Hero.h"
#include "gamedataset.h"
#include "GamePlayerSet.h"
#include "../NdSound/NdSound.h"
#include "3DGameMap.h"
#include "3DRoleData.h"
#include "pet.h"

BOOL	CPlayer::s_bShowName	=false;
HANDLE	CPlayer::s_hHeap		=NULL;
UINT	CPlayer::s_uNumAllocsInHeap	=0;

void * CPlayer::operator new(size_t size)
{
	if (!s_hHeap)
	{
		s_hHeap	=::HeapCreate(0, 0, 0);
		if (!s_hHeap)
			return NULL;
	}
	void* p	=::HeapAlloc(s_hHeap, HEAP_ZERO_MEMORY, size);
	if (p)
	{
		s_uNumAllocsInHeap++;
	}
	return p;
}

void CPlayer::operator delete(void* p)
{
	if (!s_hHeap || s_uNumAllocsInHeap <= 0)
		return;

	if (::HeapFree(s_hHeap, 0, p))
	{
		s_uNumAllocsInHeap--;
	}

	if (s_uNumAllocsInHeap <= 0)
	{
		if (::HeapDestroy(s_hHeap))
			s_hHeap	=NULL;
	}
}

BOOL CPlayer::IsValidPt(void* p)
{
	if (!s_hHeap || !p)
		return false;

	if ((DWORD)p < 0x00010000 || (DWORD)p >= 0x7FFEFFFF)
		return false;

	if (::IsBadCodePtr((FARPROC)p))
		return false;

	BOOL bOk = ::HeapValidate(s_hHeap, 0, p);
	if(bOk == false)
		int kkk = 1;
	return bOk;
}

CPlayer::CPlayer()
{
	memset(&m_infoPlayer, 0L, sizeof(m_infoPlayer));
	m_nType = MAP_PLAYER;
	const DWORD MaxPhysicalForce = 100;
	m_infoPlayer.dwMaxPhysicalForce = MaxPhysicalForce;
	strcpy(m_szCryOut, "");
	m_infoPlayer.dwKoAmount = 0;
	m_dwKoScale = 0;
	m_pFD = CFDword::CreateNew(::GetDate(), 16);
	m_pSprite = NULL;
	m_infoPlayer.idShowSyndicate = ID_NONE - 1;
}
CPlayer::~CPlayer()
{
	SAFE_DELETE(m_pSprite);
	SAFE_DELETE(m_pFD);
}

void CPlayer::Show(void* pInfo)
{
	if(this->TestStatus(0x00400000))
		this->SetARGB(0x33000000 | (this->GetARGB() & 0x00ffffff));
	CRole::Show();
	if (this->GetID() == g_objHero.GetID() && g_objHero.IsShowLife())
		this->ShowLife();
	if (g_objHero.GetTeamMemberInfoByID(this->GetID()))
		this->ShowLife();
	if (this->IsMouseFocus())
	{
		this->ShowInfo();
	}
	else
	{
		if (CPlayer::s_bShowName || g_objGameMap.GetShowPlayerInfoFlag())
		{
			if((this->GetID() >= MONSTERID_FIRST  && this->GetID() <= MONSTERID_LAST)
				&& (this->TestStatus(0x00000800) || this->TestStatus(USERSTATUS_DIE)))
			{
			}
			else
			{
				this->ShowName();
				this->ShowSyndicate();
				this->ShowKoAmount(false);
			}
		}
	}
	CMyPos posNum;
	posNum.x = m_Info.posScr.x;
	posNum.y = m_Info.posScr.y-100;
	m_objZoomNum.Show(posNum);
}

void CPlayer::ShowLife()
{
	CMySize sizeFont;
	sizeFont.iHeight	=CMyBitmap::GetFontSize();
	sizeFont.iWidth		=sizeFont.iHeight/2;
	if(this->GetRoleType() == _ROLE_SYNFLAG_NPC &&
		this->GetData(CPlayer::_PLAYER_LIFE)>0 && this->GetMaxLife()>0)
	{
		DWORD dwBloodColor;
		DWORD dwLife = this->GetData(CPlayer::_PLAYER_LIFE);
		DWORD dwMaxLife = this->GetMaxLife();
		if(dwLife > 20000000)
			dwBloodColor = _COLOR_GREEN;
		else if(dwLife > 10000000)
			dwBloodColor = _COLOR_YELLOW;
		else
			dwBloodColor = _COLOR_RED;
		int nBarAmount = dwMaxLife/2000000;
		if(nBarAmount * 2000000 < dwMaxLife)
			nBarAmount ++;
		if(nBarAmount > 5)
			nBarAmount = 5;
		int nBarWidth = 50, nBarHeight = 4;
		int nNameShowOffset = this->GetZoomPercent()*OFFSET_NAMESHOW/100;
		int nShowX	=m_Info.posScr.x-nBarWidth/2;
		int nShowY	=m_Info.posScr.y-nNameShowOffset-50;
		dwLife = dwLife%(10000000+1);
		for(int i = 0; i < nBarAmount; i ++)
		{
			CMyPos posBegin, posEnd;
			posBegin.x = nShowX;
			posBegin.y = nShowY-nBarHeight*i*2;
			posEnd.x   = nShowX+nBarWidth;
			posEnd.y   = nShowY+nBarHeight-nBarHeight*i*2;
			if (m_Info.idMountType)
			{
				posBegin.y -= 60;
				posEnd.y -= 60;
			}
			g_objGameMap.MapScaleShowPos(posBegin.x, posBegin.y);
			g_objGameMap.MapScaleShowPos(posEnd.x, posEnd.y);
			CMyBitmap::ShowBlock(posBegin.x, posBegin.y, posEnd.x, posEnd.y, 0x55000000+_COLOR_GRAY);
			DWORD dwCurrentMaxLife = 2000000;
			DWORD dwCurrentLife;
			if(dwLife > dwCurrentMaxLife*i)
				dwCurrentLife = dwLife - dwCurrentMaxLife*i;
			else
				dwCurrentLife = 0;
			if(dwCurrentLife > dwCurrentMaxLife)
				dwCurrentLife = dwCurrentMaxLife;
			int nLifeBarLen;
			if(dwCurrentMaxLife == 0)
				nLifeBarLen = 0;
			else
				nLifeBarLen = nBarWidth*dwCurrentLife/dwCurrentMaxLife;
			posBegin.x = nShowX;
			posBegin.y = nShowY-nBarHeight*i*2;
			posEnd.x   = nShowX+nLifeBarLen;
			posEnd.y   = nShowY+nBarHeight-nBarHeight*i*2;
			if (m_Info.idMountType)
			{
				posBegin.y -= 60;
				posEnd.y -= 60;
			}
			g_objGameMap.MapScaleShowPos(posBegin.x, posBegin.y);
			g_objGameMap.MapScaleShowPos(posEnd.x, posEnd.y);
			CMyBitmap::ShowBlock(posBegin.x, posBegin.y, posEnd.x, posEnd.y, 0xff000000+dwBloodColor);
		}
	}
	else if (g_objHero.GetTeamMemberInfoByID(this->GetID())!=NULL)
	{
		TeamMemberInfo* pTeamMemberInfo = g_objHero.GetTeamMemberInfoByID(this->GetID());
		if (pTeamMemberInfo == NULL)
			return;
		if (pTeamMemberInfo->dwHp == 0 && pTeamMemberInfo->dwMaxHp == 0)
			return;
		g_objGameMap.World2Screen(m_Info.posWorld.x, m_Info.posWorld.y, m_Info.posScr.x, m_Info.posScr.y);
		int nNameShowOffset = this->GetZoomPercent()*OFFSET_NAMESHOW/100;
		int nShowX	=m_Info.posScr.x-34;
		int nShowY	=m_Info.posScr.y-nNameShowOffset-20;
		CMyPos posBegin, posEnd;
		posBegin.x = nShowX;
		posBegin.y = nShowY;
		posEnd.x   = nShowX+68;
		posEnd.y   = nShowY+6;
		if (m_Info.idMountType)
		{
			posBegin.y -= 60;
			posEnd.y -= 60;
		}
		g_objGameMap.MapScaleShowPos(posBegin.x, posBegin.y);
		g_objGameMap.MapScaleShowPos(posEnd.x, posEnd.y);
		CMyBitmap::ShowBlock(posBegin.x-1, posBegin.y-1, posEnd.x+1, posEnd.y+1, 0x777F7F7F);
		int nBlocks = pTeamMemberInfo->dwHp*10/pTeamMemberInfo->dwMaxHp;
		for (int i = 0; i < nBlocks; i++)
		{
			posBegin.x = nShowX;
			posBegin.y = nShowY;
			posEnd.x   = nShowX+6;
			posEnd.y   = nShowY+6;
			if (m_Info.idMountType)
			{
				posBegin.y -= 60;
				posEnd.y -= 60;
			}
			g_objGameMap.MapScaleShowPos(posBegin.x, posBegin.y);
			g_objGameMap.MapScaleShowPos(posEnd.x, posEnd.y);
			CMyBitmap::ShowBlock(posBegin.x, posBegin.y, posEnd.x, posEnd.y, 0xffffff00);
			nShowX += 7;
		}
	}
	else if (this->GetID() == g_objHero.GetID() &&
			this->GetData(CPlayer::_PLAYER_LIFE)>0 && g_objHero.GetMaxLife()>0)
	{
		g_objGameMap.World2Screen(m_Info.posWorld.x, m_Info.posWorld.y, m_Info.posScr.x, m_Info.posScr.y);
		int nNameShowOffset = this->GetZoomPercent()*OFFSET_NAMESHOW/100;
		int nShowX	=m_Info.posScr.x-34;
		int nShowY	=m_Info.posScr.y-nNameShowOffset-20;
		CMyPos posBegin, posEnd;
		posBegin.x = nShowX;
		posBegin.y = nShowY;
		posEnd.x   = nShowX+68;
		posEnd.y   = nShowY+6;
		if (m_Info.idMountType)
		{
			posBegin.y -= 60;
			posEnd.y -= 60;
		}
		g_objGameMap.MapScaleShowPos(posBegin.x, posBegin.y);
		g_objGameMap.MapScaleShowPos(posEnd.x, posEnd.y);
		CMyBitmap::ShowBlock(posBegin.x-1, posBegin.y-1, posEnd.x+1, posEnd.y+1, 0x777F7F7F);
		int nLife = this->GetData(CPlayer::_PLAYER_LIFE);
		int nMaxLife = g_objHero.GetMaxLife();
		int nBlocks = this->GetData(CPlayer::_PLAYER_LIFE)*10/g_objHero.GetMaxLife();
		for (int i = 0; i < nBlocks; i++)
		{
			posBegin.x = nShowX;
			posBegin.y = nShowY;
			posEnd.x   = nShowX+6;
			posEnd.y   = nShowY+6;
			if (m_Info.idMountType)
			{
				posBegin.y -= 60;
				posEnd.y -= 60;
			}
			g_objGameMap.MapScaleShowPos(posBegin.x, posBegin.y);
			g_objGameMap.MapScaleShowPos(posEnd.x, posEnd.y);
			CMyBitmap::ShowBlock(posBegin.x, posBegin.y, posEnd.x, posEnd.y, 0xffffff00);
			nShowX += 7;
		}
	}
	else if (this->IsNpc() &&
			this->GetData(CPlayer::_PLAYER_LIFE)>0 && this->GetMaxLife()>0)
	{
		int nBarWidth = 50, nBarHeight = 4;
		int nNameShowOffset = this->GetZoomPercent()*OFFSET_NAMESHOW/100;
		int nShowX	=m_Info.posScr.x-nBarWidth/2;
		int nShowY	=m_Info.posScr.y-nNameShowOffset+1;
		CMyPos posBegin, posEnd;
		posBegin.x = nShowX;
		posBegin.y = nShowY;
		posEnd.x   = nShowX+nBarWidth;
		posEnd.y   = nShowY+nBarHeight;
		if (m_Info.idMountType)
		{
			posBegin.y -= 60;
			posEnd.y -= 60;
		}
		g_objGameMap.MapScaleShowPos(posBegin.x, posBegin.y);
		g_objGameMap.MapScaleShowPos(posEnd.x, posEnd.y);
		CMyBitmap::ShowBlock(posBegin.x, posBegin.y, posEnd.x, posEnd.y, 0x55000000+_COLOR_GRAY);
		int nLifeBarLen = nBarWidth*this->GetData(CPlayer::_PLAYER_LIFE)/this->GetMaxLife();
		posBegin.x = nShowX;
		posBegin.y = nShowY;
		posEnd.x   = nShowX+nLifeBarLen;
		posEnd.y   = nShowY+nBarHeight;
		if (m_Info.idMountType)
		{
			posBegin.y -= 60;
			posEnd.y -= 60;
		}
		g_objGameMap.MapScaleShowPos(posBegin.x, posBegin.y);
		g_objGameMap.MapScaleShowPos(posEnd.x, posEnd.y);
		CMyBitmap::ShowBlock(posBegin.x, posBegin.y, posEnd.x, posEnd.y, 0xffB80303);
	}
}

void CPlayer::ShowName(void)
{
	if (this->GetID() != g_objHero.GetID())
		this->ShowLife();
	CMySize sizeFont;
	sizeFont.iHeight	=CMyBitmap::GetFontSize();
	sizeFont.iWidth		=sizeFont.iHeight/2;
	g_objGameMap.World2Screen(m_Info.posWorld.x, m_Info.posWorld.y, m_Info.posScr.x, m_Info.posScr.y);
	const char* pszString	=this->GetName();
#ifdef _DEBUG
	char szID[256] = "";
	if (this->IsNpc())
	{
		sprintf(szID, "%s[%u]", pszString, this->GetID());
		pszString = szID;
	}
	if (this->IsMyPet())
	{
		CPet* pPet = (CPet*)this;
		CMyPos posC;
		pPet->GetPos(posC);
		pszString = szID;
	}
#endif
	int iInfoLen	=strlen(pszString);
	if (iInfoLen <= 0)
		return;
	static DWORD dwNameFlashTimer = ::TimeGet();
	DWORD dwColor = _COLOR_WHITE;
	if (this->IsNpc())
	{
		DWORD dwHeroLev = g_objHero.GetLev();
		if (m_nDefy)
			dwColor = g_objHero.GetMonsterNameColor(this->GetLev());
		else if(dwHeroLev >= this->GetLev()+10)
			dwColor = _COLOR_GREEN;
		else if(this->GetLev() >= dwHeroLev+10 && this->GetLev() < dwHeroLev+20)
			dwColor = _COLOR_RED;
		else if(this->GetLev() < dwHeroLev+20)
			dwColor = _COLOR_WHITE;
		else
			dwColor = _COLOR_BLACK;
	}
	else
	{
		if (this->TestStatus(USERSTATUS_DARKRED))
			dwColor = _COLOR_RED;
		else if (this->TestStatus(USERSTATUS_RED))
			dwColor = _COLOR_YELLOW;
		if (this->TestStatus(USERSTATUS_RED) && this->TestStatus(USERSTATUS_DARKRED))
			dwColor = _COLOR_BLACK;
		if(this->TestStatus(0x00000001))
		{
			int nFrame = (::TimeGet() - dwNameFlashTimer)/200;
			if(nFrame > nFrame/2*2)
				dwColor = _COLOR_RED;
			else
				dwColor = _COLOR_WHITE;
		}
		if(this->TestStatus(0x20000000))
		{
			int nFrame = (::TimeGet() - dwNameFlashTimer)/200;
			if(nFrame > nFrame/2*2)
				dwColor = _COLOR_BLUE;
			else
				dwColor = _COLOR_WHITE;
		}
	}
	int nNameShowOffset = this->GetZoomPercent()*OFFSET_NAMESHOW/100;
	int nShowX	=m_Info.posScr.x-sizeFont.iWidth*iInfoLen/2;
	int nShowY	=m_Info.posScr.y- nNameShowOffset - sizeFont.iHeight;
	if(this->GetRoleType() == _ROLE_BOOTH_NPC)
	{
		char szTemp[64];
		const OBJID idStr = 100124;
		sprintf(szTemp, "%s%s", pszString, g_objGameDataSet.GetStr(idStr));
		g_objGameMap.MapScaleShowPos(nShowX, nShowY);
		{
			DWORD dwBkColor = 0;
			if (((dwColor&0x00ff0000)>>16) < 0x20
					&& ((dwColor&0x00ff00)>>8) < 0x20
					&& (dwColor&0x00ff) < 0x20)
				dwBkColor = 0xaaaaaa;
			CMyPos posShow;
			posShow.x = nShowX+1;
			posShow.y = nShowY+1-this->GetOffsetY();
			g_objGameMap.m_InfoViewManager.AddStringView(szTemp, posShow, dwBkColor);
			posShow.x = nShowX;
			posShow.y = nShowY-this->GetOffsetY();
			g_objGameMap.m_InfoViewManager.AddStringView(szTemp, posShow, dwColor);
		}
	}
	else
	{
		g_objGameMap.MapScaleShowPos(nShowX, nShowY);
		{
			DWORD dwBkColor = 0;
			if (((dwColor&0x00ff0000)>>16) < 0x20
					&& ((dwColor&0x00ff00)>>8) < 0x20
					&& (dwColor&0x00ff) < 0x20)
				dwBkColor = 0xaaaaaa;
			CMyPos posShow;
			posShow.x = nShowX+1;
			posShow.y = nShowY+1-this->GetOffsetY();
			if (m_Info.idMountType)
				posShow.y -= 60;
			g_objGameMap.m_InfoViewManager.AddStringView((char*)pszString, posShow, dwBkColor);
			posShow.x = nShowX;
			posShow.y = nShowY-this->GetOffsetY();
			if (m_Info.idMountType)
				posShow.y -= 60;
			g_objGameMap.m_InfoViewManager.AddStringView((char*)pszString, posShow, dwColor);
		}
	}
}

void CPlayer::ShowSyndicate (void)
{
	if(this->GetSydicateID() == 0)
		return;
	CMySize sizeFont;
	sizeFont.iHeight	=CMyBitmap::GetFontSize();
	sizeFont.iWidth		=sizeFont.iHeight/2;
	int iInfoLen	=strlen(this->GetSyndicate());
	if (iInfoLen <= 0)
		return;
	char szSyndicate[256] = "";
	sprintf(szSyndicate, "%s", this->GetSyndicate());
	char szSyndicateInfo[256] = "";
	switch (this->GetSyndicateRank())
	{
	case RANK_RESERVED:
		if(strlen(this->GetSubSyndicate()) == 0)
			strcpy(szSyndicateInfo, this->GetSyndicate());
		else
			sprintf(szSyndicateInfo, "%s %s", this->GetSyndicate(), this->GetSubSyndicate());
		break;
	case RANK_TEAMLEADER:
	case RANK_SUBASSISTANT:
	case RANK_SUBLEADER:
		sprintf(szSyndicateInfo, "%s %s %s", this->GetSyndicate(), this->GetSubSyndicate(), this->GetSyndicateTitle());
		break;
	case RANK_ASSISTANT:
	case RANK_LEADER:
		sprintf(szSyndicateInfo, "%s %s", this->GetSyndicate(), this->GetSyndicateTitle());
		break;
	}
	iInfoLen = strlen(szSyndicateInfo);
	DWORD dwColor = _COLOR_WHITE;
	DWORD dwSyndicateColor;
	switch(g_objPlayerSet.GetSyndicateStatus(this->GetSydicateID()) )
	{
	case SYNDICATE_ALLY:
		dwSyndicateColor = _COLOR_GREEN;
		break;
	case SYNDICATE_ANTAGONIZE:
		dwSyndicateColor = _COLOR_RED;
		break;
	case SYNDICATE_SELF:
		dwSyndicateColor = _COLOR_YELLOW;
		break;
	case _COLOR_WHITE:
		dwSyndicateColor = SYNDICATE_NORMAL;
		break;
	default:
		dwSyndicateColor = _COLOR_WHITE;
		break;
	}
	int nNameShowOffset = this->GetZoomPercent()*(OFFSET_NAMESHOW+20)/100;
	int nShowX	=m_Info.posScr.x-sizeFont.iWidth*iInfoLen/2;
	int nShowY	=m_Info.posScr.y-nNameShowOffset - sizeFont.iHeight;
	g_objGameMap.MapScaleShowPos(nShowX, nShowY);
	CMyPos posShow;
	posShow.x = nShowX+1;
	posShow.y = nShowY+1-this->GetOffsetY();
	if (m_Info.idMountType)
		posShow.y -= 60;
	g_objGameMap.m_InfoViewManager.AddStringView(szSyndicate, posShow, 0x0);
	posShow.x = nShowX;
	posShow.y = nShowY-this->GetOffsetY();
	if (m_Info.idMountType)
		posShow.y -= 60;
	g_objGameMap.m_InfoViewManager.AddStringView(szSyndicate, posShow, dwSyndicateColor);
	if(strlen(this->GetSubSyndicate()) == 0 && this->GetSyndicateRank() != RANK_RESERVED)
	{
		nShowX += (strlen(szSyndicate)) * sizeFont.iWidth;
		posShow.x = nShowX+1;
		posShow.y = nShowY+1-this->GetOffsetY();
		if (m_Info.idMountType)
			posShow.y -= 60;
		g_objGameMap.m_InfoViewManager.AddStringView(this->GetSyndicateTitle(), posShow, 0x0);
		posShow.x = nShowX;
		posShow.y = nShowY-this->GetOffsetY();
		if (m_Info.idMountType)
			posShow.y -= 60;
		g_objGameMap.m_InfoViewManager.AddStringView(this->GetSyndicateTitle(), posShow, 0x6699ff);
	}
	if(strlen(this->GetSubSyndicate()) != 0)
	{
		posShow.x = nShowX + strlen(szSyndicate) * sizeFont.iWidth;
		posShow.y = nShowY+1-this->GetOffsetY();
		g_objGameMap.m_InfoViewManager.AddAniView("ani/common.ani", "Syndicate", posShow, 0);
		nShowX += (2+strlen(szSyndicate)) * sizeFont.iWidth;
		posShow.x = nShowX+1;
		posShow.y = nShowY+1-this->GetOffsetY();
		if (m_Info.idMountType)
			posShow.y -= 60;
		g_objGameMap.m_InfoViewManager.AddStringView(this->GetSubSyndicate(), posShow, 0x0);
		posShow.x = nShowX;
		posShow.y = nShowY-this->GetOffsetY();
		if (m_Info.idMountType)
			posShow.y -= 60;
		g_objGameMap.m_InfoViewManager.AddStringView(this->GetSubSyndicate(), posShow, dwSyndicateColor);
	}
	if(strlen(this->GetSubSyndicate()) != 0 && this->GetSyndicateRank() != RANK_RESERVED)
	{
		nShowX += (strlen(this->GetSubSyndicate())) * sizeFont.iWidth;
		posShow.x = nShowX+1;
		posShow.y = nShowY+1-this->GetOffsetY();
		if (m_Info.idMountType)
			posShow.y -= 60;
		g_objGameMap.m_InfoViewManager.AddStringView(this->GetSyndicateTitle(), posShow, 0x0);
		posShow.x = nShowX;
		posShow.y = nShowY-this->GetOffsetY();
		if (m_Info.idMountType)
			posShow.y -= 60;
		g_objGameMap.m_InfoViewManager.AddStringView(this->GetSyndicateTitle(), posShow, 0x6699ff);
	}
}

void CPlayer::ShowInfo(void)
{
	if (this->IsNpc())
	{
		this->ShowName();
		if(this->GetRoleType() == _ROLE_STATUARY_NPC)
			this->ShowSyndicate();
		return;
	}
	if(this->GetRoleType() == _ROLE_MOUSE_NPC)
		return;
	this->ShowName();
	this->ShowSyndicate();
}

DWORD CPlayer::SetCommand (CCommand* pCommand)
{
	if (!pCommand)
		return false;
	switch(pCommand->iType)
	{
	case _COMMAND_POSE:
	case _COMMAND_EMOTION:
	case _COMMAND_ACTION:
	case _COMMAND_INTONE:
	case _COMMAND_DIE:
	case _COMMAND_JUMP:
		{
			this->ResetActionData();
			int nCmds = m_infoPlayer.setCmd.size();
			for (int i=0; i<nCmds; i++)
			{
				CCommand cmd = m_infoPlayer.setCmd[i];
				CRole::SetCommand(&cmd);
				CRole::ProcessCommand();
				this->ResetActionData();
			}
			m_infoPlayer.setCmd.clear();
			CRole::SetCommand(pCommand);
		}
		break;
	default:
		m_infoPlayer.setCmd.push_back(*pCommand);
		break;
	}
	return TRUE;
}
void CPlayer::Process(void* pInfo)
{
	this->ProcessSprite(pInfo);
	if(!m_pIRoleView)
		return;
	if(!(m_Info.cmdProc.iType == _COMMAND_EMOTION && (m_Info.cmdProc.nData == 500
		|| m_Info.cmdProc.nData == 501) || (m_Info.cmdProc.iType == _COMMAND_INTONE &&
		m_Info.cmdProc.nData == 510)))
		m_Info.nFlyOffsetGoal = 0;
	this->ProcessAniEffect();
	if (this->ProcessAction())
	{
		if (m_infoPlayer.setCmd.size() > 0)
		{
			CCommand cmd = m_infoPlayer.setCmd.front();
			CRole::SetCommand(&cmd);
			m_infoPlayer.setCmd.pop_front();
		}
		this->ProcessCommand();
		this->SetActionData();
	}
	if (this->GetActionType() == _ACTION_WALKL ||
		this->GetActionType() == _ACTION_WALKR ||
			this->GetActionType() == _ACTION_RUNL ||
				this->GetActionType() == _ACTION_RUNR)
	{
		CMyPos posCurrent = m_Info.posMap;
		CMyPos posPreStep;
		int nDir = this->GetDir();
		if(nDir > 3)
			g_objGameMap.World2Cell(m_Info.posActionEnd.x, m_Info.posActionEnd.y, posPreStep.x, posPreStep.y);
		else
			g_objGameMap.World2Cell(m_Info.posActionBegin.x, m_Info.posActionBegin.y, posPreStep.x, posPreStep.y);
		m_Info.posMap = posPreStep;
		if (g_objGameMap.IsPosVisible(m_Info.posMap, 2))
			g_objGameMap.ApplyObjShow(this);
		m_Info.posMap = posCurrent;
	}
	else
	{
		if (g_objGameMap.IsPosVisible(m_Info.posMap, 2))
			g_objGameMap.ApplyObjShow(this);
	}
	if (strlen(m_szCryOut) > 0)
	{
		if (RandGet(100) == 1)
		{
			this->Say(m_szCryOut);
		}
	}
	m_objFStr.Process();
	const int nStepUp = 1;
	const int nStepDn = 4;
	if(m_Info.nFlyOffset < m_Info.nFlyOffsetGoal)
	{
		m_Info.nFlyOffset += nStepUp;
		if(m_Info.nFlyOffset > m_Info.nFlyOffsetGoal)
			m_Info.nFlyOffset = m_Info.nFlyOffsetGoal;
	}
	if(m_Info.nFlyOffset > m_Info.nFlyOffsetGoal)
	{
		m_Info.nFlyOffset -= nStepDn;
		if(m_Info.nFlyOffset < m_Info.nFlyOffsetGoal)
			m_Info.nFlyOffset = m_Info.nFlyOffsetGoal;
	}
}

void CPlayer::SetMate(const char* pszMate)
{
	if(!pszMate || _MAX_NAMESIZE < strlen(pszMate))
		return;

	strcpy(m_infoPlayer.szMate, pszMate);
}

void CPlayer::DoLevelUp()
{
	m_infoPlayer.nExp = 0;
	this->m_objEffect.Add("LevelUp");
	if (this->IsVisible())
	{
		CMyPos posWorld = { 0, 0 };
		this->GetWorldPos(posWorld);
		::DXPlaySound("sound/levelup.wav", posWorld.x, posWorld.y, 2000);
	}
}
void CPlayer::ReplaceStatus	(DWORD dwStatus)
{
	this->ProcessStatusEffect(dwStatus);
	if (dwStatus&0x00080000)
	{
		if (!this->TestStatus(0x00080000))
		{
			this->ResetStepDir();
			this->SetActionCmd(_ACTION_BODYSHIELD);
		}
	}
	if (dwStatus&0x00100000)
	{
		if (!this->TestStatus(0x00100000))
		{
			this->ResetStepDir();
			this->SetActionCmd(_ACTION_GODBELIEVE);
		}
	}
	if (dwStatus&0x00000800)
	{
		m_tmDisappear = ::TimeGet();
	}
	m_dwStatus = dwStatus;
}
OBJID CPlayer::GetSydicateID()
{
	return m_infoPlayer.idSyndicate;
}
void CPlayer::SetSyndicateID(OBJID idSyndicate)
{
	m_infoPlayer.idSyndicate = idSyndicate;	
}
void CPlayer::SetShowSyndicateID(OBJID idSyndicate)
{
	m_infoPlayer.idShowSyndicate = idSyndicate;
}
DWORD CPlayer::GetSyndicateRank()
{
	return m_infoPlayer.dwSyndicateRank;
}
void CPlayer::SetSyndicateRank(DWORD dwRank)
{
	m_infoPlayer.dwSyndicateRank = dwRank;
}
int CPlayer::GetSyndicateProffer()
{
	return m_infoPlayer.nSyndicateProffer;
}
void CPlayer::SetSyndicateProffer(int nSyndicateProffer)
{
	m_infoPlayer.nSyndicateProffer = nSyndicateProffer;
}
char* CPlayer::GetSyndicate()
{
	OBJID idSyndicate = m_infoPlayer.idShowSyndicate;
	if (idSyndicate == ID_NONE - 1)
		idSyndicate = m_infoPlayer.idSyndicate;
	return g_objPlayerSet.GetSyndicateName(idSyndicate);
}
char* CPlayer::GetSubSyndicate()
{
	return g_objPlayerSet.GetSyndicateLeaderName(m_infoPlayer.idSyndicate);
}
char* CPlayer::GetSyndicateTitle()
{
	int i;
	for(i = 0; i < RANKAMOUNT; i++)
	{
		if(SYNDICATERANKINFOSET[i].dwRank == m_infoPlayer.dwSyndicateRank)
		{
			return (char*)g_objGameDataSet.GetStr(SYNDICATERANKINFOSET[i].idTitle);
		}
	}
	for(i = 0; i < RANKAMOUNT; i++)
	{
		if(SYNDICATERANKINFOSET[i].dwRank == RANK_NONE)
		{
			return (char*)g_objGameDataSet.GetStr(SYNDICATERANKINFOSET[i].idTitle);
		}
	}
	return NULL;
}
char*	CPlayer::GetSyndicateLeaderName()
{
	return m_infoPlayer.szSyndicateLeader;
}
void	CPlayer::SetSyndicateLeaderName(char* pszLeader)
{
	if(pszLeader)
		strcpy(m_infoPlayer.szSyndicateLeader, pszLeader);
}
DWORD	CPlayer::GetSyndicateFund()
{
	return m_infoPlayer.dwSyndicateFund;
}
void	CPlayer::SetSyndicateFund(DWORD dwFund)
{
	m_infoPlayer.dwSyndicateFund = dwFund;
}
DWORD	CPlayer::GetSyndicatePopulation()
{
	return m_infoPlayer.dwSyndicatePopulation;
}
void	CPlayer::SetSyndicatePopulation(DWORD dwPopulation)
{
	m_infoPlayer.dwSyndicatePopulation = dwPopulation;
}

void CPlayer::SetMaxLife(DWORD dwMaxLife)
{
	if(m_pIRoleView)
		m_pIRoleView->SetVariable(_VAR_MAX_LIFE, dwMaxLife);
	m_infoPlayer.dwMaxLife = dwMaxLife;
}

DWORD CPlayer::GetLife()
{
	return m_infoPlayer.dataLife.GetValue();
}

void CPlayer::SetLife(DWORD dwLife)
{
	if(m_pIRoleView)
		m_pIRoleView->SetVariable(_VAR_LIFE, dwLife);

	m_infoPlayer.dataLife.SetValue(dwLife);
}

DWORD CPlayer::GetMana()
{
	return m_infoPlayer.dataMana.GetValue();
}

void CPlayer::SetMana(DWORD dwMana)
{
	int nMana = m_infoPlayer.dataMana.GetValue();
	if(nMana > (int)dwMana && g_objHero.GetID() == this->GetID())
		g_objHero.m_objCheck.DecMana();
	m_infoPlayer.dataMana.SetValue(dwMana);
}

void CPlayer::AddProfessionalCoolposEffect(DWORD dwProfessional, BOOL bAllNosuch )
{
}
void CPlayer::AddMoneyEffect(DWORD dwMoney)
{
	char szStr[64];
	this->m_objEffect.Add("money");
	sprintf(szStr, "$ %u", dwMoney);
	this->AddFStr(szStr, 64,0x00ffffff,3);
}
BOOL CPlayer::IsBaddy()
{
	if(this->TestStatus(0x00000001) || this->TestStatus(USERSTATUS_DARKRED) || this->TestStatus(USERSTATUS_DARKRED))
		return true;
	return false;
}
DWORD CPlayer::GetCurLife()
{
	return m_infoPlayer.dataCurLife.GetValue();
}
void CPlayer::SetCurLife(int nLife)
{
	m_infoPlayer.dataCurLife.SetValue(nLife);
}
DWORD CPlayer::GetCurMana()
{
	return m_infoPlayer.dataCurMana.GetValue();
}
void CPlayer::SetCurMana(int nMana)
{
	m_infoPlayer.dataCurMana.SetValue(nMana);
}
void CPlayer::ShowKoAmount(BOOL bImmedia)
{
}
void	CPlayer::ProcessStatusEffect(DWORD dwStatus)
{
	int nAmount = g_obj3DRoleData.GetStatusEffectInfoAmount();
	for(int i = 0; i < nAmount; i ++)
	{
		StatusEffectInfo* pInfo = g_obj3DRoleData.GetStatusEffectInfoByIndex(i);
		if(!pInfo)
			continue;
		if (dwStatus&pInfo->dwStatus)
		{
			if (!this->TestStatus(pInfo->dwStatus))
			{
				if (strcmp(pInfo->sz2DEffect, "NULL") != 0 && (!this->TestAniEffect(pInfo->sz2DEffect)))
					this->AddAniEffect(pInfo->sz2DEffect);
				if(strcmp(pInfo->sz3DEffect, "NULL") != 0)
					m_objEffect.Add(pInfo->sz3DEffect);
			}
		}
		else
		{
			if (this->TestStatus(pInfo->dwStatus))
			{
				if(strcmp(pInfo->sz2DEffect, "NULL") != 0)
					this->ClrAniEffect(pInfo->sz2DEffect);
				if(strcmp(pInfo->sz3DEffect, "NULL") != 0)
					m_objEffect.Delete(pInfo->sz3DEffect);
			}
		}			
	}
}
DWORD	CPlayer::GetData(DWORD dwDataType)
{
	if(m_pFD)
		return m_pFD->GetValue(dwDataType);
	return 0;
}
void	CPlayer::SetData(DWORD dwDataType, DWORD dwData)
{

	if(g_objHero.GetID() == this->GetID() && _PLAYER_LIFE == dwDataType)
	{
		int nLife = this->GetData(_PLAYER_LIFE);
		if(nLife > (int)dwData)
			g_objHero.m_objCheck.DecLife();
	}
	if(m_pFD)
		m_pFD->SetValue(dwData, dwDataType);
}
DWORD	CPlayer::GetMercenaryLevel()
{
	return m_infoPlayer.dwMercenaryLevel;
}
void	CPlayer::SetMercenaryLevel(DWORD dwMercenaryLevel)
{
	m_infoPlayer.dwMercenaryLevel = dwMercenaryLevel;
}
DWORD	CPlayer::GetMercenaryExp()
{
	return m_infoPlayer.dwMercenaryExp;
}
void	CPlayer::SetMercenaryExp(DWORD dwMercenaryExp)
{
	m_infoPlayer.dwMercenaryExp = dwMercenaryExp;
}
DWORD	CPlayer::GetSelectedHonorTitle()
{
	return m_infoPlayer.dwSelectHonorTitle;
}
void	CPlayer::SetSelectedHonorTitle(DWORD dwSelectedTitle)
{
	m_infoPlayer.dwSelectHonorTitle = dwSelectedTitle;
}
DWORD	CPlayer::GetNobilityRank()
{
	return m_infoPlayer.dwNobilityRank;
}
void	CPlayer::SetNobilityRank(DWORD dwNobilityRank)
{
	m_infoPlayer.dwNobilityRank = dwNobilityRank;
}
DWORD			CPlayer::GetHonorTitleAmount()
{
	return m_infoPlayer.setHonorTitle.size();
}
const char*			CPlayer::GetHororTitle(int nIndex)
{
	if(nIndex < 0 && nIndex >= m_infoPlayer.setHonorTitle.size())
		return NULL;
	return g_obj3DRoleData.GetHonorTitle(nIndex);
}
unsigned char	CPlayer::GetHororTitleIndex(int nIndex)
{
	if(nIndex < 0 && nIndex >= m_infoPlayer.setHonorTitle.size())
		return 0;
	return m_infoPlayer.setHonorTitle[nIndex];
}
void			CPlayer::AddHororTitle(int nIndex)
{
	int i;
	for(i = 0; i < (int)m_infoPlayer.setHonorTitle.size(); i ++)
	{
		if(nIndex = m_infoPlayer.setHonorTitle[i])
			break;
	}
	if(i == (int)m_infoPlayer.setHonorTitle.size())
		m_infoPlayer.setHonorTitle.push_back(nIndex);
}
DWORD			CPlayer::GetMedalAmount()
{
	return m_infoPlayer.setMedal.size();
}
const char*			CPlayer::GetMedale(int nIndex)
{
	if(nIndex < 0 && nIndex >= m_infoPlayer.setMedal.size())
		return NULL;
	return g_obj3DRoleData.GetMedal(nIndex);
}
unsigned char	CPlayer::GetMedaleIndex(int nIndex)
{
	if(nIndex < 0 && nIndex >= m_infoPlayer.setMedal.size())
		return 0;
	return m_infoPlayer.setMedal[nIndex];
}
void	CPlayer::AddMedaleTitle(int nIndex)
{
	int i;
	for(i = 0; i < (int)m_infoPlayer.setMedal.size(); i ++)
	{
		if(nIndex = m_infoPlayer.setMedal[i])
			break;
	}
	if(i == (int)m_infoPlayer.setMedal.size())
		m_infoPlayer.setMedal.push_back(nIndex);
}
char*	CPlayer::GetNobilityTitle()
{
	return (char*)g_obj3DRoleData.GetNobilityTitle(this->GetSelectedHonorTitle());
}
void	CPlayer::SetSprite(int nLook, int nLevel)
{
	SAFE_DELETE(m_pSprite);
	if (!nLook)
		return;
	m_pSprite = new CPlayer;
	MYASSERT(m_pSprite);
	m_pSprite->m_Info.id = 4010000000;
	m_pSprite->m_Info.iZoomPercent = nLevel*2 + 40;
	m_pSprite->SetName("");
	m_pSprite->Create(nLook, _ROLE_VIEW_ROLE);
	m_pSprite->StandBy();
	m_pSprite->SetPos(m_Info.posMap.x, m_Info.posMap.y);
	m_pSprite->m_Info.nSpriteHeight = 70 - nLevel*70/40;
}
void	CPlayer::ProcessSprite(void* pInfo)
{
	if (!m_pSprite)
		return;
	m_pSprite->Process(NULL);
	if (m_pSprite->IsMoving())
		return;
	CMyPos posSprite = {0, 0};
	m_pSprite->GetPos(posSprite);
	CMyPos posMe = {0, 0};
	this->GetPos(posMe);
	if (abs(posSprite.x - posMe.x) > 21 || abs(posSprite.y - posMe.y) > 21)
	{
		m_pSprite->ResetActionData();
		m_pSprite->SetPos(posMe.x, posMe.y);
	}
	if (posMe.x == posSprite.x && posMe.y == posSprite.y)
		return;
	int nType = m_pSprite->GetCommandType();
	if (nType == _COMMAND_ATTACK || nType == _COMMAND_ACTION || nType == _COMMAND_EMOTION || nType == _COMMAND_WOUND ||
			nType == _COMMAND_DEFEND || nType == _COMMAND_STANDBY)
		m_pSprite->ResetActionData();
	if (m_pSprite->GetCommandType() == _COMMAND_ATTACK)
		m_pSprite->ResetActionData();
	extern UINT g_uStatus;
	if (_STATUS_NORMAL != g_uStatus)
		return;
	CCommand* pCommand = m_pSprite->GetCommand();
	if (pCommand->iType == _COMMAND_RUN &&
			(abs(posMe.x - pCommand->posTarget.x) <= 2 || abs(posMe.y - pCommand->posTarget.y <= 2)))
		return;
	CCommand cmd;
	cmd.iType		= _COMMAND_RUN;
	cmd.iStatus		= _CMDSTATUS_BEGIN;
	cmd.posTarget	= posMe;
	m_pSprite->m_Info.cmdProc = cmd;
}
DWORD	CPlayer::GetMaxPhysicalForce()
{
	float fForce = 100.0f;
	switch (this->GetProfessionSort())
	{
	case 2:
		fForce = this->GetLev()*0.1f + 100.0f;
		break;
	case 3:
		fForce = this->GetLev()*0.2f + 100.0f;
		break;
	}
	m_infoPlayer.dwMaxPhysicalForce = (DWORD)fForce;
	return m_infoPlayer.dwMaxPhysicalForce;
}
