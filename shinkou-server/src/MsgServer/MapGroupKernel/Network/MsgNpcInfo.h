#if !defined(AFX_MSGNPCINFO_H__50F4AAD1_342A_4D6C_A161_24073935FC20__INCLUDED_)
#define AFX_MSGNPCINFO_H__50F4AAD1_342A_4D6C_A161_24073935FC20__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "Npc.h"
#include "NetStringPacker.h"

class CNpc;
class CMsgNpcInfo  : public CNetMsg
{
public:
	CMsgNpcInfo();
	virtual ~CMsgNpcInfo();

	BOOL	Create	(CNpc* pNpc);
	BOOL	Create(OBJID id, int nType, int nSort, int nLookType, int nCellX, int nCellY, const char* pszName=NULL);
public:	
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(CGameSocket* pSocket);

protected:
	typedef struct {
		MSGHEAD_DEFINE

		OBJID		id;
		unsigned	short usCellX;
		unsigned	short usCellY;
		USHORT		usLook;
		USHORT		usType;
		USHORT		usSort;
		char		szBuf[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;

private:
	CNetStringPacker	m_StrPacker;
};

#endif
