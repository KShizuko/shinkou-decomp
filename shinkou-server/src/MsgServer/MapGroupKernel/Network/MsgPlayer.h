#if !defined(AFX_MSGPLAYER_H__298DE32A_21B9_41E0_8728_9F0E43701D98__INCLUDED_)
#define AFX_MSGPLAYER_H__298DE32A_21B9_41E0_8728_9F0E43701D98__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"
#include "AiNpc.h"

const DWORD	MASK_SYNID			= 0x00FFFFFF;
const DWORD	MASK_RANK_SHIFT		= 24;

class CUser;
class CMsgPlayer : public CNetMsg  
{
public:
	CMsgPlayer();
	virtual ~CMsgPlayer();

public:	
	BOOL			Create		(IRole* pRole);

	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void *pInfo);

protected:
	typedef struct {
		MSGHEAD_DEFINE

		OBJID	id;
		DWORD	dwLookFace;
		union
		{
			DWORD	dwStatus;
			struct
			{
				USHORT usStatuaryLife;
				USHORT usStatuaryFrame;
			};
		};
		DWORD	dwSynID_Rank;
		DWORD	dwArmorType;
		DWORD	dwWeaponRType;
		DWORD	dwWeaponLType;
		union
		{
			DWORD	dwMountType;
			struct
			{
				USHORT usLife;
				USHORT usLevel;
			};
		};
		USHORT	usMantle;
		USHORT	usPosX, usPosY;
		USHORT	usHair;
		UCHAR	ucMedalSelect;
		UCHAR	ucHonorTitleSelect;
		UCHAR	ucDir;
		UCHAR	ucPose;
		UCHAR	ucSprite;
		char	szBuf[1];
	}MSG_Info;
	MSG_Info*	m_pInfo;

private:
	CNetStringPacker	m_StrPacker;

};

#endif
