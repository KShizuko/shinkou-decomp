#if !defined(AFX_MSGTRADE_H__F3900087_7C9F_4D0D_906A_954C587558BD__INCLUDED_)
#define AFX_MSGTRADE_H__F3900087_7C9F_4D0D_906A_954C587558BD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _TRADE_APPLY			= 1;
const unsigned short _TRADE_QUIT			= 2;
const unsigned short _TRADE_OPEN			= 3;
const unsigned short _TRADE_SUCCESS			= 4;
const unsigned short _TRADE_FALSE			= 5;
const unsigned short _TRADE_ADDITEM			= 6;
const unsigned short _TRADE_ADDMONEY		= 7;
const unsigned short _TRADE_MONEYALL		= 8;
const unsigned short _TRADE_SELFMONEYALL	= 9;
const unsigned short _TRADE_OK				= 10;
const unsigned short _TRADE_ADDITEMFAIL		= 11;

class CMsgTrade : public CNetMsg   
{
public:
	CMsgTrade();
	virtual ~CMsgTrade();

public:
	BOOL	Create		(unsigned short usAction, OBJID id);

	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(CGameSocket* pSocket);

private:
	typedef struct 
	{
		MSGHEAD_DEFINE

		union{
			OBJID			id;
			DWORD			nData;
		};
		unsigned short	usAction;
	}MSG_Info;
	
	MSG_Info* m_pInfo;
};

#endif
