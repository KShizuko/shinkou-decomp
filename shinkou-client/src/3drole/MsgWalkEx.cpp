#include "AllMsg.h"
#include "Hero.h"
#include "GamePlayerSet.h"
#include "Pet.h"
#include "3DGameMap.h"

CMsgWalkEx::CMsgWalkEx()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgWalkEx::~CMsgWalkEx()
{

}
BOOL CMsgWalkEx::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;
	
	if(_MSG_WALKEX != this->GetType())
		return false;
	
	return true;
}
void CMsgWalkEx::Process(void *pInfo)
{
#ifdef _MSGDEBUG
	::LogMsg("Process CMsgWalk, idUser:%u, dir:%u",
		m_pInfo->idUser,
		m_pInfo->ucDir);
#endif
	if (m_pInfo->idUser == g_objHero.GetID())
	{
		g_objHero.SetAlignPos(m_pInfo->usPosX, m_pInfo->usPosY);
		return;
	}

	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->idUser);
	if (pPlayer && pPlayer->IsMyPet())
	{
		CPet* pPet = (CPet*)pPlayer;
		pPet->SetAlignPos(m_pInfo->usPosX, m_pInfo->usPosY);
	}
}
