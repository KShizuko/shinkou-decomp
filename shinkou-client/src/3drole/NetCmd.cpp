#include "NetCmd.h"
#include "MsgTaskDialog.h"
void CNetCmd::SendCmd(int nIndex, const char* fmt, ...)
{
	if(fmt)
	{
		char szMsg[1024];
		vsprintf( szMsg, fmt, (char*) ((&fmt)+1) );
		CMsgTaskDialog msg;
		if(msg.Create(0, szMsg, nIndex, MSGDIALOG_TASKID))
			msg.Send();
	}
}
BOOL CNetCmd::SynDemise(const char* pszName)
{
	if(!pszName)
		return false;
	CNetCmd::SendCmd(_ID_SYN_DEMISE, "%s", pszName);
	return true;
}
BOOL CNetCmd::SynUnAppoint(const char* pszName)
{
	if(!pszName)
		return false;
	CNetCmd::SendCmd(_ID_SYN_UNAPPOINT, "%s", pszName);
	return true;
}
BOOL CNetCmd::SynCreateSubsyn(OBJID idSubLeader, const char* pszSynName)
{
	if(!pszSynName)
		return false;
	CNetCmd::SendCmd(_ID_SYN_CREATE_SUBSYN, "%d %s", idSubLeader, pszSynName);
	return true;
}
BOOL CNetCmd::SynAntagonize(const char* pszSynName)
{
	if(!pszSynName)
		return false;
	CNetCmd::SendCmd(_ID_SYN_ANTAGONIZE, "%s", pszSynName);
	return true;
}
BOOL CNetCmd::SynUnAntagonize(const char* pszSynName)
{
	if(!pszSynName)
		return false;
	CNetCmd::SendCmd(_ID_SYN_UNANTAGONIZE, "%s", pszSynName);
	return true;
}
BOOL CNetCmd::SynAlly(const char* pszSynName)
{
	if(!pszSynName)
		return false;
	CNetCmd::SendCmd(_ID_SYN_ALLY, "%s", pszSynName);
	return true;
}
BOOL CNetCmd::SynUnAlly(const char* pszSynName)
{
	if(!pszSynName)
		return false;
	CNetCmd::SendCmd(_ID_SYN_UNALLY, "%s", pszSynName);
	return true;
}
BOOL CNetCmd::SynFireMember(const char* pszMemberName)
{
	if(!pszMemberName)
		return false;
	CNetCmd::SendCmd(_ID_SYN_FIRE_MEMBER, "%s", pszMemberName);
	return true;
}
BOOL CNetCmd::SynBuyEmblem(DWORD dwIndex)
{
	dwIndex = dwIndex + 1;
	CNetCmd::SendCmd(_ID_SYN_BUY_EMBLEM, "%u", dwIndex);
	return true;
}
BOOL CNetCmd::SynAppoint(DWORD dwRank, const char* pszName)
{
	CNetCmd::SendCmd(_ID_SYN_APPOINT, "%u %s", dwRank, pszName);
	return true;
}
BOOL CNetCmd::Syn14(const char* pszName)
{
	if(!pszName)
		return false;
	CNetCmd::SendCmd(_ID_SYN_14, "%s", pszName);
	return true;
}
BOOL CNetCmd::Syn15()
{
	CNetCmd::SendCmd(_ID_SYN_15, "");
	return true;
}
BOOL CNetCmd::Cmd100(DWORD dwData0, DWORD dwData1)
{
	CNetCmd::SendCmd(_ID_CMD_100, "%u %u", dwData0, dwData1);
	return true;
}
BOOL CNetCmd::Cmd101(DWORD dwData0, DWORD dwData1)
{
	CNetCmd::SendCmd(_ID_CMD_101, "%u %u", dwData0, dwData1);
	return true;
}
