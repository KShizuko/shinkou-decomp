#pragma warning(disable:4786)
#include "basefunc.H"
#include "nd_bitmap.H"
#include "ani.H"
#include "3dgamemap.H"
#include "3droledata.H"
#include "3DRole.h"
#include "role.H"
#include "Hero.H"
#include "GameMsg.H"
#include "GameDataSet.H"
#include "GamePlayerSet.h"
#include "3DStatuary.h"
#include "3DTarget.h"
#include "3DTaskNpc.h"
#include "SynStone.h"
#include "BoothNpc.h"
#include "MagicItem.h"
#include "DiceView.h"
#include "TerrainNpcView.h"
#include "Item.h"
#include "Physics.h"
#include "shinkou_runtime.h"

const int _MAX_ROLEDATA		=2;
const int _DEFAULT_JUMP_HEIGH = 120;

int CRole::s_nShadowType = SHADOW_REAL;
void CRole::Init(void)
{
	memset(&m_Info, 0L, sizeof(m_Info));

	this->InitCommand();

	m_Info.iSize = 1;
	m_Info.iAddSize = 0;
	m_Info.iZoomPercent = 100;
	m_Info.objPath.SetSearchMethod(_ASTAR_CLOSE);	
	m_pIRoleView	=NULL;
	m_dwStatus	=USERSTATUS_NORMAL;

	m_tmLastAtk		= 0;
	m_tmDisappear	= 0;
	m_dwRoleAttribute = 0;
	m_Info.nFlyOffset = 0;
	m_nWhichLeg = 0;
	m_Info.bAdjustRun = false;
	m_Info.nSpriteHeight = 0;
	m_Info.ucSprite = 255 ;
}

BOOL CRole::Create(UINT uLook, int nViewType)
{
	if(uLook > 6)
		this->SetRace(RACE_NONE);
	else
		this->SetRace((uLook+1)/2);
	m_Info.usLook = uLook;
	m_nViewType = nViewType;
	switch(nViewType)
	{
	case _ROLE_VIEW_ROLE:
		{
			if (m_pIRoleView)
				SAFE_DELETE(m_pIRoleView);
			C3DRole* pRole =(C3DRole* )C3DRole::CreateNewView();
			m_pIRoleView = pRole; 
			if (!m_pIRoleView)
				return false;
			m_pIRoleView->SetVariable(_VAR_LOOK, uLook);
		}
		return true;
	case _ROLE_VIEW_STATUARY:
		if (m_pIRoleView)
			SAFE_DELETE(m_pIRoleView);
		m_pIRoleView	=C3DStatuary::CreateNewView();
		if (!m_pIRoleView)
			return false;
		m_pIRoleView->SetVariable(_VAR_LOOK, uLook);
		return true;
	case _ROLE_VIEW_TARGET:
		if (m_pIRoleView)
			SAFE_DELETE(m_pIRoleView);
		m_pIRoleView = C3DTarget::CreateNewView();
		m_pIRoleView->SetVariable(_VAR_LOOK, uLook);
		return true;
	case _ROLE_VIEW_TASKNPC:
		if (m_pIRoleView)
			SAFE_DELETE(m_pIRoleView);
		m_pIRoleView = C3DTaskNpc::CreateNewView();
		m_pIRoleView->SetVariable(_VAR_LOOK, uLook);
		return true;
	case _ROLE_VIEW_DICENPC:
		if (m_pIRoleView)
			SAFE_DELETE(m_pIRoleView);
		m_pIRoleView = CDiceView::CreateNewView();
		m_pIRoleView->SetVariable(_VAR_LOOK, uLook);
		return true;
	case _ROLE_VIEW_SYNSTONE:
		if (m_pIRoleView)
			SAFE_DELETE(m_pIRoleView);
		m_pIRoleView = CSynStone::CreateNewView();
		m_pIRoleView->SetVariable(_VAR_LOOK, uLook);
		return true;
	case _ROLE_VIEW_BOOTH:
		if (m_pIRoleView)
			SAFE_DELETE(m_pIRoleView);
		m_pIRoleView = CBoothNpc::CreateNewView();
		m_pIRoleView->SetVariable(_VAR_LOOK, uLook);
		return true;
	case _ROLE_VIEW_MAPMAGICOBJ:
		if(m_pIRoleView)
			SAFE_DELETE(m_pIRoleView);
		m_pIRoleView = CMagicItem::CreateNewView();
		m_pIRoleView->SetVariable(_VAR_LOOK, uLook);
		return true;
	default:
		return false;
	}
	return true;
}

BOOL CRole::Create(UINT uLook, int nViewType, OBJID id, CMyPos pos)
{
	m_Info.usLook = uLook;
	m_nViewType = nViewType;
	switch(nViewType)
	{
	case _ROLE_VIEW_TERRAIN:
		if(m_pIRoleView)
			SAFE_DELETE(m_pIRoleView);
		m_pIRoleView = CTerrainNpcView::CreateNewView(uLook, id, pos);
		break;
	}
	return true;
}

void CRole::Destroy(void)
{
	if (m_pIRoleView)
		SAFE_DELETE(m_pIRoleView);
	m_objEffect.Clear();
	this->ClrAniEffect(NULL);
	this->Init();
}

void CRole::SetLook(USHORT usLook)
{
	m_Info.usLook	=usLook;

	if(m_pIRoleView)
		m_pIRoleView->SetVariable(_VAR_LOOK, usLook);
}

void CRole::SetHair(USHORT usHair)
{
	m_Info.usHair	=usHair;
	if(m_pIRoleView)
		m_pIRoleView->SetVariable(_VAR_HAIR, usHair);
}

void CRole::InitCommand(void)
{
	m_Info.cmdProc.iType	=_COMMAND_STANDBY;
	m_Info.cmdProc.iStatus	=_CMDSTATUS_BEGIN;
	m_Info.cmdProc.posTarget.x	=0;
	m_Info.cmdProc.posTarget.y	=0;
}

DWORD CRole::SetCommand(CCommand* pCommand)
{
	if (!pCommand)
		return 0;
	if(pCommand->iType == _COMMAND_INTONE || pCommand->iType == _COMMAND_EMOTION || pCommand->iType == _COMMAND_ACTION)
	{
		if(((pCommand->nData == _ACTION_BRUISE0) || (pCommand->nData == _ACTION_DODGE0)) && (this->m_Info.cmdProc.iType == _COMMAND_EMOTION) && 
			(m_Info.cmdProc.nData == 500 || m_Info.cmdProc.nData == 501))
			return 1;
	}
	memcpy(&(m_Info.cmdProc), pCommand, sizeof(CCommand));
	return 1;
}

int	CRole::GetCommandType(void)
{
	if (_CMDSTATUS_ACCOMPLISH == this->GetCommandStatus())
	{
		if(m_Info.nFlyOffset == 0)
			return _COMMAND_STANDBY;
		else
			return _COMMAND_FLOAT;
	}

	return m_Info.cmdProc.iType;
}

DWORD CRole::GetFrameInterval(int nActType)
{
	DWORD dwMyIndex, dwInterval;
	if(m_pIRoleView)
	{
		DWORD dwLook = this->GetLook();
		if (m_Info.idMountType)
			dwLook += 1000;
		dwMyIndex = dwLook*1000000 + m_pIRoleView->GetVariable(_VAR_WEAPON_ACTION_DATA)*1000 + nActType;
		dwInterval = g_obj3DRoleData.GetActionTimeInterval(dwMyIndex);
		if ((nActType == _ACTION_RUNL || nActType == _ACTION_RUNR) && this->TestStatus(0x02000000))
			dwInterval = dwInterval*80/100;
	}
	else
	{
		dwInterval = 33;
	}
	if (this->IsAttacking())
	{
		if (this->TestStatus(0x00200000)
			|| this->TestStatus(USERSTATUS_TORNADO))
			dwInterval = dwInterval*2/3;
	}
	else if (this->IsMoving())
	{
		if(this->GetActionType() == _ACTION_JUMP)
		{
			double dbDicAll = sqrt(
				(m_Info.posActionBegin.x- m_Info.posActionEnd.x) *
				(m_Info.posActionBegin.x - m_Info.posActionEnd.x) +
				(m_Info.posActionBegin.y - m_Info.posActionEnd.y) *
				(m_Info.posActionBegin.y - m_Info.posActionEnd.y)
				);
			dwInterval = __max(33, (DWORD) (dwInterval*dbDicAll*(1.0/300)+1));
		}
		if(this->TestStatus(USERSTATUS_TORNADO))
			dwInterval = dwInterval/2;
	}
	return dwInterval;
}

void CRole::SetActionData(void)
{
	CMyPos posRole;
	g_objGameMap.World2Cell(m_Info.posWorld.x, m_Info.posWorld.y, posRole.x, posRole.y);
	BOOL bPlaySound = g_objGameMap.IsPosVisible(posRole, 4);
	m_Info.iActFrameIndex	=0;
	DWORD dwTerrain = g_objGameMap.GetTerrain(m_Info.posMap.x, m_Info.posMap.y);
	m_Info.iActFrameAmount	=m_pIRoleView->SetAction(m_Info.iActType, true, this->TestStatus(USERSTATUS_DIE) ? false : bPlaySound, m_Info.posWorld.x, m_Info.posWorld.y, true, dwTerrain);
	m_Info.timeFrameInterval = this->GetFrameInterval(m_Info.iActType);
	m_Info.timeFirstFrame	=::TimeGet();
	int nTerrain = g_objGameMap.GetTerrain(m_Info.posMap);
	int nLook = m_Info.usLook;
	if (m_Info.idMountType)
		nLook += 1000;
	if (!this->TestStatus(USERSTATUS_DIE))
	{
		const ActionMapEffectInfo* pInfo = g_obj3DRoleData.GetActionMapEffect(nLook, m_Info.iActType, nTerrain);
		if (pInfo && pInfo->nShowTime == 0)
		{
			C3DMapEffect* pEffect = g_objGameMap.Add3DMapEffect(m_Info.posWorld, (char*)pInfo->szEffect);
			if(pEffect && pInfo->bRotate)
			{
				pEffect->SetDir(pInfo->bRotate);
			}
		}
	}
	ItemTypeInfo infoItem;
	if(!CItem::s_ItemData.GetItemTypeInfo(this->GetArmet(), infoItem))
	{
		this->m_objEffect.Delete("elf");
		return;
	}
	if(infoItem.ucRequiredLevel < 67)
	{
		this->m_objEffect.Delete("elf");
		return;
	}
	if(infoItem.uID%10 != 9)
	{
		this->m_objEffect.Delete("elf");
		return;
	}
	if(infoItem.uID/10000 != 11)
	{
		this->m_objEffect.Delete("elf");
		return;
	}
	if((m_Info.iActType != _ACTION_STANDBY) &&
		(m_Info.iActType != _ACTION_REST1) &&
		(m_Info.iActType != _ACTION_REST2) &&
		(m_Info.iActType != _ACTION_REST3) &&
		(m_Info.iActType != _ACTION_FLY_STANDBY))
	{
		this->m_objEffect.Delete("elf");
		return;
	}
	if(this->m_objEffect.TestEffect("elf"))
		return;
	this->m_objEffect.Add("elf");
}

void CRole::ResetActionData(void)
{
	if (this->GetID() == g_objHero.GetID()
			&& this->IsMoving())
		return;

	if (_CMDSTATUS_BEGIN == m_Info.cmdProc.iStatus)
		this->ProcessCommand();

	m_Info.iActFrameIndex	= m_Info.iActFrameAmount;
	m_Info.posWorld			= m_Info.posActionEnd;
	g_objGameMap.World2Cell(m_Info.posWorld.x, m_Info.posWorld.y, m_Info.posMap.x, m_Info.posMap.y);
	g_objGameMap.World2Screen(m_Info.posWorld.x, m_Info.posWorld.y, m_Info.posScr.x, m_Info.posScr.y);
}

BOOL CRole::ProcessAction(void)
{
	if(m_Info.iActFrameIndex >= m_Info.iActFrameAmount)
	{
		m_Info.bAdjustDir = false;
		return true;
	}
	DWORD timeCurrent	=::TimeGet();
	m_Info.iActFrameIndex	=(timeCurrent-m_Info.timeFirstFrame+m_Info.timeFrameInterval/2)/m_Info.timeFrameInterval;
	if (m_Info.iActFrameIndex > m_Info.iActFrameAmount)
		m_Info.iActFrameIndex	=m_Info.iActFrameAmount;
	m_Info.posWorld.x	=m_Info.posActionBegin.x;
	m_Info.posWorld.y	=m_Info.posActionBegin.y;
	int nDeltaX	=m_Info.posActionEnd.x-m_Info.posActionBegin.x;
	int nDeltaY	=m_Info.posActionEnd.y-m_Info.posActionBegin.y;
	if (nDeltaX != 0 || nDeltaY != 0)
	{
		DWORD timeCost	=__max(1, m_Info.timeFrameInterval*m_Info.iActFrameAmount);
		DWORD timePass	=__min(timeCost, timeCurrent-m_Info.timeFirstFrame);
		DOUBLE dbChangeX	=1.0*nDeltaX*timePass/timeCost;
		DOUBLE dbChangeY	=1.0*nDeltaY*timePass/timeCost;
		m_Info.posWorld.x	=m_Info.posActionBegin.x + ::Double2Int(dbChangeX);
		m_Info.posWorld.y	=m_Info.posActionBegin.y + ::Double2Int(dbChangeY);
	}
	else
	{
	}
	g_objGameMap.World2Cell(m_Info.posWorld.x, m_Info.posWorld.y, m_Info.posMap.x, m_Info.posMap.y);
	g_objGameMap.World2Screen(m_Info.posWorld.x, m_Info.posWorld.y, m_Info.posScr.x, m_Info.posScr.y);
	if(m_Info.iActFrameIndex >= m_Info.iActFrameAmount)
	{
		int nTerrain = g_objGameMap.GetTerrain(m_Info.posMap);
		int nLook = m_Info.usLook;
		if (m_Info.idMountType)
			nLook += 1000;
		if (this->TestStatus(USERSTATUS_DIE))
			return true;
		const ActionMapEffectInfo* pInfo = g_obj3DRoleData.GetActionMapEffect(nLook, m_Info.iActType, nTerrain);
		if (pInfo && pInfo->nShowTime == 1)
		{
			C3DMapEffect* pEffect = g_objGameMap.Add3DMapEffect(m_Info.posWorld, (char*)pInfo->szEffect);
			if(pEffect && pInfo->bRotate)
			{
				pEffect->SetDir(m_Info.iDirection);
			}
		}
		{
			m_Info.bAdjustDir = false;
			return true;
		}
	}
	else
		return false;
}

BOOL CRole::ProcessCommand(void)
{
	if (m_Info.cmdProc.iStatus == _CMDSTATUS_ACCOMPLISH)
	{
		if(m_Info.nFlyOffset == 0)
			m_Info.cmdProc.iType	= _COMMAND_STANDBY;
		else
			m_Info.cmdProc.iType	= _COMMAND_FLOAT;
		m_Info.cmdProc.iStatus  = _CMDSTATUS_BEGIN;
	}

	BOOL bAccomlished	=true;
	switch(m_Info.cmdProc.iType)
	{
	case _COMMAND_WALK:
		bAccomlished	=Walk();
		break;

	case _COMMAND_RUN:
		bAccomlished	=Run();
		break;

	case _COMMAND_JUMP:
		bAccomlished	=Jump();
		break;

	case _COMMAND_FOLLOW:
		bAccomlished	=Follow();
		break;

	case _COMMAND_EMOTION:
		bAccomlished	=Emotion();
		break;

	case _COMMAND_POSE:
		bAccomlished	=Pose();
		break;
	case _COMMAND_INTONE:
	case _COMMAND_ACTION:
		bAccomlished	=Action();
		break;

	case _COMMAND_ATTACK:
	case _COMMAND_SPATTACK:
		bAccomlished	=Attack();
		break;

	case _COMMAND_LOCKBOOTH:
		bAccomlished	=LockBooth();
		break;

	case _COMMAND_LOCKATK:
		bAccomlished	=LockAtk();
		break;

	case _COMMAND_BUMP:
		bAccomlished	=Bump();
		break;

	case _COMMAND_TEAMFOLLOW:
		bAccomlished	=TeamFollow();
		break;

	case _COMMAND_RUSHATK:
		bAccomlished	=RushAtk();
		break;

	case _COMMAND_DIE:
		bAccomlished	=Die();
		break;

	case _COMMAND_WALKFORWARD:
		bAccomlished	=WalkForward();
		break;

	case _COMMAND_RUNFORWARD:
		bAccomlished	=RunForward();
		break;

	case _COMMAND_PICKUP:
		bAccomlished	=PickUp();
		break;

	case _COMMAND_MINE:
		bAccomlished	=Mine();
		break;
	case _COMMAND_TAKEOFF:
		bAccomlished	=TakeOff();
		break;
	case _COMMAND_LANDING:
		bAccomlished	=Landing();
		break;
	case _COMMAND_FLOAT:
		bAccomlished	=Float();
		break;
	case _COMMAND_APPROACH:
		bAccomlished	=ApproachTarget();
		break;
	default:
		bAccomlished	=StandBy();
		break;

	}

	return bAccomlished;
}

void CRole::Process(void* pInfo)
{
	this->ProcessAniEffect();

	if (this->ProcessAction())
	{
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

	m_objFStr.Process();
}

void CRole::Show()
{
	if ((m_dwStatus & 4) == 4)
		return;
	if (!m_pIRoleView)
		return;
	{
		int nBgX, nBgY;
		g_objGameMap.World2Bg(m_Info.posWorld.x, m_Info.posWorld.y, nBgX, nBgY);
		int nOffsetY = 0;
		int nShadowY = 0;
		switch(this->GetActionType())
		{
		case _ACTION_JUMP:
			{
				{
					nOffsetY = this->GetJumpHeight();
					nShadowY = this->GetJumpShadowHeight();
				}
			}
			break;
		case _ACTION_WALKL:
		case _ACTION_WALKR:
		case _ACTION_RUNL:
		case _ACTION_RUNR:
			{
			}
			break;
		default:
			break;
		}
		nOffsetY += m_Info.nFlyOffset + m_Info.nSpriteHeight;
		nShadowY -= m_Info.nFlyOffset + m_Info.nSpriteHeight;
		int nRotate	= -45*m_Info.iDirection-45;
		if(m_Info.bAdjustDir && (_ACTION_RUNL == m_Info.iActType || _ACTION_RUNR == m_Info.iActType))
		{
			int nDeltaX = (m_Info.posActionEnd.x - m_Info.posDir.x);
			int nDeltaY = (m_Info.posActionEnd.y - m_Info.posDir.y);
			double dAtan = atan2((double)nDeltaX, (double)nDeltaY);
			nRotate = (180.0 * dAtan)*(1.0/3.1415926) + 90;
		}
		if (m_Info.bAdjustDir &&(m_Info.posActionBegin.x != m_Info.posDir.x
			|| m_Info.posActionBegin.y != m_Info.posDir.y))
		{
			if (_ACTION_RUNL != m_Info.iActType
				&& _ACTION_RUNR != m_Info.iActType &&
				_ACTION_WALKL != m_Info.iActType
				&& _ACTION_WALKR != m_Info.iActType)
			{
				int nDeltaX = -(m_Info.posActionEnd.x - m_Info.posDir.x);
				int nDeltaY = m_Info.posActionEnd.y - m_Info.posDir.y;

				double dAtan = atan2((double)nDeltaY, (double)nDeltaX);
				nRotate = (180.0 * dAtan)*(1.0/3.1415926) + 90;
			}

			if(_ACTION_RUNL == m_Info.iActType
				|| _ACTION_RUNR == m_Info.iActType)
			{
				int nDeltaX = -(m_Info.posActionBegin.x - m_Info.posDir.x);
				int nDeltaY = m_Info.posActionBegin.y - m_Info.posDir.y;

				double dAtan = atan2((double)nDeltaY, (double)nDeltaX);
				nRotate = (180.0 * dAtan)*(1.0/3.1415926) + 90;
			}
		}
		float fScale = this->GetZoomPercent()*0.009f;
		m_pIRoleView->SetPos(nBgX, nBgY-nShadowY-nOffsetY, nShadowY, nRotate, fScale);
		s_nShadowType = SHADOW_REAL;
		if (s_nShadowType == SHADOW_SIMPLE &&
				!this->TestStatus(USERSTATUS_GHOST) &&
				this->GetViewType() != _ROLE_VIEW_TERRAIN)
		{
			CAni* pAni = g_objGameDataSet.GetDataAni("ani/common.ani", "SimpleShadow");
			if (pAni)
			{
				int nShowX = 0, nShowY =0;
				g_objGameMap.World2Screen(m_Info.posWorld.x, m_Info.posWorld.y, nShowX, nShowY);
				CMyBitmap* pBmp = pAni->GetFrame(0);
				if (pBmp)
				{
					int nAlpha = 255;
					if (m_tmDisappear != 0)
					{
						DWORD dwTimeGoesBy = ::TimeGet()-m_tmDisappear;
						nAlpha = 256-50*dwTimeGoesBy/1000;
						if (nAlpha < 0)
							nAlpha = 0;
					}
					CMyPos posShadow = {nShowX-32, nShowY-16-nShadowY-nOffsetY};
					g_objGameMap.MapScaleShowPos(posShadow.x, posShadow.y);
					CMySize sizeShadow;
					pBmp->GetSize(sizeShadow.iWidth, sizeShadow.iHeight);
					sizeShadow.iWidth = sizeShadow.iWidth*g_objGameMap.GetScale()/_NORMAL_SCALE;
					sizeShadow.iHeight = sizeShadow.iHeight*g_objGameMap.GetScale()/_NORMAL_SCALE;
					pBmp->ShowEx(posShadow.x, posShadow.y, NULL, sizeShadow.iWidth, sizeShadow.iHeight, nAlpha);
				}
			}
		}
		CMyPos posView;
		g_objGameMap.GetViewPos(posView);
		int nViewportBgX, nViewportBgY;
		g_objGameMap.World2Bg(posView.x, posView.y, nViewportBgX, nViewportBgY);
		m_pIRoleView->SetAction(this->GetActionType(), false);
		m_pIRoleView->SetVariable(_VAR_FRAME, m_Info.iActFrameIndex);
		float alpha			= 1.0f;
		float alphaShadow	= 0.8f;
		if (m_tmDisappear != 0)
		{
			DWORD dwTimeGoesBy = ::TimeGet()-m_tmDisappear;
			alpha = 1.0-dwTimeGoesBy*0.0002;
			if (alpha < 0.0)
				alpha = 0.0;
			alphaShadow = 0.8-dwTimeGoesBy*0.00015;
			if (alphaShadow < 0.0)
				alphaShadow = 0.0;
		}
		union
		{
			DWORD dwColor;
			struct
			{
				unsigned char ucAlpha;
				unsigned char ucRed;
				unsigned char ucGreen;
				unsigned char ucBlue;
			}InfoColor;
		};
		dwColor = g_objGameMap.GetARGB();
		float fColor = (InfoColor.ucRed + InfoColor.ucGreen + InfoColor.ucBlue)*(0.1/(255*3));
		if (this->TestStatus(USERSTATUS_GHOST))
			m_pIRoleView->SetLightOffset(SHADOW_NONE, 300, -300, -1000, 0.8f, fColor, fColor, fColor);
		else
			m_pIRoleView->SetLightOffset(CRole::s_nShadowType, 300, -300, -1000, alphaShadow, fColor, fColor, fColor);
		unsigned char ucA, ucR, ucG, ucB;
		ucA = m_dwARGB >> 24;
		ucR = (m_dwARGB & 0x00ff0000) >> 16;
		ucG = (m_dwARGB & 0x0000ff00) >> 8;
		ucB = m_dwARGB & 0x000000ff;
		if (this->TestStatus(USERSTATUS_GHOST))
			m_pIRoleView->SetRGBA(1.0*ucA/(alpha*510.0f), ucR*(1.0/255), ucG*(1.0/255), ucB*(1.0/255));
		else
			m_pIRoleView->SetRGBA(1.0*ucA*alpha*(1.0/255), ucR*(1.0/255), ucG*(1.0/255), ucB*(1.0/255));
		m_pIRoleView->Draw(nViewportBgX, nViewportBgY);
		this->ShowAniEffect(m_Info.posScr.x, m_Info.posScr.y-nOffsetY);
		int nDialogDir = this->GetDir();
		if(m_Info.posScr.x < 100)
			nDialogDir = 1;
		if(m_Info.posScr.x > _SCR_WIDTH - 100)
			nDialogDir = 5;
		g_objGameMap.World2Screen(m_Info.posWorld.x, m_Info.posWorld.y, m_Info.posScr.x, m_Info.posScr.y);
		m_objSayHello.ShowWords(m_Info.posScr.x, m_Info.posScr.y-nOffsetY, nDialogDir);
		CMyPos posFStr;
		posFStr.x = m_Info.posScr.x;
		posFStr.y = m_Info.posScr.y-nOffsetY-100;
		m_objFStr.Show(posFStr);
		CMyPos posWorld;
		posWorld.x = nBgX;
		posWorld.y = nBgY-nOffsetY;
		if (m_Info.idMountType)
			posWorld.y -= 60;
		m_objEffect.Show(posWorld);
	}
}

int CRole::GetWalkHeight()
{
	CMyPos posBegin, posEnd;
	g_objGameMap.World2Cell(m_Info.posActionBegin.x, m_Info.posActionBegin.y, 
								posBegin.x, posBegin.y);
	g_objGameMap.World2Cell(m_Info.posActionEnd.x, m_Info.posActionEnd.y, 
								posEnd.x, posEnd.y);
	CellInfo* pCellBegin = g_objGameMap.GetCell(posBegin.x, posBegin.y);
	CellInfo* pCellEnd = g_objGameMap.GetCell(posEnd.x, posEnd.y);
	
	int nOffsetY = 0;
	if(pCellBegin && pCellEnd)
	{

		int nHeightDef = g_objGameMap.GetGroundAltitude(pCellBegin) -
						 g_objGameMap.GetBaseAltitude(posBegin) -
						 g_objGameMap.GetGroundAltitude(pCellEnd) +
						 g_objGameMap.GetBaseAltitude(posEnd);
		
		double dbDicAll = sqrt(
			(m_Info.posActionBegin.x- m_Info.posActionEnd.x) * 
			(m_Info.posActionBegin.x - m_Info.posActionEnd.x) +
			(m_Info.posActionBegin.y - m_Info.posActionEnd.y) * 
			(m_Info.posActionBegin.y - m_Info.posActionEnd.y)
			);
		CMyPos posWorld; 
		this->GetWorldPos(posWorld);
		double dbDicNow = sqrt(
			(m_Info.posActionBegin.x- posWorld.x) * 
			(m_Info.posActionBegin.x - posWorld.x) +
			(m_Info.posActionBegin.y - posWorld.y) * 
			(m_Info.posActionBegin.y - posWorld.y)
			);
		double dbOffsetY;
		dbOffsetY = nHeightDef * dbDicNow / dbDicAll; 
		nOffsetY = ShinkouFtol(dbOffsetY);
	}
	int nAltitude = g_objGameMap.GetGroundAltitude(pCellBegin)-g_objGameMap.GetBaseAltitude(posBegin) - nOffsetY;
	return nAltitude;
}

int	CRole::GetJumpHeight()
{
	DEQUE_CELL setCell;
	CMyPos posHighest;

	CMyPos posBegin, posEnd;
	g_objGameMap.World2Cell(m_Info.posActionBegin.x, m_Info.posActionBegin.y, 
								posBegin.x, posBegin.y);
	g_objGameMap.World2Cell(m_Info.posActionEnd.x, m_Info.posActionEnd.y, 
								posEnd.x, posEnd.y);


	g_objGameMap.Sampling(setCell, posHighest, posBegin, posEnd, 32);

	CellInfo* pBeginCell = g_objGameMap.GetCell(posBegin.x, posBegin.y);
	if(!pBeginCell)
		return 0;

	CellInfo* pEndCell = g_objGameMap.GetCell(posEnd.x, posEnd.y);
	if(!pEndCell)
		return 0;

	CellInfo* pHighestCell = g_objGameMap.GetCell(posHighest.x, posHighest.y);
	if(!pHighestCell)
		return 0;

	int nHightestAltitude = g_objGameMap.GetGroundAltitude(pHighestCell) - g_objGameMap.GetBaseAltitude(posHighest);

	int nBeginAltitude = g_objGameMap.GetGroundAltitude(pBeginCell) - g_objGameMap.GetBaseAltitude(posBegin);
	
	int nEndAltitude = g_objGameMap.GetGroundAltitude(pEndCell) - g_objGameMap.GetBaseAltitude(posEnd);
	
	BOOL bHaveHighestPoint = false;
	if(nHightestAltitude > nBeginAltitude)
		bHaveHighestPoint = true;

	CMyPos posHighestWorldPos, posBeginWorldPos, posEndWorldPos;
	posBeginWorldPos = m_Info.posActionBegin;
	posEndWorldPos = m_Info.posActionEnd;
	if(bHaveHighestPoint)
	{
		g_objGameMap.Cell2World(posHighest.x, posHighest.y, posHighestWorldPos.x, posHighestWorldPos.y);
	}

	nHightestAltitude = nHightestAltitude + sqrt((posBeginWorldPos.x - posEndWorldPos.x) * (posBeginWorldPos.x - posEndWorldPos.x) +
			(posBeginWorldPos.y - posEndWorldPos.y) * (posBeginWorldPos.y - posEndWorldPos.y))*(1.0/3);

	posHighestWorldPos.x = (posBeginWorldPos.x + posEndWorldPos.x)/2;
	posHighestWorldPos.y = (posBeginWorldPos.y + posEndWorldPos.y)/2;

	nHightestAltitude += 20;
	BOOL beUp = false;
	CMyPos posCurrentWorld;
	this->GetWorldPos(posCurrentWorld);

	DWORD dwB2N = (posBeginWorldPos.x - posCurrentWorld.x) * 
					(posBeginWorldPos.x - posCurrentWorld.x) + 
					(posBeginWorldPos.y - posCurrentWorld.y) * 
					(posBeginWorldPos.y - posCurrentWorld.y);

	DWORD dwB2H = (posBeginWorldPos.x - posHighestWorldPos.x) * 
					(posBeginWorldPos.x - posHighestWorldPos.x) + 
					(posBeginWorldPos.y - posHighestWorldPos.y) * 
					(posBeginWorldPos.y - posHighestWorldPos.y);
	if(dwB2H > dwB2N)
		beUp = true;

	int nHeight = 0;
	if(beUp)
	{
		int nHeightDef =  nHightestAltitude - nBeginAltitude;
		double dbDisNow = sqrt((posBeginWorldPos.x - posCurrentWorld.x) * (posBeginWorldPos.x - posCurrentWorld.x) +
 					   (posBeginWorldPos.y - posCurrentWorld.y) * (posBeginWorldPos.y - posCurrentWorld.y));
		double dbDisEnd = sqrt((posBeginWorldPos.x - posHighestWorldPos.x) * (posBeginWorldPos.x - posHighestWorldPos.x) +
 					   (posBeginWorldPos.y - posHighestWorldPos.y) * (posBeginWorldPos.y - posHighestWorldPos.y));
		if(dbDisEnd == 0)
			dbDisEnd = 1;
		double pi = 3.1415926535;
		double dbAngle = pi*dbDisNow/dbDisEnd/2;
		nHeight = nBeginAltitude + nHeightDef*sin(dbAngle);

	}
	else
	{
		int nHeightDef =  nHightestAltitude - nEndAltitude;
		double dbDisNow = sqrt((posEndWorldPos.x - posCurrentWorld.x) * (posEndWorldPos.x - posCurrentWorld.x) +
 					   (posEndWorldPos.y - posCurrentWorld.y) * (posEndWorldPos.y - posCurrentWorld.y));
		double dbDisEnd = sqrt((posEndWorldPos.x - posHighestWorldPos.x) * (posEndWorldPos.x - posHighestWorldPos.x) +
 					   (posEndWorldPos.y - posHighestWorldPos.y) * (posEndWorldPos.y - posHighestWorldPos.y));
		if(dbDisEnd == 0)
			dbDisEnd = 1;

		double pi = 3.1415926535;
		double dbAngle = pi*dbDisNow/dbDisEnd/2;
		nHeight = nEndAltitude + nHeightDef*sin(dbAngle);
	}
			
	return nHeight;	
}

int CRole::GetJumpShadowHeight()
{
	int nHeight = this->GetJumpHeight();
	CMyPos posCell;
	g_objGameMap.World2Cell(m_Info.posWorld.x, m_Info.posWorld.y,
							posCell.x, posCell.y);
	CellInfo* pCellInfo = g_objGameMap.GetCell(posCell.x, posCell.y);
	if(!pCellInfo)
		return 0;	
	int nJumpShadowHeight = g_objGameMap.GetGroundAltitude(pCellInfo) - g_objGameMap.GetBaseAltitude(posCell) - nHeight;
	if(nJumpShadowHeight > 0)
		nJumpShadowHeight = 0;
	return nJumpShadowHeight;
}
int	CRole::GetOffsetY()
{
	int nOffsetY = 0;
	switch(this->GetActionType())
	{
	case _ACTION_JUMP:
		{
			nOffsetY = this->GetJumpHeight();
		}
		break;
	case _ACTION_WALKL:
	case _ACTION_WALKR:
	case _ACTION_RUNL:
	case _ACTION_RUNR:
		{
			nOffsetY = this->GetWalkHeight();
		}
		break;
	default:
		nOffsetY = g_objGameMap.GetAltitude(m_Info.posMap)- g_objGameMap.GetBaseAltitude(m_Info.posMap);
		break;
	}
	return nOffsetY;
}
void CRole::AddFStr(char* pszStr, int nMaxHeight, DWORD dwColor, int nStepHeight)
{
	m_objFStr.AddStr(pszStr, nMaxHeight, dwColor, nStepHeight);
}
void CRole::Transform(int nIndex)
{
	CTransformInfo* pInfo = g_obj3DRoleData.GetTransformInfo(nIndex);
	if(!pInfo)
		return;
	if(!this->IsNpc())
	{
		this->SetAddSize(pInfo->nAddSize);
		this->SetZoomPercent(pInfo->nScale);
	}
	m_Info.nTransformLook = pInfo->nLook;
	if(m_pIRoleView)
		m_pIRoleView->SetVariable(_VAR_TRANSFORM, pInfo->nLook);
}
void CRole::SetDir(int nDir)
{
	m_Info.iDirection=nDir%8;
	if(m_Info.cmdProc.iType == _COMMAND_EMOTION)
		m_Info.cmdProc.nDir = m_Info.iDirection;
}
void CRole::SetFlyOffsetGoal(int nOffset)
{
	m_Info.nFlyOffsetGoal = nOffset;
}
BOOL CRole::HaveBow()
{
	if(this->m_pIRoleView->GetVariable(_VAR_LOOKCLONE) != 0)
		return false;
	if(this->GetRWeapon()/1000%1000 == 500 || this->GetRWeapon()/1000%1000 == 501)
		return true;
	else
		return false;
}
BOOL	CRole::IsGuard(void)
{
	if (this->IsNpc() && strstr(this->GetName(), g_objGameDataSet.GetStr(100028)))
		return true;
	return false;
}
BOOL	CRole::IsMyPet(void)
{
	if(!this->IsPet())
		return false;
	if(g_objHero.CheckPet(this->GetID()))
		return true;
	return false;
}
BOOL	CRole::IsHypersensitive()
{
	int nRoleType = this->GetRoleType();
	if(nRoleType == _ROLE_SHOPKEEPER_NPC || 
		nRoleType == _ROLE_TASK_NPC ||
		nRoleType == _ROLE_STORAGE_NPC ||
		nRoleType == _ROLE_TRUNCK_NPC ||
		nRoleType == _ROLE_FACE_NPC ||
		nRoleType == _ROLE_FORGE_NPC ||
		nRoleType == _ROLE_EMBED_NPC ||
		nRoleType == _ROLE_STATUARY_NPC ||
		nRoleType == _ROLE_SYNFLAG_NPC ||
		nRoleType == _ROLE_DICE_NPC
		)
	{
		return true;
	}
	return false;
}
BOOL	CRole::IsDeadSpecialMonster()
{
	if (this->IsMonster() && (this->GetLook() == 102 || this->GetLook() == 103 || this->GetLook() == 104)
			&& this->TestStatus(USERSTATUS_DIE))
		return true;
	return false;
}
