#ifndef		MSGPACKAGE_H
#define		MSGPACKAGE_H

#include "NetMsg.h"

enum{
		MSGPACKAGE_QUERYLIST			= 0,
		MSGPACKAGE_CHECKIN				= 1,
		MSGPACKAGE_CHECKOUT				= 2,
};

enum{
		MSGPACKAGE_TYPE_NONE			= 0,
		MSGPACKAGE_TYPE_STORAGE			= 10,
		MSGPACKAGE_TYPE_TRUNK			= 20,
		MSGPACKAGE_TYPE_CHEST			= 30,
};

#pragma pack(push, 1)
typedef struct
{
	OBJID		idItem;
	OBJID		idItemType;
	USHORT		usAmount;
	UCHAR		ucIdent;
	UCHAR		ucGem1;
	UCHAR		ucGem2;
	UCHAR		ucMagic1;
	UCHAR		ucMagic2;
	UCHAR		ucMagic3;
	UCHAR		ucUnread;
}MsgPackageItemInfo;
#pragma pack(pop)

class CMsgPackage : public CNetMsg
{
public:
	CMsgPackage();
	virtual ~CMsgPackage();

public:
	BOOL			Create(int nAction, OBJID id, const MsgPackageItemInfo* buf, int nSize, UCHAR ucType);
	BOOL			Create(int nAction, OBJID id, OBJID idItem, UCHAR ucType);
public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(CGameSocket* pSocket);

private:
	typedef struct
	{
		MSGHEAD_DEFINE

		OBJID		id;
		UCHAR		ucAction;
		UCHAR		ucType;
		union {
			OBJID		idItem;
			USHORT		usSize;
		};
		DWORD		dwUnread;
	}MSG_Info;
	
	MSG_Info*	m_pInfo;
};

#endif
