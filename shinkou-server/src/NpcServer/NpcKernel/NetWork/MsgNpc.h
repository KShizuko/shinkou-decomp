#if !defined(AFX_MSGNPC_H__B662BA21_4E11_41B2_B997_CE05804C93CF__INCLUDED_)
#define AFX_MSGNPC_H__B662BA21_4E11_41B2_B997_CE05804C93CF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

enum { 
		MSGNPC_DELNPC = 1,
};

class CMsgNpc   : public CNetMsg  
{
public:
	CMsgNpc();
	virtual ~CMsgNpc();
	BOOL	Create	(OBJID id, int nAction, int nType = 0, DWORD dwData = 0);

public:	
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(CGameSocket* pSocket);

protected:
	typedef struct {
		MSGHEAD_DEFINE

		OBJID id;
		unsigned short usAction;
		unsigned short usType;
		union{
			DWORD		   dwData;
			struct{
				unsigned short usCellX;
				unsigned short usCellY;
			};
		};
	}MSG_Info;

	MSG_Info*	m_pInfo;

};

#endif
