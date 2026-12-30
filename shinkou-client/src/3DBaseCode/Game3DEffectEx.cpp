#include "Game3DEffectEx.h"
#include "3DEffect.h"
#include "GameDataSet.h"
#include "3DRolePart.h"
#include "3DRoleData.h"
#include "3DRole.h"

CGame3DEffectEx::CGame3DEffectEx()
{
	m_setInfo.clear();
	this->Clear();
	m_nOffsetY = 0;
	m_Height = 0;
	m_bOblique = true;

	m_fX = 0.0;
	m_fY = 0.0;
	m_fZ = 0.0;
}

CGame3DEffectEx::~CGame3DEffectEx()
{
	this->Clear();
}

void CGame3DEffectEx::Show(CMyPos posWorld)
{
	int nAmount = m_setInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo)
		{
			CMyPos myPosWorld;
			myPosWorld = posWorld;
			myPosWorld.y += m_nOffsetY;
			this->Show(pInfo, myPosWorld);
		}
	}
}
void CGame3DEffectEx::Show(C3DRolePart* pPart)
{
	if(!pPart)
		return;
	for(int i = 0; i < m_setInfo.size(); i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo)
		{
			this->Show(pInfo, pPart);
		}
	}
	this->Process();
}

void CGame3DEffectEx::Rotate(float x, float y, float z)
{
	m_fX = x;
	m_fY = y;
	m_fZ = z;
}

void CGame3DEffectEx::SetHeight ( float fHeight )
{
	m_Height = fHeight;
}
void CGame3DEffectEx::Show(Game3DEffectExInfo* pInfo, C3DRolePart* pPart)
{
	if(!pInfo)
		return;
	if(!pInfo->bShow)
		return;
	if(!pPart)
		return;
	Game3DEffectExInfo* pMyInfo = pInfo;

	int nAmount = pInfo->nInfoAmount;
	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectIdInfo* pIDInfo = pInfo->pIDInfo+i;

		C3DEffect* pEffect = g_objGameDataSet.Get3DEffect(pIDInfo->idEffect);
		if(!pEffect)
			return;

		C3DTexture* pTexture = g_objGameDataSet.Get3DTexture(pIDInfo->idTexture);
		if(!pTexture)
			return;

		pEffect->SetTexture(pTexture);
		pEffect->SetFrames(pMyInfo->dwCurrentFrameIndex);

		pEffect->RestoreShapeInfo(pIDInfo->pShapeInfoBuf);

		C3DObjPartInfo* pInfo = pPart->GetInfo(0);
		if(!pInfo)
			return;

		C3DObj* pObj = g_objGameDataSet.Get3DObj(pInfo->idMesh);
		if(!pObj)
			return;
		pEffect->Bind(pObj);
		pEffect->Draw(false);

		pEffect->BackupShapeInfo(pIDInfo->pShapeInfoBuf);
	}
}

void CGame3DEffectEx::Show(Game3DEffectExInfo* pInfo, CMyPos posWorld)
{
	if(!pInfo)
		return;
	if(!pInfo->bShow)
		return;

	int nAmount = pInfo->nInfoAmount;

	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectIdInfo* pIDInfo = pInfo->pIDInfo+i;

		C3DEffect* pEffect = g_objGameDataSet.Get3DEffect(pIDInfo->idEffect);
		if(!pEffect)
			return;

		C3DTexture* pTexture = g_objGameDataSet.Get3DTexture(pIDInfo->idTexture);
		if(!pTexture)
			return;

		pEffect->SetTexture(pTexture);
		pEffect->SetFrames(pInfo->dwCurrentFrameIndex);

		pEffect->RestoreShapeInfo(pIDInfo->pShapeInfoBuf);

		if(pInfo->bSelfRotate)
			pEffect->Rotate(0, 0, pInfo->fDir);
		else
			pEffect->Rotate(m_fX, m_fY, m_fZ);
		pEffect->Move(0, 0, m_Height*1.4);
		if(m_bOblique)
			pEffect->Rotate ( D3DXToRadian ( -45.0f ), 0, 0 );
		pEffect->Move(posWorld.x + pInfo->nOffsetX, 0, posWorld.y + pInfo->nOffsetY);
		pEffect->Draw(false);

		pEffect->BackupShapeInfo(pIDInfo->pShapeInfoBuf);
	}
}

BOOL CGame3DEffectEx::Process(Game3DEffectExInfo* pInfo)
{
	int nAmount = pInfo->nInfoAmount;
	if(nAmount <= 0)
		return true;

	if(!pInfo)
		return true;

	int nMaxFrameAmount = 0;
	{
		Game3DEffectIdInfo* pIdInfo = pInfo->pIDInfo;
		if(pIdInfo)
		{
			C3DEffect* pEffect = g_objGameDataSet.Get3DEffect(pIdInfo->idEffect);
			if(pEffect)
				nMaxFrameAmount = pEffect->GetFrames();
		}
	}

	DWORD dwTimePass = ::TimeGet() - pInfo->dwTimeBegin;
	if(dwTimePass < pInfo->dwTimeDelay)
	{
		pInfo->bShow = false;
		return false;
	}

	dwTimePass -= pInfo->dwTimeDelay;
	DWORD dwAllTime = pInfo->dwLoopTime * (pInfo->dwFrameInterval*nMaxFrameAmount+pInfo->dwLoopInterval)-pInfo->dwLoopInterval;
	if(dwAllTime <= dwTimePass)
	{
		return true;
	}

	int nData = (pInfo->dwFrameInterval*nMaxFrameAmount+pInfo->dwLoopInterval);
	if(nData == 0)
		nData = 1;
	int nTime = (int)(dwTimePass/nData);
	DWORD dwTimePassThisLoop = dwTimePass - (pInfo->dwFrameInterval*nMaxFrameAmount+pInfo->dwLoopInterval)*nTime;
	int nFrameIndex = dwTimePassThisLoop/pInfo->dwFrameInterval;
	if(nFrameIndex >= nMaxFrameAmount)
	{
		pInfo->bShow = false;
	}
	else
	{
		pInfo->bShow = true;
		pInfo->dwCurrentFrameIndex = nFrameIndex;
	}
	return false;
}

BOOL CGame3DEffectEx::Process()
{
	int nAmount = m_setInfo.size();
	if(nAmount <= 0)
		return true;
	for(int i = nAmount-1; i >= 0; i --)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo)
		{
			if(this->Process(pInfo))
			{
				this->Delete(pInfo->szIndex);
			}
		}
	}
	return false;
}

void CGame3DEffectEx::Advance(DWORD dwTime)
{
	for(int i = m_setInfo.size()-1; i >= 0; i--)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo->dwTimeBegin >= dwTime)
			pInfo->dwTimeBegin -= dwTime;
		else
			pInfo->dwTimeBegin = 0;
	}
}

void CGame3DEffectEx::Clear()
{
	int nAmount = m_setInfo.size();
	for(int i = nAmount-1; i >= 0; i--)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo->pIDInfo)
		{
			int nMyAmount = pInfo->nInfoAmount;
			for(int i = 0; i < nMyAmount; i ++)
			{
				Game3DEffectIdInfo* pMyInfo = pInfo->pIDInfo + i;
				if(pMyInfo)
					C3DEffect::DestroyShapeInfo(pMyInfo->pShapeInfoBuf, pMyInfo->nShapes);
			}

			delete[] pInfo->pIDInfo;
			pInfo->pIDInfo = NULL;
		}

		SAFE_DELETE(pInfo);
	}

	m_setInfo.clear();
}

void CGame3DEffectEx::Delete(char* pszIndex)
{
	if(!pszIndex)
		return;

	int nAmount = m_setInfo.size();
	for(int i= 0; i< nAmount; i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo && 0 == strcmp(pszIndex, pInfo->szIndex))
		{
			m_setInfo.erase(m_setInfo.begin()+i);
			if (pInfo->pIDInfo)
			{
				int nMyAmount = pInfo->nInfoAmount;
				for(int i = 0; i < nMyAmount; i ++)
				{
					Game3DEffectIdInfo* pMyInfo = pInfo->pIDInfo + i;
					if(pMyInfo)
						C3DEffect::DestroyShapeInfo(pMyInfo->pShapeInfoBuf, pMyInfo->nShapes);
				}

				delete[] pInfo->pIDInfo;
				pInfo->pIDInfo = NULL;
			}

			SAFE_DELETE(pInfo);
			return;
		}
	}
}

void CGame3DEffectEx::Add(Game3DEffectExInfo* pInfo)
{
	if(!pInfo)
		return;
	m_setInfo.push_back(pInfo);
}

void CGame3DEffectEx::Add(char* pszIndex, BOOL bSelfRotate, int nDir)
{
	if(strcmp(pszIndex, "none") == 0)
		return;
	if(strcmp(pszIndex, "fireball-l") == 0)
		return;
	const CMy3DEffectInfo* pEffectInfo = g_obj3DRoleData.GetMy3DEffectInfo(pszIndex);
	if (!pEffectInfo)
		return;






	Game3DEffectExInfo* pInfo = new Game3DEffectExInfo;
	MYASSERT (pInfo);
	memset(pInfo, 0L, sizeof(Game3DEffectExInfo));
	if(!bSelfRotate)
	{
		pInfo->bSelfRotate = false;
	}
	else
	{
		pInfo->bSelfRotate = true;
		pInfo->fDir = (float)(3.14159*9/4 - 3.14159/4*nDir);
	}
	pInfo->nInfoAmount = pEffectInfo->nAmount;
	pInfo->pIDInfo = new Game3DEffectIdInfo[pInfo->nInfoAmount];
	MYASSERT(pInfo->pIDInfo);

	for(int i = 0; i < pInfo->nInfoAmount; i++)
	{
		Game3DEffectIdInfo* pIDInfo = pInfo->pIDInfo+i;
		memset(pIDInfo, 0L, sizeof(Game3DEffectIdInfo));

		pIDInfo->idEffect		= pEffectInfo->idEffect[i];
		pIDInfo->idTexture		= pEffectInfo->idTexture[i];

		C3DEffect* pEffect = g_objGameDataSet.Get3DEffect(pIDInfo->idEffect);
		MYASSERT (pEffect);
		pEffect->ResetShape();
		pIDInfo->pShapeInfoBuf = pEffect->CreateShapeInfo();
		pIDInfo->nShapes = pEffect->GetShapeAmount();
		pEffect->BackupShapeInfo(pIDInfo->pShapeInfoBuf);
	}
	pInfo->dwTimeDelay	= pEffectInfo->nDelay;
	pInfo->dwLoopTime	= pEffectInfo->nLoopTime;
	pInfo->dwFrameInterval	= pEffectInfo->nFrameInterval;
	pInfo->dwLoopInterval	= pEffectInfo->nLoopInterval;
	pInfo->nOffsetX		= pEffectInfo->nOffsetX;
	pInfo->nOffsetY		= pEffectInfo->nOffsetY;
	pInfo->bShow		= true;
	strcpy(pInfo->szIndex, pszIndex);
	pInfo->dwTimeBegin = ::TimeGet();
	this->Add(pInfo);
}
void CGame3DEffectEx::EverPlay()
{
	int nAmount = m_setInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo)
		{
			pInfo->dwLoopTime = 99999999;
		}
	}
}
BOOL CGame3DEffectEx::TestEffect(char* pszIndex)
{
	if(!pszIndex)
		return false;
	int nAmount = m_setInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		Game3DEffectExInfo* pInfo = m_setInfo[i];
		if(pInfo)
		{
			if(strcmp(pInfo->szIndex, pszIndex) == 0)
				return true;
		}
	}
	return false;
}
