#if !defined(MSG_WALKEX_HEAD)
#define MSG_WALKEX_HEAD

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsgWalkEx : public CNetMsg  
{
public:
	CMsgWalkEx();
	virtual ~CMsgWalkEx();

public:	
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void *pInfo);

protected:
	typedef struct {
		MSGHEAD_DEFINE

		OBJID		idUser;
		USHORT		usPosX;
		USHORT		usPosY;
		UCHAR		ucDir;
		UCHAR		ucMode;
	}MSG_Info;

	MSG_Info*	m_pInfo;

};

#endif
