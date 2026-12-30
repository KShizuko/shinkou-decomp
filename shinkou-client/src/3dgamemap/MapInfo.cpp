#include "3DGameMap.h"
#include "GamedataSet.h"
#include <map>
#include <string>
void CGameMap::ProcessRegion(CMyPos posCell)
{
	CTerrainLayer* pLayer = this->GetTerrainLayer();
	if(pLayer)
	{
		int nAmount = pLayer->GetRegionAmount();
		int i;
		for(i = 0; i < nAmount; i ++)
		{
			DWORD dwTimeNow = ::TimeGet();
			C2DMapRegion* pRegion = pLayer->GetRegionByINdex(i);
			if(pRegion)
			{
				RegionInfo* pInfo =  pRegion->GetInfo();
				if(pInfo->m_dwType == REGION_DESC&&
						posCell.x >= pInfo->m_posCell.x &&
						posCell.y >= pInfo->m_posCell.y &&
						posCell.x <= pInfo->m_posCell.x+pInfo->m_dwCx &&
						posCell.y <= pInfo->m_posCell.y+pInfo->m_dwCy &&
						(!pInfo->m_bAccess ||dwTimeNow - pInfo->m_dwAccessTime > 60 * 10 * 1000))
				{
					if(strcmp(m_szRegionName, pInfo->m_szString[0]) ==0)
					{
						break;
					}
					else
					{
						if(!m_bRegionNameChangeCount)
						{
							m_bRegionNameChangeCount = true;
							m_dwRegionNameChangeBegin = dwTimeNow;
							pInfo->m_dwAccessTime = dwTimeNow;
							break;
						}
						else
						{
							if(::TimeGet() - m_dwRegionNameChangeBegin > 3000)
							{
								strcpy(m_szRegionName, pInfo->m_szString[0]);
								strcpy(m_szRegionEffect, pInfo->m_szString[1]);
								m_dwRegionEffectBegin = dwTimeNow;
								m_bShowRegionEffect = true;
								m_bRegionNameChangeCount = false;
								pInfo->m_bAccess = true;
								break;
							}
						}
					}
				}
			}
		}
		if(i >= nAmount)
		{
			if(strcmp(m_szRegionName, "") !=0)
			{
				if(!m_bRegionNameChangeCount)
				{
					m_bRegionNameChangeCount = true;
					m_dwRegionNameChangeBegin = ::TimeGet();
				}
				else
				{
					if(::TimeGet() - m_dwRegionNameChangeBegin > 3000)
					{
						strcpy(m_szRegionName, "");
						m_bRegionNameChangeCount = false;
					}
				}
			}
		}
		else
		{
			m_bShowGobalRegionEffect = false;
		}
		if(m_bShowGobalRegionEffect)
		{
			m_bShowGobalRegionEffect = false;
			int nAmount = pLayer->GetRegionAmount();
			for(int i = 0; i < nAmount; i ++)
			{
				C2DMapRegion* pRegion = pLayer->GetRegionByINdex(i);
				if(pRegion)
				{
					RegionInfo* pInfo =  pRegion->GetInfo();
					if(pInfo->m_dwType == REGION_GOBALDESC)
					{
						strcpy(m_szRegionName, pInfo->m_szString[0]);
						strcpy(m_szRegionEffect, pInfo->m_szString[1]);
						m_dwRegionEffectBegin = ::TimeGet();
						m_bShowRegionEffect = true;
						break;
					}
				}
			}
		}
	}
}
void CGameMap::ShowRegionName()
{
	CMySize sizeFont = {1, 1};
	CMyBitmap::GetFontSize(sizeFont);
	int nX = _SCR_WIDTH - 60 - strlen(m_szRegionName) * sizeFont.iWidth;
	CMyBitmap::ShowString(nX, 0, 0xffffff00, m_szRegionName);
	CMyPos posBg, posWorld;
	this->Screen2World(_SCR_WIDTH/2, _SCR_HEIGHT/2, posWorld.x, posWorld.y);
	this->World2Bg(posWorld.x, posWorld.y, posBg.x, posBg.y);
	m_objRegionEffect.Show(posBg);
	m_objRegionEffect.Process();
	if(m_bShowRegionEffect)
	{
		if(strcmp(m_szRegionEffect, "NULL") == 0)
		{
			DWORD dwTimePass = ::TimeGet() - m_dwRegionEffectBegin;
			if(dwTimePass > 3000)
			{
				m_bShowRegionEffect = false;
				return;
			}
			DWORD dwAlpha;
			if(dwTimePass < 1000)
			{
				dwAlpha = 0xff*dwTimePass/1000;
				if(dwAlpha > 0xff)
					dwAlpha = 0xff;
			}
			else if(dwTimePass > 2000)
			{
				dwAlpha = 0xff-0xff*(dwTimePass-2000)/1000;
				if(dwAlpha > 0xff)
					dwAlpha = 0xff;
			}
			else
			{
				dwAlpha = 0xff;
			}
			CAni* pAni = g_objGameDataSet.GetDataAni("ani/common.ani", "RegionBox");
			CMyPos posAni = {_SCR_WIDTH/2 - 151, _SCR_HEIGHT/2 - 91};
			const int nNameFontSize = 32;
			CMyPos posStr = {_SCR_WIDTH/2 - nNameFontSize/2 * strlen(m_szRegionName)/2, _SCR_HEIGHT/2 - 21};
			if(!pAni)
				return;
			pAni->Show(0, posAni.x, posAni.y, dwAlpha);
			CMyBitmap::ShowString(posStr.x, posStr.y, 0x00ffff00 | (dwAlpha << 24), m_szRegionName, (char*)"楷体", nNameFontSize, true);
		}
		else
		{
			m_objRegionEffect.Add(m_szRegionEffect);
			m_bShowRegionEffect = false;
		}
	}
}
