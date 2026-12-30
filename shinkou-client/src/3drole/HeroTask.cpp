#include "Hero.h"
#include "AllMsg.h"
#include "3DGamemap.h"
#include "GamePlayerset.h"

int CHero::GetTaskDialogLineAmount()
{
	return m_objTaskDialog.GetLineAmount();
}
TaskDialogLine*	CHero::GetTaskDialogLineByIndex(int nIndex)
{
	return m_objTaskDialog.GetLineByIndex(nIndex);
}
void CHero::AnswerTaskDialog(int nIndex, char* pszEdit)
{
	CMsgTaskDialog msg;
	if(msg.Create(nIndex, pszEdit))
		msg.Send();

	m_bTaskDialogOpen = false;
}
void CHero::CreateTaskDialog()
{
	m_objTaskDialog.Create();
}
void CHero::ActiveNpc(OBJID idNpc)
{
	if (idNpc == ID_NONE)
		return;
	CMsgNpc msg;
	if (msg.Create(EVENT_BEACTIVED, idNpc))
		msg.Send();
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idNpc);
	if(pPlayer)
	{
		CMyPos posPlayer;
		pPlayer->GetPos(posPlayer.x, posPlayer.y);
		CMyPos posHero;
		this->GetPos(posHero.x, posHero.y);
		int nDir = g_objGameMap.GetDirection(posPlayer.x, posPlayer.y, posHero.x, posHero.y);
		int nType = pPlayer->GetRoleType();
		if(nType != _ROLE_STATUARY_NPC && nType != _ROLE_SYNFLAG_NPC && nType != _ROLE_MAGICGOAL_NPC
			&& nType != _ROLE_WEAPONGOAL_NPC && nType != _ROLE_BOWGOAL_NPC && nType != _ROLE_BOOTH_NPC)
		{
			pPlayer->m_pIRoleView->SetVariable(_VAR_DIRECT_DIR, nDir);
		}
	}
}
void CHero::AddTaskDialogLine(TaskDialogLine* pLine)
{
	m_objTaskDialog.AddLine(pLine);
}
