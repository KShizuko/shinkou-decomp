#include "Hero.h"
#include "AllMsg.h"
#include "GameMsg.h"
#include "GamePlayerSet.h"
#include "GameDataSet.h"

void CHero::SetLastSyndicateApplyID(OBJID idApply)
{
	m_idLastSyndicateApply = idApply;
}
void CHero::SyndicateApplyJoin(OBJID idTarget)
{
	if(this->GetSydicateID() != ID_NONE)
	{
		OBJID idLeaveSyndicate = 100065;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idLeaveSyndicate));
		return;
	}
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idTarget);
	{
		if(!pPlayer)
		{
			OBJID idErrorTarget = 100066;
			g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idErrorTarget));
			return;
		}
	}
	if(pPlayer->GetSydicateID() == ID_NONE)
	{
		char szMsg[128];
		const OBJID idCanNotJion = 100067;
		sprintf(szMsg, g_objGameDataSet.GetStr(idCanNotJion), pPlayer->GetName());
		g_objGameMsg.AddMsg(szMsg);
		return;
	}

	CMsgSyndicate msg;
	if(msg.Create(APPLY_JOIN, idTarget))
	{
		msg.Send();
		OBJID idApplicationSend = 100069;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idApplicationSend));
	}
}
void CHero::SynDicateAcceptJoin()
{
	CMsgSyndicate msg;
	if(msg.Create(INVITE_JOIN, m_idLastSyndicateApply))
		msg.Send();
}
void CHero::SyndicateApplyInvite(OBJID idTarget)
{
	if(this->GetSydicateID() == ID_NONE)
	{
		OBJID idPleaseJoinSyndicateFirst = 100070;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idPleaseJoinSyndicateFirst));
		return;
	}
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idTarget);
	{
		if(!pPlayer)
		{
			OBJID idErrorTarget = 100072;
			g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idErrorTarget));
			return;
		}
	}
	if(pPlayer->GetSydicateID() != ID_NONE)
	{
		OBJID idTargetHaveSyndicate = 100073;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idTargetHaveSyndicate));
		return;
	}
	CMsgSyndicate msg;
	if(msg.Create(INVITE_JOIN, idTarget))
		msg.Send();
}
void CHero::SyndicateAcceptInvite()
{
	CMsgSyndicate msg;
	if(msg.Create(APPLY_JOIN, m_idLastSyndicateApply))
		msg.Send();
}
void CHero::SetLastSyndicateID(OBJID idSynDicate)
{
	m_idLastSyndicate = idSynDicate;
}
OBJID CHero::GetLastSyndicateID()
{
	return m_idLastSyndicate;
}
void CHero::SynContribute(DWORD dwMoney)
{
	if(this->GetSydicateID() == ID_NONE)
	{
		OBJID idHaveNoSynDicate = 100074;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idHaveNoSynDicate));
		return;
	}
	if(this->GetMoney() < dwMoney)
	{
		OBJID idMoneyNotEnough = 100075;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idMoneyNotEnough));
		return;
	}
	CMsgSyndicate msg;
	if(msg.Create(DONATE_MONEY, dwMoney))
		msg.Send();

	CMsgAction msgAction;
	CMyPos posHero;
	this->GetPos(posHero);
	if(msgAction.Create(this->GetID(), posHero.x, posHero.y, this->GetDir(), actionQuerySynInfo))
		msgAction.Send();
}
void CHero::SetSyndicateAnnounce(char* pszWord, BOOL bSend)
{
	if(pszWord)
	{
		if(bSend)
		{
			this->Talk(this->GetName(), pszWord, NULL, 0xffffffff, _TXTATR_SYNANNOUNCEG, _TXT_NORMAL);
			return;
		}
		strcpy(m_szSyndicateAnnounce, pszWord);
		::PostCmd(CMD_FLASH_SYNDICATE_WORD);
	}
}
char* CHero::GetSyndicateAnnounce()
{
	return m_szSyndicateAnnounce;
}
void CHero::QuerySynicateInfo()
{
	CMsgSyndicate msg;
	if(msg.Create(QUERY_SYNATTR, this->GetID()))
		msg.Send();
}
int		CHero::GetSynWarReportAmount ()
{
	return m_dequeSynWarReport.size();
}
char*	CHero::GetSynWarReportLine(int nIndex)
{
	int nAmount = m_dequeSynWarReport.size();
	if(nIndex >= nAmount && nIndex < 0)
		return NULL;
	return m_dequeSynWarReport[nIndex];
}
void	CHero::ClearSynWarReport()
{
	int nAmount = m_dequeSynWarReport.size();
	for(int i = 0; i < nAmount; i ++)
	{
		char* pszChar = m_dequeSynWarReport[i];
		delete[] pszChar;
	}
	m_dequeSynWarReport.clear();
}
void	CHero::AddSynWarReport(char* pszLine)
{
	if(!pszLine)
		return;
	if(strlen(pszLine) >= 512)
		return;
	char* pszTemp = new char[512];
	strcpy(pszTemp, pszLine);
	m_dequeSynWarReport.push_back(pszTemp);
	m_dwTimeSynWarReportLastFlash = ::TimeGet();
}
void	CHero::ShowSynWarReport()
{
	const DWORD dwDelay = 60 * 1000;
	if(::TimeGet() - m_dwTimeSynWarReportLastFlash > dwDelay)
		return;
	CMyPos posShow = {_SCR_WIDTH-300, 5};
	CMySize sizeFont;
	CMyBitmap::GetFontSize(sizeFont);
	int nAmount = this->GetSynWarReportAmount();
	for(int i = 0; i < nAmount; i ++)
	{
		char* pszLine = this->GetSynWarReportLine(i);
		if(pszLine)
		{
			posShow.y += sizeFont.iHeight +5;
			CMyBitmap::ShowString(posShow.x, posShow.y, _COLOR_YELLOW, pszLine);
		}
	}
}
void	CHero::QuerySynMemberList(int nIndex)
{
	CMsgName msg;
	if(msg.Create(NAMEACT_MEMBERLIST, NULL, nIndex == 0 ? -1 : m_nSynListIndex))
		msg.Send();
}
int CHero::GetSynMemberAmount()
{
	return m_setSyndicateMember.size();
}
SynMemberInfo* CHero::GetSynMemberByIndex(int nIndex)
{
	int nAmount = m_setSyndicateMember.size();
	if(nIndex < 0 || nIndex >= nAmount)
		return NULL;
	 return m_setSyndicateMember[nIndex];
}
void CHero::ClearSynMember()
{
	int nAmount = m_setSyndicateMember.size();
	for(int i = 0; i < nAmount; i ++)
	{
		SynMemberInfo* pInfo = m_setSyndicateMember[i];
		SAFE_DELETE(pInfo);
	}
	m_setSyndicateMember.clear();
}
void CHero::AddSynMember(char* pszMember)
{
	if(!pszMember)
		return;
	char szTemp[256];
	SynMemberInfo* pInfo = new SynMemberInfo;
	MYASSERT(pInfo);
	sscanf(pszMember, "%s %d %d", szTemp, &pInfo->ucRank , &pInfo->bOnLine);
	if(strlen(szTemp) < _MAX_NAMESIZE)
		strcpy(pInfo->szName, szTemp);
	else
		strcpy(pInfo->szName, "overflow");
	strcpy(pInfo->szRank, "...");
	strcpy(pInfo->szProffer, "...");

	m_setSyndicateMember.push_back(pInfo);
}
void CHero::UniteSubSyn(OBJID idSource, OBJID idTarget)
{
	if(g_objHero.GetSydicateID() == idSource)
	{
		g_objHero.SetSyndicateID(idTarget);
		g_objHero.SetSyndicateRank(RANK_RESERVED);
	}
	int nAmount = g_objPlayerSet.GetPlayerAmount();
	for(int i = 0; i < nAmount; i ++)
	{
		CPlayer* pPlayer = g_objPlayerSet.GetPlayerByIndex(i);
		if(pPlayer && pPlayer->GetSydicateID() == idSource)
		{
			pPlayer->SetSyndicateID(idTarget);
		}
	}
	g_objPlayerSet.UpdateSyndicateName(idTarget);
}
void CHero::UniteSyn(OBJID idSource, OBJID idTarget)
{
}
void CHero::QuerySynMember(char* pszName)
{
	if(!pszName)
		return;
	strcpy(m_objSynMemberInfo.szName, pszName);
	strcpy(m_objSynMemberInfo.szRank, "...");
	strcpy(m_objSynMemberInfo.szProffer, "...");

	CMsgSynMemberInfo msg;
	if(msg.Create(pszName))
		msg.Send();
}
void CHero::TeacherApply(OBJID idTeacher)
{
	CMsgAction msg;
	if(msg.Create(this->GetID(), 0, 0, 0, actionTeacherApply, idTeacher))
		msg.Send();
}
void CHero::AgreeStudentApply(OBJID idStudent)
{
	CMsgAction msg;
	if(msg.Create(this->GetID(), 0, 0, 0, actionAgreeStudentApply, idStudent))
		msg.Send();
}
void CHero::AgreeTeacherApply()
{
	CMsgAction msg;
	if(msg.Create(this->GetID(), 0, 0, 0, actionAgreeTeacherApply, 0))
		msg.Send();
}
void CHero::QueryStudentInfo(OBJID idStudent)
{
	CMsgFuse msg;
	if(msg.Create(_MSG1028_STUDENTINFO, idStudent))
		msg.Send();
}
void CHero::DismissStudent(OBJID idStudent)
{
	CMsgAction msg;
	if(msg.Create(this->GetID(), 0, 0, 0, actionDismissStudent, idStudent))
		msg.Send();
}
void CHero::GetStudentInfo1(StudentInfo& info)	{ info = m_infoStudent1; }
void CHero::GetStudentInfo2(StudentInfo& info)	{ info = m_infoStudent2; }
void CHero::GetStudentInfo3(StudentInfo& info)	{ info = m_infoStudent3; }
void CHero::GetStudentInfo4(StudentInfo& info)	{ info = m_infoStudent4; }
void CHero::GetStudentInfo5(StudentInfo& info)	{ info = m_infoStudent5; }
void CHero::GetStudentInfo6(StudentInfo& info)	{ info = m_infoStudent6; }
void CHero::ResetStudentInfo()
{
	memset(&m_infoStudent1, 0, sizeof(StudentInfo));
	memset(&m_infoStudent2, 0, sizeof(StudentInfo));
	memset(&m_infoStudent3, 0, sizeof(StudentInfo));
	memset(&m_infoStudent4, 0, sizeof(StudentInfo));
	memset(&m_infoStudent5, 0, sizeof(StudentInfo));
	memset(&m_infoStudent6, 0, sizeof(StudentInfo));
	strcpy(m_infoStudent1.szName, "");
	strcpy(m_infoStudent2.szName, "");
	strcpy(m_infoStudent3.szName, "");
	strcpy(m_infoStudent4.szName, "");
	strcpy(m_infoStudent1.szName, "");
	strcpy(m_infoStudent5.szName, "");
	strcpy(m_infoStudent6.szName, "");
	strcpy(m_szTeacherName, "");
	m_idTeacher = ID_NONE;
}
void CHero::SetStudentInfo(StudentInfo info)
{
	StudentInfo* pInfo = NULL;
	if(m_infoStudent1.idStudent == info.idStudent)
		pInfo = &m_infoStudent1;
	else if(m_infoStudent2.idStudent == info.idStudent)
		pInfo = &m_infoStudent2;
	else if(m_infoStudent3.idStudent == info.idStudent)
		pInfo = &m_infoStudent3;
	else if(m_infoStudent4.idStudent == info.idStudent)
		pInfo = &m_infoStudent4;
	else if(m_infoStudent5.idStudent == info.idStudent)
		pInfo = &m_infoStudent5;
	else if(m_infoStudent6.idStudent == info.idStudent)
		pInfo = &m_infoStudent6;
	if(pInfo)
		*pInfo = info;
}
void CHero::GetStudentInfo(StudentInfo& info)
{
	StudentInfo* pInfo = NULL;
	if(m_infoStudent1.idStudent == info.idStudent)
		pInfo = &m_infoStudent1;
	else if(m_infoStudent2.idStudent == info.idStudent)
		pInfo = &m_infoStudent2;
	else if(m_infoStudent3.idStudent == info.idStudent)
		pInfo = &m_infoStudent3;
	else if(m_infoStudent4.idStudent == info.idStudent)
		pInfo = &m_infoStudent4;
	else if(m_infoStudent5.idStudent == info.idStudent)
		pInfo = &m_infoStudent5;
	else if(m_infoStudent6.idStudent == info.idStudent)
		pInfo = &m_infoStudent6;
	if(pInfo)
		info = *pInfo;
}
