#if !defined(AFX_USERDATA_H__6C3EB549_7325_4A50_82DF_7A99DCD077FD__INCLUDED_)
#define AFX_USERDATA_H__6C3EB549_7325_4A50_82DF_7A99DCD077FD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameObj.h"
#include "windows.h"
#include "GameData.h"

const int		MEDAL_BUFSIZE		= 64+1;
const int		TITLE_BUFSIZE		= 64+1;

enum USERDATA{
	USERDATA_NAME=1,
};

char	szUserTable[];

enum {_NOT_AUTOALLOT = 0, _AUTOALLOT = 1};

struct WantedInfoStruct{
		char	szName[_MAX_NAMESIZE];
		int		nBonuty;
		OBJID	idModifyWanted;
		OBJID	idWanted;
};

struct	UserInfoStruct
{
	OBJID			id;

	NAMESTR			szName;
	NAMESTR			szMate;

	DWORD			dwLookface;
	DWORD			dwHair;
	char			cLength;
	char			cFat;
	DWORD			dwMoney;
	DWORD			dwMoney_saved;
	DWORD			dwCoin_money;
	UCHAR			ucLevel;
	int				nExp;
	USHORT			usForce;
	USHORT			usDexterity;
	USHORT			usHealth;
	USHORT			usSoul;
	USHORT			usSpeed;
	USHORT			usAdditional_point;
	UCHAR			ucAuto_allot;
	USHORT			usLife;
	USHORT			usMana;
	UCHAR			ucProfession;
	SHORT			sPk;
	UCHAR			ucNobility;
	char			setMedal[MEDAL_BUFSIZE];
	DWORD			dwMedal_select;
	char			setTitle[TITLE_BUFSIZE];
	DWORD			dwTitle_select;
	UCHAR			ucMetempsychosis;
	OBJID			idSyndicate;
	OBJID			idRecordmap;
	USHORT			usRecordX;
	USHORT			usRecordY;
	OBJID			idAccount;
	DWORD			dwLast_login;
	DWORD			dwTaskMask;
	OBJID			idHome;
	DWORD			dwLockKey;
	int				nTutorExp;
	UCHAR			ucTutorLevel;
	DWORD			dwMaxlifePercent;

	UCHAR			ucMercenaryRank;
	DWORD			dwMercenaryExp;

	I64				i64Effect;
	DWORD			dwStatus;
	UCHAR			ucPkMode;
	USHORT			usEnergy;
	USHORT			usMaxEnergy;
	DWORD			dwCurrLockKey;

	DWORD			dwMonsterType;
	DWORD			dwMonsterSecs;
	
	struct WantedInfoStruct infoWanted;
	OBJID	idPoliceWanted;
};

class IRecord;
class IDatabase;
class CUserData
{
public:
	CUserData();
	virtual ~CUserData();

#ifdef _DEBUG
	void			SetName			(const char* pszName);
#endif

protected:
	bool	Create					(OBJID idUser, IDatabase* pDb);
	bool	LoadInfo				(void);
	bool	SaveInfo				(void);

public:
	DWORD GetLastLogin();
	void			SetMate			(LPCTSTR szMate, BOOL bUpdate = TRUE);
	char*			GetMate			();

	void			SetLife			(int nLife, BOOL bUpdate = false);
	USHORT			GetLife			()	{return m_Info.usLife;}

	int				GetMana			()	{return m_Info.usMana;}
	void			SetMana			(int nPower, BOOL bUpdate = false);
	
	void			SetExp			(int nExp, BOOL bUpdate = false);
	int				GetExp			()	{return m_Info.nExp;}

	void			SetPk			(int nPk, BOOL bUpdate = TRUE);
	int				GetPk			()	{return m_Info.sPk;}

	void			SetLev			(int nLev, BOOL bUpdate = TRUE);
	int				GetLev			();

	void			SetForce		(int nForce, BOOL bUpdate = TRUE);
	DWORD			GetForce		()  {return m_Info.usForce;}

	void			SetAddPoint		(int nAddPoint, BOOL bUpdate = TRUE);
	int				GetAddPoint		();

	void			SetMedalSelect	(int nData, BOOL fUpdate = TRUE);
	void			SetTitleSelect	(int nData, BOOL fUpdate = TRUE);
	bool			AddMedal		(int nMedal);
	bool			AddTitle		(int nTitle);

	void			SetAutoAllot	(int nAutoAllot, BOOL fUpdate = TRUE);
	int				GetAutoAllot	();

	void			SetMetempsychosis	(int nMetempsychosis, BOOL fUpdate = TRUE);
	int				GetMetempsychosis	();

	void			SetMoney		(int nMoney, BOOL bUpdate = false);
	void			SetMoneySaved	(int nMoney, BOOL bUpdate = false);

	void			SetRecordPos	(OBJID idMap, DWORD dwX, DWORD dwY, BOOL bUpdate = false);
	OBJID			GetRecordMap	()	{return m_Info.idRecordmap;}
	DWORD			GetRecordX		()	{return m_Info.usRecordX;}
	DWORD			GetRecordY		()	{return m_Info.usRecordY;}

	void			SetProfession	(DWORD dwProfession, BOOL bUpdate = TRUE);
	DWORD			GetProfession	()	{return m_Info.ucProfession;}

	void			SetDexterity	(DWORD dwDex, BOOL bUpdate = TRUE);
	DWORD			GetDexterity	()	{return m_Info.usDexterity;}

	void			SetSpeed		(DWORD dwSpeed, BOOL bUpdate = TRUE);
	DWORD			GetSpeed		()	{return m_Info.usSpeed;}

	void			SetHealth		(DWORD dwHealth, BOOL fUpdate = TRUE);
	DWORD			GetHealth		()	{return m_Info.usHealth;}

	void			SetSoul			(DWORD dwSoul, BOOL fUpdate = TRUE);
	DWORD			GetSoul			()	{return m_Info.usSoul;}

	void			SetLookFace		(DWORD dwLookFace, BOOL fUpdate = TRUE);
	DWORD			GetLookFace		()	{return m_Info.dwLookface;}

	void			SetHair			(DWORD dwHair, BOOL fUpdate = TRUE);
	DWORD			GetHair			()	{return m_Info.dwHair;}

	void			SetLastLogin	();

	void			SetTaskMask		(DWORD dwMask);	
	DWORD			GetTaskMask		()	{ return m_Info.dwTaskMask; }

	void			SetHomeID		(OBJID idHome, BOOL bUpdate = TRUE);	
	DWORD			GetHomeID		()	{ return m_Info.idHome; }

	void			SetLockKey		(DWORD dwLockKey, BOOL bUpdate = TRUE);	
	void			SetCurrLockKey	(DWORD dwLockKey, BOOL bUpdate = TRUE)		{ m_Info.dwCurrLockKey = dwLockKey; }
	DWORD			GetRealLockKey	()	{ return m_Info.dwLockKey; }
	DWORD			GetCurrLockKey	()	{ return m_Info.dwCurrLockKey; }
	
	void			SetLength		(int nLength, BOOL bUpdate = TRUE);
	int				GetLength		()	{ return m_Info.cLength; }

	void			SetFat			(int nFat, BOOL bUpdate = TRUE);
	int				GetFat			()	{ return m_Info.cFat; }

	void			SetTutorExp		(int nExp, BOOL bUpdate = TRUE);
	void			SetTutorLevel	(UCHAR ucLevel, BOOL bUpdate = TRUE);

	void			SetMaxLifePercent(DWORD dwPercent, BOOL bUpdate = TRUE);
	DWORD			GetMaxLifePercent()	{ return m_Info.dwMaxlifePercent; }

	void			SetMercenaryRank(UCHAR ucRank, BOOL bUpdate = TRUE);
	void			SetMercenaryExp	(DWORD dwExp, BOOL bUpdate = TRUE);
	
	UserInfoStruct&		GetInfo()	{ return m_Info; }
protected:
	UserInfoStruct		m_Info;
	IRecord*			m_pRes;

	friend class CUser;
};

#endif
