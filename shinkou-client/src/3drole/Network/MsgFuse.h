#if !defined(AFX_MSGFUSE_H__INCLUDED_)
#define AFX_MSGFUSE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

enum {
		_MSG1028_STUDENTINFO	=103,
		_MSG1028_ONLINE			=104,
		_MSG1028_OFFLINE		=105,
};

class CMsgFuse : public CNetMsg
{
public:
	CMsgFuse();
	virtual ~CMsgFuse();

	BOOL	Create		(int nAction, OBJID idStudent);

public:
	BOOL	Create		(char* pMsgBuf, DWORD dwSize);
	void	Process		(void* pInfo);

protected:
	typedef struct {
		USHORT	unMsgSize;
		USHORT	unMsgType;

		OBJID	idStudent;
		DWORD	dwLookFace;
		UCHAR	ucNobility;
		USHORT	usMercenaryExp;
		UCHAR	ucMercenaryLevel;
		UCHAR	ucOther;
		UCHAR	ucAction;
		UCHAR	ucOnline;
		UCHAR	ucLevel;
		char	szMate[_MAX_NAMESIZE];
		char	szSyndicate[_MAX_NAMESIZE];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
