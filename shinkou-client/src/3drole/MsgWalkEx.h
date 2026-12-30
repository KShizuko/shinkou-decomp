#if !defined(AFX_MSGWALKEX_H__72591628_31A5_40C1_9872_A9D57D0A0768__INCLUDED_)
#define AFX_MSGWALKEX_H__72591628_31A5_40C1_9872_A9D57D0A0768__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsgWalkEx  : public CNetMsg   
{
public:
	CMsgWalkEx();
	virtual ~CMsgWalkEx();
public:	
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void *pInfo);
	
protected:
	typedef struct 
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		
		OBJID		idUser;
		USHORT		usPosX;
		USHORT		usPosY;
		UCHAR		ucDir;
		UCHAR		ucMode;
	}MSG_Info;
	
	MSG_Info*	m_pInfo;
};

#endif
