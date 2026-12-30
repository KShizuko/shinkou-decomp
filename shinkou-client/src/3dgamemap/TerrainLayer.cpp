#include "TerrainLayer.h"
#include "3DGameMap.h"
#include "Hero.h"
CTerrainLayer::CTerrainLayer()
{
	m_setPassage.clear();
	m_setRegion.clear();
	for(int i = 0; i < 5; i++)
		m_infoDragon[i].bFly = false;
}
CTerrainLayer::~CTerrainLayer()
{
	this->ClearPassage();
	this->ClearRegion();
}
CTerrainLayer* CTerrainLayer::CreateNew()
{
	CTerrainLayer* pLayer = new CTerrainLayer;
	return  pLayer;
}
void CTerrainLayer::Show(CMyPos posShow)
{
	m_bmpPuzzle.SetColor(g_objGameMap.GetARGB());
	if(g_objGameMap.IsDragon())
		this->ShowDragon();
	m_bmpPuzzle.Show(-posShow.x, -posShow.y);
}
void CTerrainLayer::ShowDragon()
{
	CMyPos posWorld, posBg;
	g_objHero.GetWorldPos(posWorld);
	g_objGameMap.World2Bg(posWorld.x, posWorld.y, posBg.x, posBg.y);
	CMyPos posView;
	g_objGameMap.GetViewPos(posView);
	CMyPos posViewBg;
	g_objGameMap.World2Bg(posView.x, posView.y, posViewBg.x, posViewBg.y);

	m_objDragon.SetLook(300);
	IRoleView* pDragon = &m_objDragon;
	for(int i = 0; i < 5; i++)
	{
		DragonInfo* pInfo = &m_infoDragon[i];
		if(!pInfo->bFly)
		{
			if(::RandGet(10) == 9)
			{
				pInfo->bFly = true;
				pInfo->nBeginX = posViewBg.x - 600;
				pInfo->nBeginY = ::RandGet(_SCR_HEIGHT) + posViewBg.y;
				pInfo->nPosX = pInfo->nBeginX;
				pInfo->nPosY = pInfo->nBeginY;
				pInfo->nEndX = _SCR_WIDTH + posViewBg.x + 600;
				pInfo->nEndY = pInfo->nBeginY;
				pInfo->dwTimeBegin = ::TimeGet();
				pInfo->fScale = (float)((::RandGet(30) + 20.0) * 0.01);
			}
		}
		else
		{
			int nFrameAmount = pDragon->SetAction(100);
			pDragon->SetLightOffset(0, 300.0f, -300.0f, -1000.0f, 0.8f, 0.1f, 0.1f, 0.1f);
			m_objDragon.SetFrame((::TimeGet() - pInfo->dwTimeBegin) / 30 % nFrameAmount);
			pInfo->nPosX = (int)(pInfo->fScale * 40 + pInfo->nPosX);
			if(pInfo->nPosX > pInfo->nEndX)
				pInfo->bFly = false;
			pDragon->SetPos(pInfo->nPosX, pInfo->nPosY, 0, 0, pInfo->fScale);
			pDragon->Draw(posView.x, posView.y);
		}
	}
	CMyBitmap::ClearBuffer(true, false, 0);
}
void CTerrainLayer::Process(void* pInfo)
{
}
int  CTerrainLayer::GetType()
{
	return LAYER_TERRAIN;
}
void CTerrainLayer::LoadPuzzle(char* pszFile)
{
	if(!pszFile)
		return;
	strcpy(m_szPuzzleFile, pszFile);
	m_bmpPuzzle.Load(pszFile);
}
void CTerrainLayer::ClearPassage()
{
	int nAmount =  m_setPassage.size();
	for(int i = 0; i < nAmount; i++)
	{
		PassageInfo* pInfo = m_setPassage[i];
		SAFE_DELETE(pInfo);
	}
	m_setPassage.clear();
}
void CTerrainLayer::AddPassage(CMyPos posMap, int nIndex)
{
	int nAmount =  m_setPassage.size();
	for(int i = 0; i < nAmount; i++)
	{
		PassageInfo* pInfo = m_setPassage[i];
		if(pInfo)
		{
			if((pInfo->nPosX == posMap.x) && (pInfo->nPosY == posMap.y))
			{
				pInfo->nIndex = nIndex;
				return;
			}
		}
	}
	PassageInfo* pInfo = new PassageInfo;
	if(pInfo)
	{
		pInfo->nPosX = posMap.x;
		pInfo->nPosY = posMap.y;
		pInfo->nIndex = nIndex;
		m_setPassage.push_back(pInfo);
	}
}
int  CTerrainLayer::GetExitIndex(CMyPos posCell)
{
	int nAmount =  m_setPassage.size();
	for(int i = 0; i < nAmount; i++)
	{
		PassageInfo* pInfo = m_setPassage[i];
		if(pInfo)
		{
			if((pInfo->nPosX == posCell.x) && (pInfo->nPosY == posCell.y))
			{
				return pInfo->nIndex;
			}
		}
	}
	return -1;
}
void CTerrainLayer::LoadDataPassage(FILE* fp)
{
	if(!fp)
		return;
	int nAmount;
	fread(&nAmount, sizeof(int), 1, fp);
	for(int i = 0; i < nAmount; i++)
	{
		PassageInfo infoPassage;
		fread(&infoPassage, sizeof(PassageInfo), 1, fp);
		CMyPos posCell;
		posCell.x = infoPassage.nPosX;
		posCell.y = infoPassage.nPosY;
		this->AddPassage(posCell, infoPassage.nIndex);

		CMyPos posWorld;
		g_objGameMap.Cell2World(posCell.x, posCell.y, posWorld.x, posWorld.y);
		g_objGameMap.Add3DMapEffect(posWorld, "Exit");
	}
}
void CTerrainLayer::GetPuzzleSize(CMySize& infoSize)
{
	m_bmpPuzzle.GetSize(infoSize);
}
int CTerrainLayer::GetPuzzleGrideSize()
{
	return m_bmpPuzzle.GetGrideSize();
}
void CTerrainLayer::ClearRegion()
{
	int nAmount = m_setRegion.size();
	for(int i = 0; i < nAmount; i ++)
	{
		C2DMapRegion* pRegion = m_setRegion[i];
		SAFE_DELETE(pRegion);
	}
	m_setRegion.clear();
}
void CTerrainLayer::AddRegion(C2DMapRegion* pRegion)
{
	m_setRegion.push_back(pRegion);
}
int  CTerrainLayer::GetRegionAmount()
{
	return m_setRegion.size();
}
C2DMapRegion* CTerrainLayer::GetRegionByINdex(int nIndex)
{
	int nAmount = m_setRegion.size();
	if(nIndex < 0 || nIndex >= nAmount)
		return NULL;
	else
		return m_setRegion[nIndex];
}
