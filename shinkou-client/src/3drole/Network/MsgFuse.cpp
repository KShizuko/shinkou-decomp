#include "AllMsg.h"
#include "Hero.h"

CMsgFuse::CMsgFuse()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgFuse::~CMsgFuse()
{

}

BOOL CMsgFuse::Create(char* pMsgBuf, DWORD dwSize)
{
	if(!pMsgBuf)
		return false;
	if((unsigned short)dwSize != GetSize(pMsgBuf, dwSize))
		return false;
	if(_MSG_TYPE1028 != GetType(pMsgBuf, dwSize))
		return false;

	memcpy(this->m_bufMsg, pMsgBuf, dwSize);
	return true;
}

BOOL CMsgFuse::Create(int nAction, OBJID idStudent)
{
	this->Init();

	m_pInfo->unMsgType	=_MSG_TYPE1028;
	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->idStudent	=idStudent;
	m_pInfo->ucAction	=nAction;
	return true;
}

void CMsgFuse::Process(void* pInfo)
{
	switch(m_pInfo->ucAction)
	{
	case _MSG1028_STUDENTINFO:
		{
			StudentInfo info;
			info.idStudent = m_pInfo->idStudent;
			g_objHero.GetStudentInfo(info);
			info.dwOnline	= m_pInfo->ucOnline;
			info.dwBody	= m_pInfo->dwLookFace/10000%1000;
			info.dwFace	= m_pInfo->dwLookFace%1000;
			info.dwLevel	= m_pInfo->ucLevel;
			strcpy(info.szSyndicate, m_pInfo->szSyndicate);
			strcpy(info.szMate, m_pInfo->szMate);
			info.ucMercenaryLevel	= m_pInfo->ucMercenaryLevel;
			info.ucNobility	= m_pInfo->ucNobility;
			info.usMercenaryExp	= m_pInfo->usMercenaryExp;
			info.ucOther	= m_pInfo->ucOther;
			g_objHero.SetStudentInfo(info);
			::PostCmd(CMD_NORMAL + 100);
		}
		break;
	case _MSG1028_ONLINE:
		{
			StudentInfo info;
			info.idStudent = m_pInfo->idStudent;
			g_objHero.GetStudentInfo(info);
			info.dwOnline = 1;
			g_objHero.SetStudentInfo(info);
			::PostCmd(CMD_NORMAL + 101);
		}
		break;
	case _MSG1028_OFFLINE:
		{
			StudentInfo info;
			info.idStudent = m_pInfo->idStudent;
			g_objHero.GetStudentInfo(info);
			info.dwOnline = 0;
			g_objHero.SetStudentInfo(info);
			::PostCmd(CMD_NORMAL + 101);
		}
		break;
	default:
		break;
	}
}
