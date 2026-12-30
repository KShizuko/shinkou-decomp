#include "Radar.h"
#include "GameDataSet.h"
#include "3DGameMap.h"
#include "GamePlayerSet.h"
#include "nd_bitmap.h"

const int _MAP_FRAME_SIZEX = 128;
const int _MAP_FRAME_SIZEY = 128;

CRadar::CRadar()
{
	m_setNpcInfo.clear();
	this->LoadNpc();
}

CRadar::~CRadar()
{
	m_setNpcInfo.clear();
}
void CRadar::LoadNpc()
{
	FILE* fp = fopen("ini/Radar.ini", "r");
	if(!fp)
		return;
	while(true)
	{
		NpcInfo info;
		int nResult = fscanf(fp, "%u %u %u\n", &info.idMapDoc, &info.posNpc.x, &info.posNpc.y);
		if(nResult == EOF)
		{
			fclose(fp);
			return;
		}
		if(nResult == 3)
		{
			m_setNpcInfo.push_back(info);
		}
	}
}
void CRadar::Show(CMyPos posScr, OBJID idMap, int nMode)
{
	const char szAniFile[] = "ani/MiniMap.ani";
	char szAniName[256] = "";
	sprintf(szAniName, "%u", idMap);
	CAni::s_pDai->Load((char*)szAniFile, true);
	extern CRITICAL_SECTION	sAniCritical;
	::EnterCriticalSection(&sAniCritical);
	if(CAni::s_pDai->Locate((char*)szAniFile, szAniName, CAni::s_pFrameSet) != IDai::SUCCESS)
	{
		::LeaveCriticalSection(&sAniCritical);
		return;
	}
	::LeaveCriticalSection(&sAniCritical);
	CAni* pAni = g_objGameDataSet.GetDataAni((char*)szAniFile, szAniName);
	CAni* pHeroAni = g_objGameDataSet.GetDataAni((char*)szAniFile, "Hero");
	CAni* pAniTeam = g_objGameDataSet.GetDataAni((char*)szAniFile, "TeamMember");
	CAni* pAniNpc = g_objGameDataSet.GetDataAni((char*)szAniFile, "Npc");

	if(!pAni)
		return;
	if(pAni->GetFrameAmount() != 3)
		return;
	switch(nMode)
	{
	case _MODE_512:
		{
			if(pAni->GetSize(2).iWidth < _MAP_FRAME_SIZEX)
				posScr.x += (_MAP_FRAME_SIZEX - pAni->GetSize(2).iWidth)/2;
			if(pAni->GetSize(2).iHeight < _MAP_FRAME_SIZEY)
				posScr.y += (_MAP_FRAME_SIZEY - pAni->GetSize(2).iHeight)/2;
			CMySize sizeAni = pAni->GetSize(2);

			CMyPos posScreenCenter;
			posScreenCenter.x = _SCR_WIDTH/2;
			posScreenCenter.y = _SCR_HEIGHT/2;
			CMyPos posWorldCenter;
			g_objGameMap.Screen2World(posScreenCenter.x, posScreenCenter.y,
			posWorldCenter.x, posWorldCenter.y);
			CMyPos posBgCenter;
			g_objGameMap.World2Bg(posWorldCenter.x, posWorldCenter.y, posBgCenter.x, posBgCenter.y);

			CMySize sizeBg;
			g_objGameMap.GetBgSize(sizeBg);

			float fScaleX = 512.0f / sizeBg.iWidth;
			float fScaleY = 512.0f / sizeBg.iHeight;
			if(sizeBg.iWidth > sizeBg.iHeight)
			{
				fScaleY = fScaleY * sizeBg.iHeight / sizeBg.iWidth;
			}
			if(sizeBg.iWidth < sizeBg.iHeight)
			{
				fScaleX = fScaleX * sizeBg.iWidth / sizeBg.iHeight;
			}

			CMyPos posAniCenter;
			posAniCenter.x = posBgCenter.x * fScaleX;
			posAniCenter.y = posBgCenter.y * fScaleY;
			CMyPos posAni;
			posAni.x = posAniCenter.x - _MAP_FRAME_SIZEX/2;
			posAni.y = posAniCenter.y - _MAP_FRAME_SIZEY/2;

			if(posAni.x < 0)
				posAni.x = 0;
			if(posAni.y < 0)
				posAni.y = 0;
			if(posAni.x > sizeAni.iWidth-_MAP_FRAME_SIZEX)
				posAni.x = sizeAni.iWidth-_MAP_FRAME_SIZEX;
			if(posAni.y > sizeAni.iHeight-_MAP_FRAME_SIZEY)
				posAni.y = sizeAni.iHeight-_MAP_FRAME_SIZEY;
			CMyBitmap* pBmp = pAni->GetFrame(2);
			if(!pBmp)
				return;

			RECT rect = {posAni.x, posAni.y, posAni.x + _MAP_FRAME_SIZEX, posAni.y + _MAP_FRAME_SIZEY};
			pBmp->ShowEx(posScr.x, posScr.y, &rect, _MAP_FRAME_SIZEX, _MAP_FRAME_SIZEY);

			if(pHeroAni)
			{
				CMySize sizeHero = pHeroAni->GetSize(0);
				g_objGameMap.GetBgSize(sizeBg);
				CMyPos posHeroCell, posHeroBg, posHeroScr, posHeroWorld;
				g_objHero.GetPos(posHeroCell);
				g_objGameMap.Cell2World(posHeroCell.x, posHeroCell.y, posHeroWorld.x, posHeroWorld.y);
				g_objGameMap.World2Bg(posHeroWorld.x, posHeroWorld.y, posHeroBg.x, posHeroBg.y);

				posHeroScr.x = posScr.x - posAni.x + posHeroBg.x * fScaleX - sizeHero.iWidth/2;
				posHeroScr.y = posScr.y - posAni.y + posHeroBg.y * fScaleY - sizeHero.iHeight/2;
				pHeroAni->Show(0, posHeroScr.x, posHeroScr.y);
			}
			BOOL bShowLeader = true;
			if(g_objHero.IsTeamLeader())
				bShowLeader = false;
			if(g_objHero.GetTeamMemberAmount() == 0)
				bShowLeader = false;
			if(::TimeGet() - g_objHero.GetTeamLeaderFlashTime() > 10 * 1000)
				bShowLeader = false;
			if(pAniTeam && bShowLeader)
			{
				CMySize sizeTeam = pAniTeam->GetSize(0);
				g_objGameMap.GetBgSize(sizeBg);
				CMyPos posTeamCell, posTeamBg, posTeamScr, posTeamWorld;
				posTeamCell = g_objHero.GetTeamLeaderPos();
				g_objGameMap.Cell2World(posTeamCell.x, posTeamCell.y, posTeamWorld.x, posTeamWorld.y);
				g_objGameMap.World2Bg(posTeamWorld.x, posTeamWorld.y, posTeamBg.x, posTeamBg.y);

				posTeamScr.x = posScr.x - posAni.x + posTeamBg.x * fScaleX - sizeTeam.iWidth/2;
				posTeamScr.y = posScr.y - posAni.y + posTeamBg.y * fScaleY - sizeTeam.iHeight/2;
				if(posTeamScr.x > posScr.x && posTeamScr.y > posScr.y
					&& posTeamScr.x < posScr.x + _MAP_FRAME_SIZEX - sizeTeam.iWidth
					&& posTeamScr.y < posScr.y + _MAP_FRAME_SIZEY - sizeTeam.iHeight)
					pAniTeam->Show(0, posTeamScr.x, posTeamScr.y);
			}
			if (pAniNpc)
			{
				int nAmount = m_setNpcInfo.size();
				for(int i = 0; i < nAmount; i ++)
				{
					NpcInfo info = m_setNpcInfo[i];
					if(info.idMapDoc == g_objGameMap.GetIDDoc())
					{
						CMySize sizeNpc = pAniNpc->GetSize(0);
						g_objGameMap.GetBgSize(sizeBg);
						CMyPos posNpcCell, posNpcBg, posNpcScr, posNpcWorld;
						posNpcCell = info.posNpc;

						g_objGameMap.Cell2World(posNpcCell.x, posNpcCell.y, posNpcWorld.x, posNpcWorld.y);
						g_objGameMap.World2Bg(posNpcWorld.x, posNpcWorld.y, posNpcBg.x, posNpcBg.y);

						posNpcScr.x = posScr.x - posAni.x + posNpcBg.x * fScaleX - sizeNpc.iWidth/2;
						posNpcScr.y = posScr.y - posAni.y + posNpcBg.y * fScaleY - sizeNpc.iHeight/2;
						if(posNpcScr.x > posScr.x && posNpcScr.y > posScr.y
							&& posNpcScr.x < posScr.x + _MAP_FRAME_SIZEX - sizeNpc.iWidth
							&& posNpcScr.y < posScr.y + _MAP_FRAME_SIZEY - sizeNpc.iHeight
							)
							pAniNpc->Show(0, posNpcScr.x, posNpcScr.y);
					}
				}
			}
		}
		break;
	case _MODE_256:
		{
			if(pAni->GetSize(1).iWidth < _MAP_FRAME_SIZEX)
				posScr.x += (_MAP_FRAME_SIZEX - pAni->GetSize(1).iWidth)/2;
			if(pAni->GetSize(1).iHeight < _MAP_FRAME_SIZEY)
				posScr.y += (_MAP_FRAME_SIZEY - pAni->GetSize(1).iHeight)/2;
			CMySize sizeAni = pAni->GetSize(1);

			CMyPos posScreenCenter;
			posScreenCenter.x = _SCR_WIDTH/2;
			posScreenCenter.y = _SCR_HEIGHT/2;
			CMyPos posWorldCenter;
			g_objGameMap.Screen2World(posScreenCenter.x, posScreenCenter.y,
			posWorldCenter.x, posWorldCenter.y);
			CMyPos posBgCenter;
			g_objGameMap.World2Bg(posWorldCenter.x, posWorldCenter.y, posBgCenter.x, posBgCenter.y);

			CMySize sizeBg;
			g_objGameMap.GetBgSize(sizeBg);

			float fScaleX = 256.0f / sizeBg.iWidth;
			float fScaleY = 256.0f / sizeBg.iHeight;
			if(sizeBg.iWidth > sizeBg.iHeight)
			{
				fScaleY = fScaleY * sizeBg.iHeight / sizeBg.iWidth;
			}
			if(sizeBg.iWidth < sizeBg.iHeight)
			{
				fScaleX = fScaleX * sizeBg.iWidth / sizeBg.iHeight;
			}

			CMyPos posAniCenter;
			posAniCenter.x = posBgCenter.x * fScaleX;
			posAniCenter.y = posBgCenter.y * fScaleY;
			CMyPos posAni;
			posAni.x = posAniCenter.x - _MAP_FRAME_SIZEX/2;
			posAni.y = posAniCenter.y - _MAP_FRAME_SIZEY/2;

			if(posAni.x < 0)
				posAni.x = 0;
			if(posAni.y < 0)
				posAni.y = 0;
			if(posAni.x > sizeAni.iWidth-_MAP_FRAME_SIZEX)
				posAni.x = sizeAni.iWidth-_MAP_FRAME_SIZEX;
			if(posAni.y > sizeAni.iHeight-_MAP_FRAME_SIZEY)
				posAni.y = sizeAni.iHeight-_MAP_FRAME_SIZEY;
			CMyBitmap* pBmp = pAni->GetFrame(1);
			if(!pBmp)
				return;

			RECT rect = {posAni.x, posAni.y, posAni.x + _MAP_FRAME_SIZEX, posAni.y + _MAP_FRAME_SIZEY};
			pBmp->ShowEx(posScr.x, posScr.y, &rect, _MAP_FRAME_SIZEX, _MAP_FRAME_SIZEY);

			if(pHeroAni)
			{
				CMySize sizeHero = pHeroAni->GetSize(0);
				g_objGameMap.GetBgSize(sizeBg);
				CMyPos posHeroCell, posHeroBg, posHeroScr, posHeroWorld;
				g_objHero.GetPos(posHeroCell);
				g_objGameMap.Cell2World(posHeroCell.x, posHeroCell.y, posHeroWorld.x, posHeroWorld.y);
				g_objGameMap.World2Bg(posHeroWorld.x, posHeroWorld.y, posHeroBg.x, posHeroBg.y);

				posHeroScr.x = posScr.x - posAni.x + posHeroBg.x * fScaleX - sizeHero.iWidth/2;
				posHeroScr.y = posScr.y - posAni.y + posHeroBg.y * fScaleY - sizeHero.iHeight/2;
				pHeroAni->Show(0, posHeroScr.x, posHeroScr.y);
			}
			BOOL bShowLeader = true;
			if(g_objHero.IsTeamLeader())
				bShowLeader = false;
			if(g_objHero.GetTeamMemberAmount() == 0)
				bShowLeader = false;
			if(::TimeGet() - g_objHero.GetTeamLeaderFlashTime() > 10 * 1000)
				bShowLeader = false;
			if(pAniTeam && bShowLeader)
			{
				CMySize sizeTeam = pAniTeam->GetSize(0);
				g_objGameMap.GetBgSize(sizeBg);
				CMyPos posTeamCell, posTeamBg, posTeamScr, posTeamWorld;
				posTeamCell = g_objHero.GetTeamLeaderPos();
				g_objGameMap.Cell2World(posTeamCell.x, posTeamCell.y, posTeamWorld.x, posTeamWorld.y);
				g_objGameMap.World2Bg(posTeamWorld.x, posTeamWorld.y, posTeamBg.x, posTeamBg.y);

				posTeamScr.x = posScr.x - posAni.x + posTeamBg.x * fScaleX - sizeTeam.iWidth/2;
				posTeamScr.y = posScr.y - posAni.y + posTeamBg.y * fScaleY - sizeTeam.iHeight/2;
				if(posTeamScr.x > posScr.x && posTeamScr.y > posScr.y
					&& posTeamScr.x < posScr.x + _MAP_FRAME_SIZEX - sizeTeam.iWidth
					&& posTeamScr.y < posScr.y + _MAP_FRAME_SIZEY - sizeTeam.iHeight)
					pAniTeam->Show(0, posTeamScr.x, posTeamScr.y);
			}
			if (pAniNpc)
			{
				int nAmount = m_setNpcInfo.size();
				for(int i = 0; i < nAmount; i ++)
				{
					NpcInfo info = m_setNpcInfo[i];
					if(info.idMapDoc == g_objGameMap.GetIDDoc())
					{
						CMySize sizeNpc = pAniNpc->GetSize(0);
						g_objGameMap.GetBgSize(sizeBg);
						CMyPos posNpcCell, posNpcBg, posNpcScr, posNpcWorld;
						posNpcCell = info.posNpc;

						g_objGameMap.Cell2World(posNpcCell.x, posNpcCell.y, posNpcWorld.x, posNpcWorld.y);
						g_objGameMap.World2Bg(posNpcWorld.x, posNpcWorld.y, posNpcBg.x, posNpcBg.y);

						posNpcScr.x = posScr.x - posAni.x + posNpcBg.x * fScaleX - sizeNpc.iWidth/2;
						posNpcScr.y = posScr.y - posAni.y + posNpcBg.y * fScaleY - sizeNpc.iHeight/2;
						if(posNpcScr.x > posScr.x && posNpcScr.y > posScr.y
							&& posNpcScr.x < posScr.x + _MAP_FRAME_SIZEX - sizeNpc.iWidth
							&& posNpcScr.y < posScr.y + _MAP_FRAME_SIZEY - sizeNpc.iHeight
							)
							pAniNpc->Show(0, posNpcScr.x, posNpcScr.y);
					}
				}
			}
		}
		break;
	case _MODE_128:
		{
			if(pAni->GetSize(0).iWidth < _MAP_FRAME_SIZEX)
				posScr.x += (_MAP_FRAME_SIZEX - pAni->GetSize(0).iWidth)/2;
			if(pAni->GetSize(0).iHeight < _MAP_FRAME_SIZEY)
				posScr.y += (_MAP_FRAME_SIZEY - pAni->GetSize(0).iHeight)/2;
			pAni->Show(0, posScr.x, posScr.y);

			CMySize sizeBg;
			if(pHeroAni)
			{
				CMySize sizeHero = pHeroAni->GetSize(0);
				g_objGameMap.GetBgSize(sizeBg);
				CMyPos posHeroCell, posHeroBg, posHeroScr, posHeroWorld;
				g_objHero.GetPos(posHeroCell);
				g_objGameMap.Cell2World(posHeroCell.x, posHeroCell.y, posHeroWorld.x, posHeroWorld.y);
				g_objGameMap.World2Bg(posHeroWorld.x, posHeroWorld.y, posHeroBg.x, posHeroBg.y);

				float fScaleX = 128.0f / sizeBg.iWidth;
				float fScaleY = 128.0f / sizeBg.iHeight;
				if(sizeBg.iWidth > sizeBg.iHeight)
				{
					fScaleY = fScaleY * sizeBg.iHeight / sizeBg.iWidth;
				}
				if(sizeBg.iWidth < sizeBg.iHeight)
				{
					fScaleX = fScaleX * sizeBg.iWidth / sizeBg.iHeight;
				}
				posHeroScr.x = posScr.x + posHeroBg.x * fScaleX - sizeHero.iWidth/2;
				posHeroScr.y = posScr.y + posHeroBg.y * fScaleY - sizeHero.iHeight/2;
				pHeroAni->Show(0, posHeroScr.x, posHeroScr.y);
			}
			BOOL bShowLeader = true;
			if(g_objHero.IsTeamLeader())
				bShowLeader = false;
			if(g_objHero.GetTeamMemberAmount() == 0)
				bShowLeader = false;
			if(::TimeGet() - g_objHero.GetTeamLeaderFlashTime() > 10 * 1000)
				bShowLeader = false;
			if(pAniTeam && bShowLeader)
			{
				CMySize sizeTeam = pAniTeam->GetSize(0);
				g_objGameMap.GetBgSize(sizeBg);
				CMyPos posTeamCell, posTeamBg, posTeamScr, posTeamWorld;
				posTeamCell = g_objHero.GetTeamLeaderPos();
				g_objGameMap.Cell2World(posTeamCell.x, posTeamCell.y, posTeamWorld.x, posTeamWorld.y);
				g_objGameMap.World2Bg(posTeamWorld.x, posTeamWorld.y, posTeamBg.x, posTeamBg.y);

				float fScaleX = 128.0f / sizeBg.iWidth;
				float fScaleY = 128.0f / sizeBg.iHeight;
				if(sizeBg.iWidth > sizeBg.iHeight)
				{
					fScaleY = fScaleY * sizeBg.iHeight / sizeBg.iWidth;
				}
				if(sizeBg.iWidth < sizeBg.iHeight)
				{
					fScaleX = fScaleX * sizeBg.iWidth / sizeBg.iHeight;
				}
				posTeamScr.x = posScr.x + posTeamBg.x * fScaleX - sizeTeam.iWidth/2;
				posTeamScr.y = posScr.y + posTeamBg.y * fScaleY - sizeTeam.iHeight/2;
				pAniTeam->Show(0, posTeamScr.x, posTeamScr.y);
			}
			if (pAniNpc)
			{
				int nAmount = m_setNpcInfo.size();
				for(int i = 0; i < nAmount; i ++)
				{
					NpcInfo info = m_setNpcInfo[i];
					if(info.idMapDoc == g_objGameMap.GetIDDoc())
					{
						CMySize sizeNpc = pAniNpc->GetSize(0);
						g_objGameMap.GetBgSize(sizeBg);
						CMyPos posNpcCell, posNpcBg, posNpcScr, posNpcWorld;
						posNpcCell = info.posNpc;

						g_objGameMap.Cell2World(posNpcCell.x, posNpcCell.y, posNpcWorld.x, posNpcWorld.y);
						g_objGameMap.World2Bg(posNpcWorld.x, posNpcWorld.y, posNpcBg.x, posNpcBg.y);

						float fScaleX = 128.0f / sizeBg.iWidth;
						float fScaleY = 128.0f / sizeBg.iHeight;
						if(sizeBg.iWidth > sizeBg.iHeight)
						{
							fScaleY = fScaleY * sizeBg.iHeight / sizeBg.iWidth;
						}
						if(sizeBg.iWidth < sizeBg.iHeight)
						{
							fScaleX = fScaleX * sizeBg.iWidth / sizeBg.iHeight;
						}
						posNpcScr.x = posScr.x + posNpcBg.x * fScaleX - sizeNpc.iWidth/2;
						posNpcScr.y = posScr.y + posNpcBg.y * fScaleY - sizeNpc.iHeight/2;
						pAniNpc->Show(0, posNpcScr.x, posNpcScr.y);
					}
				}
			}
		}
		break;
	}
}
