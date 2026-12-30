#include "SceneLayer.h"
#include "2DMapSceneObj.h"
#include "2DMapPuzzleObj.h"
#include "3DGameMap.h"
CSceneLayer::CSceneLayer()
{
	m_setMapObj.clear();
}
CSceneLayer::~CSceneLayer()
{
	int nAmount = m_setMapObj.size();
	for(int i = 0; i < nAmount; i++)
	{
		CMapObj* pObj = m_setMapObj[i];
		SAFE_DELETE(pObj);
	}
	m_setMapObj.clear();
}
void CSceneLayer::Show(CMyPos posShow)
{
	LayerShowInfo infoShow;
	CMyPos posView;
	g_objGameMap.GetViewPos(posView);
	posView.x += _SCR_WIDTH/2;
	posView.y += _SCR_HEIGHT/2;
	CMySize sizeMap;
	g_objGameMap.GetMapSize(sizeMap);
	CMyPos posCenter;
	posCenter.x         =sizeMap.iWidth*_CELL_WIDTH/2;
	posCenter.y         =sizeMap.iHeight*_CELL_HEIGHT/2;
	CMyPos posOffset;
	posOffset.x = posView.x - posCenter.x;
	posOffset.y = posView.y - posCenter.y;
	CMyPos posMyView;
	posMyView.x = posCenter.x + posOffset.x * this->GetMoveRateX()/100;
	posMyView.y = posCenter.y + posOffset.y * this->GetMoveRateY()/100;
	posMyView.x -= _SCR_WIDTH/2;
	posMyView.y -= _SCR_HEIGHT/2;

	infoShow.posViewPoint = posMyView;
	infoShow.nMoveRateX = this->GetMoveRateX();
	infoShow.nMoveRateY = this->GetMoveRateY();

	int nAmount = m_setMapObj.size();
	for(int i = 0; i < nAmount; i++)
	{
		CMapObj* pObj = m_setMapObj[i];
		if(pObj)
			pObj->Show(&infoShow);
	}
}
void CSceneLayer::Process(void* pInfo)
{
	int nAmount = m_setMapObj.size();
	for(int i = 0; i < nAmount; i++)
	{
		CMapObj* pObj = m_setMapObj[i];
		if(pObj)
			pObj->Process(NULL);
	}
}
int  CSceneLayer::GetType()
{
	return LAYER_SCENE;
}
void CSceneLayer::AddObj(CMapObj* pMapObj)
{
	if(!pMapObj)
		return;
	m_setMapObj.push_back(pMapObj);
}
void CSceneLayer::LoadDataLayer(FILE* fp)
{
	if(!fp)
		return;
    int nRateX, nRateY;
    fread(&nRateX, sizeof(int), 1, fp);
    fread(&nRateY, sizeof(int), 1, fp);
    this->SetMoveRateX(nRateX);
    this->SetMoveRateY(nRateY);
	int nAmount = 0;
	fread(&nAmount, sizeof(int), 1, fp);
	for(int i = 0; i < nAmount; i++)
	{
		int nMapObjType;
		fread(&nMapObjType, sizeof(int), 1, fp);
		switch(nMapObjType)
		{
		case MAP_SCENE:
			{
				C2DMapSceneObj* pSceneObj = new C2DMapSceneObj;
				if(pSceneObj)
				{
					pSceneObj->LoadDataObj(fp);
					this->AddObj(pSceneObj);
				}
			}
			break;
		case MAP_PUZZLE:
			{
				C2DMapPuzzleObj* pPuzzleObj = new C2DMapPuzzleObj;
				if(pPuzzleObj)
				{
					pPuzzleObj->LoadData(fp);
					this->AddObj(pPuzzleObj);
				}
			}
			break;
		default:
			break;
		}
	}
}
