#if !defined(AFX_MSGUSERINFO_H__DFC94B21_4F65_11D5_A212_886A37D66DA1__INCLUDED_)
#define AFX_MSGUSERINFO_H__DFC94B21_4F65_11D5_A212_886A37D66DA1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

struct UserInfoStruct;
class  ISocket;
class CMsgUserInfo : public CNetMsg
{
public:
	CMsgUserInfo();
	virtual ~CMsgUserInfo();

public:	
	BOOL			Create		(CUser* pUser);
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void *pInfo);

protected:
	typedef struct {
		MSGHEAD_DEFINE

		OBJID	id;
		DWORD	dwLookFace;
		USHORT	usHair;
		USHORT	usUnread;
		DWORD	dwMoney;
		LONG	nExp;
		LONG	nDeed;
		DWORD	dwShowSyndicate;
		UCHAR	ucMedalSelect;
		UCHAR	ucHonorTitleSelect;
		USHORT	usMercenaryExp;
		UCHAR	ucMercenaryLevel;
		DWORD	dwQuestSecs;
		USHORT	usQuestText;
		DWORD	dwVirtue;
		USHORT	usForce;
		USHORT	usDexterity;
		USHORT	usHealth;
		USHORT	usSoul;
		USHORT	usAdditionalPoint;
		USHORT	usLife;
		USHORT	usMana;
		SHORT	sPk;
		UCHAR	ucLevel;
		UCHAR	ucProfession;
		UCHAR	ucNobility;
		UCHAR	ucMetempsychosis;
		UCHAR	ucAutoAllot;
		char	szBuf[1];
	}MSG_Info;
	MSG_Info*	m_pInfo;

private:
	CNetStringPacker	m_StrPacker;
};

#endif
