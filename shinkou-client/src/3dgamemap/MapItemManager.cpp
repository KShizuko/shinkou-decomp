#include "MapItemManager.h"
#include "3DGamemap.h"
#include "Hero.h"

CMapItemManager::CMapItemManager()
{

}

CMapItemManager::~CMapItemManager()
{
	this->Destroy();
}
void CMapItemManager::Process()
{
	CMyPos posHero = g_objHero.GetAlignPos();

	int nAmount = m_setItemInfo.size();
	for(int i = nAmount-1; i >= 0; i--)
	{
		MapItemInfo* pInfo = m_setItemInfo[i];
		if(pInfo)
		{
			if(posHero.x > 0 && posHero.y > 0)
			{
				if(g_objGameMap.Outof9Block(posHero, pInfo->posCell))
				{
					CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
					if(pLayer)
					{
						pLayer->DelObj(pInfo->pMapItem);
					}

					m_setItemInfo.erase(m_setItemInfo.begin()+i);
					SAFE_DELETE(pInfo);
				}
			}
		}
	}
}
void CMapItemManager::Destroy()
{
	int nAmount = m_setItemInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		MapItemInfo* pInfo = m_setItemInfo[i];
		SAFE_DELETE(pInfo);
	}
	m_setItemInfo.clear();
}
