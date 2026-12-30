#if !defined(AFX_USER_H__BF5C20F1_5DBE_4E65_9099_989AE9216CE7__INCLUDED_1)
#define AFX_USER_H__BF5C20F1_5DBE_4E65_9099_989AE9216CE7__INCLUDED_1

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "GameBlock.h"
#include "UserData.h"
#include "Friend.h"
#include "Tutor.h"
#include "Item.h"
#include "Timeout.h"
#include "SquareDeal.h"
#include "gamemap.h"
#include "battleSystem.h"
#include "UserWeaponSkill.h"
#include "Myheap.h"
#include "T_SingleObjSet2.h"
#include "T_SingleMap2.h"
#include "team.h"
#include "magic.h"
#include "math.h"
#include "Package.h"
#include "SynAttr.h"
#include "protocol.h"
#include "booth.h"
#include "autolink.h"
#include "Enemy.h"
#include "AutoPtr.h"
#include "UserPackage.h"
#include "Role.h"

#include <vector>
#include <deque>
using namespace std;

#include "UserTable.h"
#include "define.h"

const int	_MAX_USERFRIENDSIZE				= 50;
const int	_MAX_TUTORSIZE					= 15;
const int	_MAX_MONEYLIMIT					= 1000000000;
const int	USER_PACKAGE_SIZE				= 20;
const int	USERDROPITEM_RANGE				= 5;
const int	USERDROPITEM_RANGE2				= 9;
const int	JUMP_ALT						= 200;
const int	FLY_ALT							= 100;
const int	PERCENT_DECDUR					= 5;
const int	CRIME_KEEP_SECS					= 30;
const int   SELF_DEFENCE_SECS               = 20;
const int	SYNCRIME_KEEP_SECS				= 30;
const int	MAX_MENUTASKSIZE				= 20;

const int	PKVALUE_HALFKILL				= 2;
const int	PKVALUE_ONEKILL					= 100;
const int	PKVALUE_YELLOWNAME				= 71;
const int	PKVALUE_REDNAME					= 141;
const int	PKVALUE_BLACKNAME				= 371;

const int	CHANCE_MAKEHOLE					= 300;

const int	TORNADO_KILLMONSTER_INCTIME			= 1000;
const int	TORNADO_KILLMONSTER_TIMELIMIT		= 120*1000;

const int	MASK_CHANGELOOK					= 10000000;
const int	MAX_SIZEADD						= 2;

const int	CHGMAP_LOCK_SECS				= 10;
const int	SYNWAR_NOMONEY_DAMAGETIMES		= 10;
const int	PICK_MORE_MONEY					= 1000;
const int	SYNCHRO_SECS					= 5;

const int	UNIDENT_SALE_FEE				= 1;

const int	MAX_USER_XP						= 100;
const int	ADD_XP_SECS						= 30;
const int	ADD_XP_VALUE					= 15;
const int	MAX_XPFULL_SECS					= 60;

const int	ADJUST_EXPFORMAT_LEVEL			= 70;

const int	ADDSTUDENT_TUTOREXP				= 0;
const int	DELSTUDENT_TUTOREXP				= 0;
const int	STUDENT_LIMIT					= 4;
const int	LEAVETUTOR_LEVEL				= 10;
const int	_MIN_GIVEEXP_LEV				= 30;
const int	TUTOREXP_PERCENT				= 40;
const int	TUTOREXP2_PERCENT				= 10;
const int	GETEXP_PER_TUTOREXP0			= 500;
const int	GETEXP_PER_TUTOREXP1			= 700;
const int	GETEXP_PER_TUTOREXP2			= 1000;

const int	SYNREPUTE_SECS					= 6*60;
const int	SYNREPUTE_VAL_PEREACH			= 10;		    
const int	SYNREPUTE_VAL_PROFFER			= 1;

#define		SYNMEM_TIMEONLINE_INTERVAL		15*60
#define		SYNMEM_TIMEONLINE_INCREPUTE		10

const int	PROFFER_BEKILL					= 100;
const int	SYNREPUTE_BEKILL				= 100;

const int	NEWBIE_LEVEL					= 40;
const int	_MIN_TUTOR_LEVEL				= 50;
enum { FLYMAP_ERROR=-1, FLYMAP_NORMAL, FLYMAP_MAPGROUP };
enum { ATTACK_TIME=false, BEATTACK_TIME=true, BY_WEAPON=false, BY_MAGIC=true };

enum {SEX_NONE = 0, SEX_MAN, SEX_WOMAN, SEX_ASEXUAL, SEX_ALL};

const unsigned char SEX_REQ_MAN			=	0x01;
const unsigned char SEX_REQ_WOMAN		=	0x02;
const unsigned char SEX_REQ_EUNUCH		=	0x04;

const int	MASTER_USERLEV				= 120;
const int	MAX_USERLEV					= 130;

typedef	IGameObjSet<CUserWeaponSkill>		IUserWeaponSkillSet;
typedef	CGameObjSet<CUserWeaponSkill>		CUserWeaponSkillSet;

enum 
{	
		RACE_NONE	= 0,
		RACE_HUMAN	= 1,
		RACE_SPRITE = 2,
		RACE_DARKSPRITE = 3,
};

enum {	PROFSORT_MAGICIAN	=1, 
		PROFSORT_SOLDIER	=2, 
		PROFSORT_ARCHER		=3, 

		PROFSORT_WIZARD		=4, 
		PROFSORT_DAOIST		=10, 
		PROFSORT_DAOISTGOLD	=11, 
		PROFSORT_DAOISTWOOD	=12, 
		PROFSORT_DAOISTWATER=13, 
		PROFSORT_DAOISTFIRE	=14, 
		PROFSORT_DAOISTEARTH=15, 
		};

class IUserStorage
{
public:
	virtual bool	SendStorageInfo(OBJID idNpc, int nPosition = ITEMPOSITION_STORAGE)						PURE_VIRTUAL_FUNCTION_0
	virtual bool	CheckIn(OBJID idNpc, CItem* pItem, bool bUpdate, int nPosition = ITEMPOSITION_STORAGE)	PURE_VIRTUAL_FUNCTION_0
	virtual CItem*	CheckOut(OBJID idNpc, OBJID idItem, bool bUpdate, int nPosition = ITEMPOSITION_STORAGE)	PURE_VIRTUAL_FUNCTION_0
	virtual int 	GetStorageCount()																		PURE_VIRTUAL_FUNCTION_0
	virtual int 	GetWeight(OBJID idItem)																	PURE_VIRTUAL_FUNCTION_0
	virtual OBJID	GetItemType(OBJID idItem)																PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetAmountLimit(OBJID idItem)															PURE_VIRTUAL_FUNCTION_0
};

const int	MASTER_WEAPONSKILLLEVEL	= 12;
const int	MAX_WEAPONSKILLLEVEL	= 20;
const int	nWeaponSkillLeveUpNeedExp[20] = {
				0,
				1200,
				68000,
				250000,
				640000,
				1600000,
				4000000,
				10000000,
				22000000,
				40000000,
				90000000,
				190000000/2,
				285000000/2,
				427500000/2,
				641250000/2,
				961875000/2,
				1442812500/2,
				2164218750/2,
				3246328125/2,
				4200000000/2
};

enum INFO_ID{
		INFO_NONE=0,
		INFO_ITEM,
		INFO_FRIEND,
		INFO_ENEMY,
		INFO_WEAPONSKILL,
		INFO_MAGIC,
		INFO_SYNATTR,
		INFO_STATUS,
		INFO_TEAM,
};

enum REMOTE_CALL{
		REMOTE_CALL_DROP_LEADER,
		REMOTE_CALL_LEAVE_SYN,
		REMOTE_CALL_TEAM_CLOSE_MONEY,
		REMOTE_CALL_TEAM_CLOSE_ITEM,
		REMOTE_CALL_TEAM_CLOSE_GEM_ACCESS,
		REMOTE_CALL_TEAM_HUNTKILL,
};

class	IChangeTeam
{
public:
	virtual bool AddTeamMember(OBJID idUser)				PURE_VIRTUAL_FUNCTION_0
	virtual bool DelTeamMember(OBJID idUser)				PURE_VIRTUAL_FUNCTION_0
	virtual bool DelTeam()									PURE_VIRTUAL_FUNCTION_0
	virtual bool SendInfo(SOCKET_ID idSocket, OBJID idAgent)				PURE_VIRTUAL_FUNCTION_0
};

class CNetMsg;
class CPackage;
class CTransformation;
class CTaskDetail;
class CUser : public CGameObj, public CRole, IUserStorage, IChangeTeam
{
protected:
	CUser();
	virtual ~CUser();
public:
	static		CUser*		CreateNew	()				{ return new CUser; }
	void		ReleaseByOwner			()				{ delete this; }
	void		OnTimer					(time_t tCurr);
	static		CUser*	CreateNewUser	(PROCESS_ID idProcess, SOCKET_ID idSocket, UserInfoStruct* pInfo);
	bool		Create				(PROCESS_ID idProcess, SOCKET_ID idSocket, OBJID idUser);
	bool		Init					();

	virtual		bool		FindAroundObj	(OBJID idObjType, OBJID idObj, void** pp)		{ return GetMap()->QueryObj(GetPosX(), GetPosY(), idObjType, idObj, pp); }
	virtual		IRole*		FindAroundRole	(OBJID id)		{ return GetMap()->QueryRole(GetPosX(), GetPosY(), id); }
	virtual		CUser*		FindAroundUser	(OBJID id);
protected:
	virtual		bool		QueryRole		(void** ppv)	{ return *ppv=(IRole*)this,true; }
	virtual		bool		QueryObj		(OBJID idObjType, void** ppv)			{ if(idObjType == OBJ_USER) return *ppv=this,true; return *ppv=NULL,false; }
	virtual		CUser*		QueryOwnerUser	()				{ return this; }
public:
	virtual		IMapThing*	QueryMapThing	()				{ return (IMapThing*)this; }
	IRole*					QueryRole		()				{ return (IRole*)this; }
	IChangeTeam*			QueryChangeTeam	()				{ return (IChangeTeam*)this; }
protected:
	virtual		IUserWeaponSkillSet*	QueryWeapenSkill()	{ return m_pUserWeaponSkillSet; }

public:
	virtual		int			GetObjType		()			{ return CGameObj::GetObjType(); }

	virtual		void		SendShow		(IRole* pRole);

public:
	virtual OBJID	GetID			()				{ return m_data.m_Info.id; }
	virtual LPCTSTR	GetName			()				{ return m_data.m_Info.szName; }
	virtual LPCTSTR	GetMate			()				{ return m_data.m_Info.szMate; }
	virtual int		GetSex			()				{ if(m_data.GetLookFace()%2 == 0) return SEX_WOMAN; return SEX_MAN; }
	virtual DWORD	GetLookFace		();
	virtual DWORD 	GetHair()						{ return m_data.m_Info.dwHair; }
	virtual char	GetLength		()				{ return m_data.m_Info.cLength; }
	virtual char	GetFat			()				{ return m_data.m_Info.cFat; }
	virtual int		GetPosX			()				{return m_nPosX;}
	virtual int		GetPosY			()				{return m_nPosY;}
	virtual int 	GetDir			();
	virtual void	SetDir			(int nDir)		{ m_nDir = nDir%8; }
	virtual int		GetPose			();
	virtual void	SetPose			(int nPose)		{ m_nPose = nPose; }
	virtual void	SetEmotion		(int nEmotion)	{ m_nEmotin = nEmotion; }
	virtual DWORD	GetMoney		()				{ return m_data.m_Info.dwMoney; }
	virtual DWORD	GetMoneySaved	()				{ return m_data.m_Info.dwMoney_saved; }

	virtual OBJID	GetMateID		();

	void	SetLife(int nLife, BOOL bUpdate=false);
	virtual DWORD	GetLife				();
	virtual DWORD	GetMaxLife			();
	virtual DWORD	GetMana				()			{ return m_data.GetMana(); }
	virtual DWORD	GetMaxMana			();

	virtual DWORD	GetMinAtk			();
	virtual DWORD	GetMaxAtk			();
	virtual DWORD	GetMgcMinAtk		();
	virtual DWORD	GetMgcMaxAtk		();
	virtual DWORD	GetAttack			();
	virtual DWORD	GetMagicAttack		();
	virtual DWORD	GetAtkHitRate		();

	virtual DWORD	GetDef				();
	virtual DWORD	GetDefence			();
	virtual DWORD	GetDefence2			();

	virtual DWORD	GetDex				();
	virtual DWORD	GetDexterity		();

	virtual DWORD	GetDdg				();
	virtual DWORD	GetDodge			();

	virtual DWORD	GetMagicDef			();

	virtual DWORD	GetInterAtkRate		();
	virtual DWORD	GetIntervalAtkRate	();
	virtual int		GetAttackRange		(int nTargetSizeAdd);
	virtual	int		GetSizeAdd			();
	virtual	int		GetLuck				();

	virtual void	AwardBattleExp		(int nExp, bool bGemEffect=true);
	void			AwardBattleExp2		(int nExp, bool bGemEffect, bool bDoubleExp);
	virtual int 	AdjustHitRate		(int nHitRate);
	virtual int 	AdjustAttack		(int nAtk);
	virtual int 	AdjustDefence		(int nDef);
	virtual int 	AdjustMagicAtk		(int nAtk);
	virtual int 	AdjustMagicDef		(int nDef);
	virtual int 	AdjustBowDefence	(int nDef);
	virtual int 	AdjustWeaponDamage	(int nDamage);
	virtual int 	AdjustMagicDamage	(int nDamage);
	virtual void	SetFightPause		(int nInterval)			{ m_nFightPause = nInterval; }

	virtual int		GetDistance			(IMapThing* pTarget)	{ return __max(abs(GetPosX() - pTarget->GetPosX()), abs(GetPosY() - pTarget->GetPosY())); }
	virtual int		GetDistance			(int x, int y)			{ return __max(abs(GetPosX() - x), abs(GetPosY() - y)); }

	virtual int 	GetExp				()						{ return m_data.m_Info.nExp; }
	virtual void	SetStatus			(int nStatus, bool bSynchro=true);
	virtual void	ClsStatus			(int nStatus, bool bSynchro=true);
	virtual DWORD	GetStatus			()						{ return m_data.m_Info.dwStatus; }
	virtual void	ClearAllStatus		();
	virtual I64 	GetEffect			();

	virtual DWORD	GetLev				();
	virtual void	IncLev				(int nLev);
	virtual void	AllotPoint			();

	virtual void	ClrAttackTarget		()						{ SetAttackTarget(NULL); QueryMagic()->BreakAutoAttack(); }
	virtual bool	SetAttackTarget		(IRole* pTarget);
	virtual OBJID	GetAttackTargetID	()						{ if (m_pBattleSystem) return m_pBattleSystem->GetTargetID(); return ID_NONE; }
	virtual bool	AutoSkillAttack		(IRole* pTarget)		{ return QueryMagic()->AutoAttackTarget(pTarget); }
	virtual bool	AdditionMagic(int nLifeLost, int nDamage)				{ return false; }
	virtual int		Attack				(IRole* pTarget);
	virtual bool	BeAttack			(bool bMagic, IRole* pTarget, int nPower, bool bReflectEnable=true);
	virtual bool	MagicAttack			(int nType, OBJID idTarget, int x, int y);
	virtual void	Kill				(IRole* pTarget, DWORD dwDieWay);
	virtual void	BeKill				(IRole* pTarget = NULL);
	virtual bool	BroadcastTeamLife	(bool bMaxLife=false);
	virtual bool	IsAtkable			(IRole* pTarget, bool bSendHint=false);
	virtual bool	IsBeAtkable			();
	virtual void	SendDamageMsg		(OBJID idTarget, int nDamage);
	virtual void	ProcessPk			(CUser* pTargetUser);
	virtual bool	TransferShield		(bool bMagic, IRole* pAtker, int nDamage);

	virtual int		GetHelmetTypeID		()			{ if(m_pHelmet) return m_pHelmet->GetInt(ITEMDATA_TYPE); return ID_NONE; }
	virtual int		GetArmorTypeID		()			{ if(m_pArmor) return m_pArmor->GetInt(ITEMDATA_TYPE);  return ID_NONE;}
	virtual int		GetWeaponRTypeID	()			{ if(m_pWeaponR) return m_pWeaponR->GetInt(ITEMDATA_TYPE); return ID_NONE; }
	virtual int		GetWeaponLTypeID	()			{ if(m_pWeaponL) return m_pWeaponL->GetInt(ITEMDATA_TYPE); return ID_NONE; }
	virtual int		GetNecklaceTypeID	()			{ if(m_pNecklace) return m_pNecklace->GetInt(ITEMDATA_TYPE); return ID_NONE; }
	virtual int		GetRingRTypeID		()			{ if(m_pRingR) return m_pRingR->GetInt(ITEMDATA_TYPE); return ID_NONE; }
	virtual int		GetRingLTypeID		()			{ if(m_pRingL) return m_pRingL->GetInt(ITEMDATA_TYPE); return ID_NONE; }
	virtual int		GetShoesTypeID		()			{ if(m_pShoes) return m_pShoes->GetInt(ITEMDATA_TYPE); return ID_NONE; }
	virtual int		GetMountTypeID		()			{ if(m_pMount) return m_pMount->GetInt(ITEMDATA_TYPE); return ID_NONE; }
	virtual int		GetMantleTypeID		();

	virtual CItem*	GetWeaponR			()			{ return m_pWeaponR; }
	virtual CItem*	GetWeaponL			()			{ return m_pWeaponL; }

	enum { MEDAL_MAX = 9, TITLE_MAX = 7 };
	void	SendMedals		();
	bool	AwardMedal		(int nMedal);
	bool	AwardTitle		(int nTitle);
	virtual char*	GetMedal			()			{ return m_data.m_Info.setMedal; }
	virtual DWORD	GetMedalSelect		()			{ return m_data.m_Info.dwMedal_select; }
	virtual char*	GetTitle			()			{ return m_data.m_Info.setTitle; }
	virtual DWORD	GetMetempsychosis	()			{ return m_data.m_Info.ucMetempsychosis; }

	virtual bool	IsSimpleMagicAtk	();
	virtual int 	GetSimpleMagicHitRate();

	virtual int		GetTutorExp			()			{ return m_data.m_Info.nTutorExp; }
	virtual UCHAR	GetTutorLevel		()			{ return m_data.m_Info.ucTutorLevel; }
	virtual UCHAR	GetMercenaryRank	()			{ return m_data.m_Info.ucMercenaryRank; }
	virtual DWORD	GetMercenaryExp		()			{ return m_data.m_Info.dwMercenaryExp; }
    virtual DWORD   GetAllTutorLevel    ();

	virtual bool	IsAlive				();
	virtual bool	IsTalkEnable		()			{ return true; }
	virtual bool	IsGM				()			{ return (strstr(GetName(), "[GM]") || strstr(GetName(), "[PM]")); }
	virtual bool	IsPM				()			{ return (strstr(GetName(), "[PM]") != NULL); }
	virtual bool	IsMonster			()			{ return false; }
	virtual bool	IsDelThis			()			{ return false; }
	virtual bool	IsVirtuous()					{ return GetPk() < PKVALUE_REDNAME && !QueryStatus(STATUS_CRIME); }
	virtual bool	IsEvil()						{ return GetPk() >= PKVALUE_REDNAME || QueryStatus(STATUS_CRIME); }
	virtual bool	IsBowman			()			{ return m_pWeaponR && m_pWeaponR->IsBowSort(); }
	virtual bool	IsShieldEquip		()			{ return m_pWeaponL && m_pWeaponL->IsShield(); }
	virtual bool	IsWing				()			{ return NULL; }
	virtual bool	IsSendBlockInfo		()			{ return true; }
	virtual bool	IsAutoAllot			(void)		{ return (m_data.m_Info.ucAuto_allot != 0); }
	virtual bool	IsNewbie			()			{ return GetLev() < NEWBIE_LEVEL; }

	virtual bool	SendMsg				(CNetMsg* pMsg);
	virtual void	BroadcastRoomMsg	(CNetMsg* pMsg, bool bSendSelf);
	virtual void	BroadcastRoomMsg	(LPCTSTR szMsg, bool bSendSelf);
	virtual void	BroadcastMapMsg		(CNetMsg* pMsg, bool bSendSelf);
	virtual void	BroadcastMapMsg		(LPCTSTR szMsg, bool bSendSelf);
	virtual bool	SendSysMsg			(const char* fmt, ...);
	virtual bool	SendSysMsg	(int nChannel, const char* fmt, ...);

	virtual DWORD	GetSynID			()				{ return QuerySynAttr()->GetSynID(); }
	virtual DWORD	GetMasterSynID		()				{ if(QuerySynAttr()->GetSynID()==ID_NONE) return ID_NONE; CSyndicate* pSyn = this->GetSyndicate(); return pSyn ? pSyn->GetMasterSynID() : QuerySynAttr()->GetSynID(); }
	virtual DWORD	GetSynRank			()				{ if(QuerySynAttr()->GetSynID()==ID_NONE) return RANK_NONE; return QuerySynAttr()->GetInt(SYNATTRDATA_RANK); }
	virtual DWORD	GetSynRankShow		()				{ if(QuerySynAttr()->GetSynID()==ID_NONE) return RANK_NONE; return QuerySynAttr()->GetSynRankShow(); }

public:

public:

private:

public:
	OBJID		ChkUpEqQuality	(CItem* pItem, bool bSendHint=false);
	OBJID		ChkUpEqLevel	(CItem* pItem, bool bSendHint=false);

	bool		GetUpEpQualityInfo		(CItem* pItem, int& nChance, OBJID& idNewType, bool bSendHint=false);
	bool		GetUpEpLevelInfo		(CItem* pItem, int& nChance, OBJID& idNewType, bool bSendHint=false);

	int			GetChanceUpEpQuality	(int nPosition, bool bSendHint=false);
	int			GetChanceUpEpLevel		(int nPosition, bool bSendHint=false);

	bool		UpEquipmentQuality		(int nPosition);
	bool		UpEquipmentLevel		(int nPosition);
	bool		DownEquipmentLevel		(int nPosition, int nUserLevel);

	void		UpEquipmentQuality		(OBJID idEquipment, OBJID idTreasure);
	void		UpEquipmentLevel		(OBJID idEquipment, OBJID idTreasure);
	void		EmbedGem				(OBJID idItem, OBJID idGem, int nPos);
	void		TakeOutGem				(OBJID idItem, int nPos);

	bool		RecoverEquipmentDur		(int nPos);

	bool		IsAllNonsuchEquip		(void);

public:
	int			GetGemMgcExpEffect	(void);
	int			GetGemWpnExpEffect	(void);
	int			GetGemExpEffect		(void);
	int			GetGemAtkEffect		(void);
	int			GetGemMgcAtkEffect	(void);

	void		SendGemEffect		(void);

public:
	int			GetSpriteFace		()			{ if(m_pSprite) return (m_pSprite->GetSpriteLevel()*5 + m_pSprite->GetSpriteType()); return 0xFF; }

public:
	bool		SetLock(DWORD dwKey);
	bool		OpenLock(DWORD dwKey);
	bool		ClearLock(DWORD dwKey);
	bool		CheckLock(bool bSynchro=true);

public:

	void		SetSynchro				(bool bSynchro)		{ if(bSynchro) m_tSynchro.Clear(); else m_tSynchro.Startup(SYNCHRO_SECS); }
	bool		IsSynchro				()					{ return !(m_tSynchro.IsActive() && !m_tSynchro.TimeOver()); }
	bool		SynPosition			(int nPosX, int nPosY, int nMaxDislocation = 8);
	void		ProcessOnAttack		();
	void		ProcessOnMove		(int nMoveMode);
	void		ProcessAfterMove	();
	void		GetFootPrint	(int& nPosX, int& nPosY);
	bool		KickBack();
	bool		Synchro();
	void		StandTurnon()								{ ASSERT(!m_bStand); m_tStand.Clear(); m_bStand = true; }
	void		StandTurnoff()								{ m_tStand.Clear(); if(m_bStand){ m_bStand = false; }}
	void		StandRestart()								{ StandTurnoff(); m_tStand.Update(); }
protected:
	CTimeOut	m_tSynchro;
	DWORD		m_tFootPrint;
	POINT		m_posFootPrint;
	auto_long	m_bRun;
	CTimeOutMS	m_tStand;
	auto_long	m_bStand;
	CTimeOut	m_tAutoReborn;

public:
	OBJID		GetMapID						();
	OBJID		GetRecordMapID					();
	bool		ChangeMap						();
	int 		FlyMap							(OBJID idMap, int nPosX, int nPosY);
	void		GotoJail						(void);
	virtual bool		SendSelfToBlock			();
	
public:
	SOCKET_ID	GetSocketID			()						{ return m_idSocket; }
	virtual bool	IsAgent			()						{ return false; }
	void		SaveInfo			();
	void		RemoteCall			(REMOTE_CALL0* pInfo);
	OBJID		GetAccountID		()						{ return m_data.m_Info.idAccount; }

public:

public:
	bool		IsMoreLeaveWord()							{ return m_bHaveLeaveWord; }
	void		SetLeaveWord(bool nFlag)					{ m_bHaveLeaveWord = nFlag; }
	bool		AddLeaveWord(LPCTSTR szRecv, LPCTSTR szWords);
protected:
	bool		m_bHaveLeaveWord;

public:
	bool	DoBonus			(void);
	void	SendBonusInfo	(void);

public:
	static int	GetLook(DWORD dwLookFace)					{ return dwLookFace%1000; }
	static int	GetFace(DWORD dwLookFace)					{ return (dwLookFace/10000)%1000; }
	static int	GetTransFormLook(DWORD dwLookFace)			{ return dwLookFace/10000000; }

public:
	IUserStorage*	QueryStorage()							{ return (IUserStorage*)this; }
protected: 
	virtual bool	SendStorageInfo(OBJID idNpc, int nPosition = ITEMPOSITION_STORAGE);
	virtual bool	CheckIn(OBJID idNpc, CItem* pItem, bool bUpdate = true, int nPosition = ITEMPOSITION_STORAGE);
	virtual CItem*	CheckOut(OBJID idNpc, OBJID idItem, bool bUpdate, int nPosition = ITEMPOSITION_STORAGE);
	virtual int 	GetStorageCount()						{ IF_OK(m_pStorage) return m_pStorage->GetAmount(); return 1234567890; }
	virtual int		GetWeight(OBJID idItem)					{ IF_OK(m_pStorage) return m_pStorage->GetWeight(idItem); return ERROR_WEIGHT; }
	virtual OBJID	GetItemType(OBJID idItem)				{ IF_OK(m_pStorage) return m_pStorage->GetItemTypeByID(idItem); return ID_NONE; }
	virtual DWORD	GetAmountLimit(OBJID idItem)			{ IF_OK(m_pStorage) return m_pStorage->GetItemAmountLimitByID(idItem); return 0; }

protected:
	CPackage*		m_pStorage;
public:
public:
	int			GetAddPoint			();

	int			GetAutoAllot		()					{return m_data.GetAutoAllot();}
	void		SetAutoAllot		(int nAutoAllot)	{m_data.SetAutoAllot(nAutoAllot);}

	void		SetMetempsychosis		(int nMetempsychosis)	{m_data.SetMetempsychosis(nMetempsychosis);}
    void		SetMaxLifePercent	(int nPercent, BOOL bUpdate = TRUE);
	bool		AddAttrib			(int idxAttr, __int64 i64Data, int nSynchro);
	void		SetAttrib			(int idxAttr, __int64 i64Data, int nSynchro);

public:
	void		UpdateMate			(const char* pszName, bool bUpdate = true);
	bool		IsMarried			(void);
	bool		IsMate				(CUser* pUser);
	bool		Court				(OBJID idTarget);
	bool		Marry				(OBJID idTarget);
	bool		Divorce				(void);

public:
	bool		IsMasterPrentice	(CUser* pUser)		{ return false; }

public:
protected:
	CTimeOut	m_tMount;

public:
protected:
	CTimeOut			m_tSprite;

public:
	enum { _TYPE_MAGIC=0, _TYPE_WS=1, _TYPE_FY=2, _TYPE_USE_LIFE=3, _TYPE_USE_MANA=4, };
	bool		SetCheatLevel(int nLevel);
	void		KickoutCheat(OBJID idKind);
	int			GetCheatLevel()						{ return m_nCheatLevel; }
	bool		IsCheater(OBJID idKind);
	bool		IsMagicAtkCheat	(OBJID idTarget, int nTargetX, int nTargetY, DWORD dwTimeStamp);
	void		SetCheatMark(OBJID idCheatKind, DWORD dwCheatMark);
	void		DoCheaterPunish	(int nData = 0);

	DWORD		m_dwLastJump;
	DWORD		m_dwMsgCount;

	bool		CheckTimeStamp(DWORD dwTimeStamp)				{ if(dwTimeStamp-m_dwLastTimeStamp>50) { m_dwLastTimeStamp=dwTimeStamp; return true; } return false; }

protected:
	void		SetCheat(int nType, int nLevel);
protected:
	auto_long	m_nCheatLevel;
	auto_long	m_nCheatCount;
	auto_long	m_maskCheat;

	deque<DWORD>	m_setActionTime;

	auto_long	m_dwLastTimeStamp;

protected:
	virtual		I64		SetEffect			(I64 i64Effect)	{ m_data.m_Info.i64Effect |= i64Effect; return m_data.m_Info.i64Effect; }
	virtual		I64		ResetEffect			(I64 i64Effect=0xFFFFFFFFFFFFFFFF)	{ m_data.m_Info.i64Effect &= (~i64Effect); return m_data.m_Info.i64Effect; }

public:
	UserInfoStruct*	GetInfo	(void)		{return &m_data.m_Info;}

	virtual DWORD			GetWeightLimit	();

public:
	enum { 
		APPLY_NONE=0,
		APPLY_FRIEND, 
		APPLY_MARRY, 
		APPLY_TRADE, 
		APPLY_TEAMAPPLY, 
		APPLY_TEAMINVIT,
		APPLY_JOIN_SYN, 
		APPLY_INVITE_JOIN_SYN, 
		APPLY_ALLY_SYN, 

		APPLY_STUDENTAPPLY,
		APPLY_TEACHERAPPLY,
	};

	void	SetApply		(int nApply, OBJID idTarget)	{ m_nApply = nApply; m_idApplyTarget = idTarget; }
	bool	HasApply		(int nApply, OBJID idTarget)	{ return nApply == m_nApply && idTarget == m_idApplyTarget; }
	OBJID	FetchApply		(int nApply)					{ if(nApply == m_nApply) { m_nApply = APPLY_NONE; return m_idApplyTarget; } return ID_NONE; }
	bool	FetchApply		(int nApply, OBJID idTarget)	{ if(nApply == m_nApply && idTarget == m_idApplyTarget) { m_nApply = APPLY_NONE; return true; } return false; }
protected:
	int		m_nApply;
	OBJID	m_idApplyTarget;

public:

	void		SetForce			(DWORD dwForce);
	DWORD		GetForce			()				{ return m_data.GetForce();}

	void		SetDexterity		(DWORD dwDex);

	void		SetSpeed			(DWORD dwSpeed);
	DWORD		GetSpeed			()				{ return m_data.GetSpeed();}
	DWORD		AdjustSpeed			(int nSpeed);

	void		SetHealth			(DWORD dwHealth);
	DWORD		GetHealth			()				{ return m_data.GetHealth();}

	void		SetSoul				(DWORD dwSoul);
	DWORD		GetSoul				()				{ return m_data.GetSoul();}
	DWORD		GetSoulSum			();

	void		SetFace				(DWORD dwFace);
	DWORD		GetFace				()				{ return (m_data.GetLookFace()/10000)%1000; }
	void		SetLook				(DWORD dwLook);

	void		ClsXpVal			(bool bSynchro = SYNCHRO_TRUE);
	void		ProcXpVal			();
	bool		IsFullXp			()				{ return m_dwXP >= MAX_USER_XP; }
	bool		BurstXp				();
	void		SetXp				(int nXp);
	void		AddXp				(int nXp);

	OBJID		GetHomeID			()				{ return m_data.GetHomeID(); }
	OBJID		GetMateHomeID();

	int			GetRace				()				{ if(GetLook(GetLookFace()) > 6) return RACE_NONE; return (GetLook(GetLookFace())+1) / 2; }

	void		ProcSlowHealLifeUp	();
	void		ProcSlowHealManaUp	();
	void		ProcAutoHealLife	();

#ifdef _DEBUG
	void		SetName	(const char* pszName)	{ m_data.SetName(pszName); }
#endif

public:
	DWORD		GetProfession		()	{ return m_data.GetProfession(); }
	DWORD		GetProfessionSort	()	{ return (m_data.GetProfession()%1000)/10; }
	DWORD		GetProfessionLevel	()	{ return m_data.GetProfession()%10; }

public:
	void		IncAddPoint			(int nAddPoint);
	void		SetExp				(int nExp)				{m_data.SetExp(nExp);}
	void		CalcFightRate		()						{ m_nFightRate = GetInterAtkRate(); }
	void		ProcessAutoAttack	();
	int			GetDelay			()						{ return m_nFightPause; }
	void		SetDelay			(int nDelay)			{ m_nFightPause = nDelay; }
	int			AdjustExp			(IRole* pTarget, int nRawExp, bool bNewbieBonusMsg=false);
	bool		CheckCrime			(IRole* pRole);		
	bool		IsImmunity			(IRole* pRole);		

public:
	BOOL		CreateTeam			();
	BOOL		AcceptTeamMember	(CUser* pMemeber);
	BOOL		AcceptTeamInvit		(CUser* pLeader);
	BOOL		QuitTeam			();
	BOOL		DismissTeam			();
	BOOL		KickOut				(OBJID idMember);
	void		SetTeam				(CTeam* pTeam);
	void		ClrTeam				();
	CTeam*		GetTeam				();
	void		ProcessTeamTimer	();
	void		SendShow			(CUser* pNewMember);
	void		AppendTeam			(TeamInfoStruct* pInfo);
protected:
	virtual bool AddTeamMember(OBJID idUser);
	virtual bool DelTeamMember(OBJID idUser);
	virtual bool DelTeam();
	virtual bool SendInfo(SOCKET_ID idSocket, OBJID idAgent);

private:
	CTeam*		m_pTeam;
	CTimeOut	m_tTeam;

public:
	int			GetPk				()				{ return m_data.GetPk(); }
	int			IncPk				()				{ return AddPk(PKVALUE_ONEKILL); }
	I64			GetNameEffect		();
	int			GetPkMode			()				{ return m_data.m_Info.ucPkMode; }
	void		SetPkMode			(int nMode)		{ m_data.m_Info.ucPkMode = nMode; }
	bool		IsPkEnable			(IRole* pRole);
	bool		IsGhost				()				{ return m_bGhost; }
	void		Reborn				(bool bChgPos=true);
	void		TransformGhost		();
	int			CalcExpLostOfDeath	(IRole* pKiller);

protected:
	bool		m_bGhost;

public:
	int			AddPk				(int nAdd);
	void		ProcessPkTimer		(void);

public:
	enum { IDENT_OK = true, NO_COMBINE=false, };
	CItem*	AwardItem		(int nItemType, bool bSynchro, bool bIdentOK=false, bool bAutoCombine=true);
	CItem*	AwardItem		(ItemInfoStruct* pInfo, bool bSynchro, bool bAutoCombine=true);
	bool	EraseItem		(OBJID idItem, bool bSynchro);
	bool	ImproveItem		(OBJID idItem, const OBJID* setStone, int nStones);
	bool	UpItemQuality	(CItem* pItem, OBJID idType, const OBJID* setStone, int nStones);
	bool	UpItemBonus		(CItem* pItem, OBJID idType, const OBJID* setStone, int nStones);
	bool	UpItemLuck		(CItem* pItem, const OBJID* setStone, int nStones);
	bool	SpendStones		(const OBJID* setStone, int nStones);
	void	EndImprove		(CItem* pItem, bool bSuccess);
	bool	EraseEquip		(int nPosition, bool bSynchro);
	CItem*	GetItem			(OBJID idItem);
	CItem*	GetItemByType	(OBJID idItemType);
	CItem*	GetEquipItem	(OBJID idItem);
	CItemPtr*	GetEquipItemPtr	(int nPosition);
	CItemPtr&	GetEquipItemRef	(int nPosition)						{ CItemPtr* ppEquip = GetEquipItemPtr(nPosition); ASSERT(ppEquip); return *ppEquip; }
	CItem*	GetEquipItemByPos	(int nPosition);
	bool	AddItem			(CItem* pItem, bool bSynchro, bool bUpdate = true);
	bool	DelItem			(OBJID idItem, bool bSynchro);
	bool	DelItemPt		(OBJID idItem);
	CItem*	PopItem			(OBJID idItem, bool bSynchro, bool bUpdate);
	bool	TryItem			(OBJID idItem, int nPosition);
	bool	ChkUseItem		(CItem* pItem, IRole* pTarget);
	bool	UseItem			(OBJID idItem, int nPosition, bool bSynchro);
	bool	UnEquipItem		(int nPosition, bool bSynchro);
	bool	SplitItem		(OBJID idItem, int nNum);
	bool	CombineItem		(OBJID idItem, OBJID idOther);
	CItem*	FindCombineItem	(OBJID idType);
	CItem*	CombineNewItem	(CItem* pItem, ItemInfoStruct* pInfo, bool bSynchro);
	bool	PickMapItem		(OBJID idItem);
	bool	DropItem		(OBJID idItem, int x, int y);
	bool	DropMoney		(DWORD dwMoney, int x, int y);
	bool	RepairItem		(OBJID idItem, bool bSynchro);
	bool	RepairAll		(bool bSynchro);
	bool	IdentItem		(OBJID idItem, bool bSynchro);
	CItem*	GetTaskItem		(LPCTSTR szItemName);
	CItem*	GetTaskItemByType		(OBJID idItemType, int nAmount=0);
	bool	IsItemFull		(int nWeight, OBJID idItemType, DWORD dwData);
	bool	IsBackPackSpare	(int nNum, int nWeight, OBJID idItemType, DWORD dwData)		{ if(nWeight && GetWeight()+nWeight > GetWeightLimit()) return false; return m_pPackage->IsPackSpare(nNum, idItemType, dwData); }
	int		GetWeight		();
	CItem*	FindSpaceTransSpell();
	void	AddEquipmentDurability		(int nPosition, int nAddValue);
	bool	MultiDelItem(OBJID idTypeFirst, OBJID idTypeLast, int nNum);
	bool	MultiCheckItem(OBJID idTypeFirst, OBJID idTypeLast, int nNum);
	bool	DecEquipmentDurability(bool bBeAttack, bool bMagic, int bDurValue=1);
	bool	SpendItemByType	(OBJID idType, bool bSynchro);
	bool	SpendEquipItem	(int nSubType, int nNum, bool bSynchro);
	virtual bool	SpendArrow();
	bool	SpendItem(CItem* pItem, int nNum=1, int nPosition=ITEMPOSITION_BACKPACK, bool bSynchro=true);
protected:
	bool	EquipItem		(CItem* pItem, int nPosition, bool bSynchro);
	CItem*	UnEquipOnly		(int nPosition);
	void	UpdateWeight	();
	void	UpdateEquipmentDurability	();
protected:
	bool	CreateAllItem	(IDatabase* pDb);
	void	SaveItemInfo	();
	void	DeleteAllItem	();
	void	SendAllItemInfo	();
public:
	void	SendAllEquipInfoTo(CUser* pTarget);
	void	BuyItem			(OBJID idNpc, OBJID idType);
	void	SellItem		(OBJID idNpc, OBJID idItem);
protected:
	bool	m_bUpdateWeight;
	int		m_nAllWeight;
	int		m_idxLastArrow;

public:
	void	ClearTaskID		()									{ m_setTaskID.clear(); m_setIterID.clear(); }
	void	SetTaskNpcID	(OBJID idNpc)						{ m_idTaskNpc = idNpc; }
	void	SetTaskItemID	(OBJID idItem)						{ m_idTaskItem = idItem; }
	OBJID	GetTaskItemID	()									{ return m_idTaskItem; }
	OBJID	GetTaskItemActionID()								{ return m_idTaskItemAction; }
	void	SetTaskItemActionID(OBJID idAction)					{ m_idTaskItemAction = idAction; }
	bool	TestTask		(CTaskData* pTask);
	bool	ProcessTask		(int idx, LPCTSTR pszAccept);
	bool	ProcessClientTask(OBJID idTask, LPCTSTR pszAccept);
	bool	DebugShowAction	()									{ m_bDebugAction = !m_bDebugAction; return m_bDebugAction; }
	int&	TaskIterator	()									{ return m_nTaskIterator; }
	int		PushTaskID			(OBJID idTask)					{ if(idTask!=ID_NONE && m_setTaskID.size() < MAX_MENUTASKSIZE) return m_setTaskID.push_back(idTask), m_setTaskID.size()-1; return INDEX_NONE; }

	int		PushTaskID			(OBJID idTask, OBJID idIter);
	CUserData* QueryDataForAction()								{ return &m_data; }
	void 	SetRecordPos	(OBJID idMap, DWORD dwX, DWORD dwY, BOOL bUpdate = false);

	void	AddTaskMask		(int idx);
	void	ClrTaskMask		(int idx);
	bool	ChkTaskMask		(int idx);

protected:
	OBJID	GetTaskID			(int idx)						{ if(idx >= 0 && idx < m_setTaskID.size()) return m_setTaskID[idx]; return ID_NONE; }
	bool	CheckItem			(CTaskData* pTask);
	void	SetIterID			(int idx)						{ if(idx >= 0 && idx < m_setIterID.size()) m_nTaskIterator = m_setIterID[idx]; }

protected:
	vector<OBJID>			m_setTaskID;
	vector<OBJID>			m_setIterID;
	OBJID					m_idTaskNpc;
	OBJID					m_idTaskItemAction;
	OBJID					m_idTaskItem;
	bool					m_bDebugAction;
	int						m_nTaskIterator;
	
public:
	WantedInfoStruct& WantedInfo(void)		{ return m_data.GetInfo().infoWanted; }
	void	ResetWantedInfo(void)	{ memset(&m_data.GetInfo().infoWanted, 0L, sizeof(WantedInfoStruct)); }
	OBJID&	PoliceWantedID()	{ return m_data.GetInfo().idPoliceWanted; }
	void	TeamHuntKill		(OBJID idTarget, int nTargetLev, const char* pszTargetName);
	bool	IsMyWantedTarget	(CUser* pTarget);
	bool	IsPoliceWantedTarget(CUser* pTarget);

public:
	bool		SendAllMagicInfo()		{ return m_pMagic->SendInfoToClient(); }
	CMagic*		QueryMagic()			{ CHECKF(m_pMagic); return m_pMagic; }
	static bool	IsInCircle(POINT pos, POINT posCenter, int nRange)	{ return sqrt((double)(posCenter.x-pos.x)*(posCenter.x-pos.x) + (double)(posCenter.y-pos.y)*(posCenter.y-pos.y)) < nRange+.9; }
	bool		IsArrowPass(int x, int y, int nAlt=ARROW_FLY_ALT);
	bool		IsJumpPass(int x, int y, int nAlt);
	bool		EquipMagicItem(CItem* pItem, int nPosition);
	bool		UnequipMagicItem(int nPosition);
protected:
	CMagic*		m_pMagic;

public:
	bool		Transform(DWORD dwType, int nKeepSecs, bool bSynchro=true);
	CTransformation* QueryTransformation()		{ return m_pTransformation; }
	void		AbortTransform();
	bool		SynchroTransform();
protected:
	CTransformation*		m_pTransformation;
	CTimeOut				m_tTransformation;

public:
	bool		CallPet(OBJID idMonsterType, int x, int y, int nKeepSecs=0);
	CMonster*	QueryCallPet()			{ return m_pCallPet; }
	void		KillCallPet(bool bNow=false);
	OBJID		GetCallPetID();
protected:
	CAutoLink<CMonster>		m_pCallPet;
	CTimeOut				m_tCallPet;

	CTaskDetail	*	m_pTaskDetail;

public:
	bool		SendAllSynInfo()		{ return m_pSyn->SendInfoToClient(); }
	CSynAttr*	QuerySynAttr()			{ CHECKF(m_pSyn); return m_pSyn; }
	void		AwardSynWarScore(CNpc* pNpc, int nScore);
	bool		IsHostileSynMember	(CUser* pUser);
	CSyndicate* GetSyndicate	(void);
	int			QuerySynProffer	(void)	{ if(m_pSyn) return m_pSyn->GetProffer(); return 0; }
	void		SetSynProffer	(int nData)		{ if(m_pSyn) m_pSyn->SetProffer(nData); }
	int			QuerySynRank	(void)	{ if(m_pSyn) return m_pSyn->GetSynRankShow(); return RANK_NONE; }
	bool		IsMemberOfSyn	(OBJID idSyn);

protected:
	CSynAttr*		m_pSyn;
	CTimeOut		m_tIncRepute;

public:
	void		SetCrimeStatus(int nStatus=STATUS_CRIME, int nTime=CRIME_KEEP_SECS);
	void        SetSelfDefStatus(int nTime=SELF_DEFENCE_SECS);
protected:

public:
	int			GetFriendAmount	()					{ return m_setFriend.size(); }
	CFriend*	GetFriendByIndex(int idx)			{ CHECKF(idx>=0 && idx<m_setFriend.size()); return m_setFriend[idx]; }
	CFriend*	GetFriend		(OBJID idFriend);
	bool		AddFriend		(OBJID idFriend, LPCTSTR szFriendName);
	bool		DelFriend		(OBJID idFriend);
	void		BroadcastFriendsMsg	(CNetMsg* pMsg);
protected:
	bool		CreateAllFriend	(IDatabase* pDb);
	void		DeleteAllFriend	();
	void		SendFriendInfo	();

public:
	CTutor*		GetTutor			()					{ return m_pTutor; }
	bool		AddTutor			(OBJID idTutor, LPCTSTR szName);
	bool		DelTutor			();

	void		AwardTutorExp		(int nTutorExp);
	bool		TakeExpFromStudent	(int nExpTake);

	int			GetStudentAmount	()					{ return m_setStudent.size(); }
	CTutor*		GetStudentByIndex	(int idx)			{ CHECKF(idx>=0 && idx<m_setStudent.size()); return m_setStudent[idx]; }
	CTutor*		GetStudent			(OBJID idStudent);
	bool		DelStudent			(OBJID idStudent);
	bool		IsStudentFull		()					{ return GetStudentAmount() >= STUDENT_LIMIT; }

protected:
	bool		DelTutorRef			();
	bool		AddStudentRef		(const TutorInfoStruct* pInfo);
	bool		DelStudentRef		(OBJID idStudent);

	bool		CreateAllTutor	(IDatabase* pDb);
	void		DeleteAllTutor	();
	
public:
	CEnemy*		QueryEnemy()						{ return m_pEnemy; }
protected:
	CJavaObj<CEnemy>	m_pEnemy;

public:
	void		SendAllWeaponSkillInfo	();
	void		AddWeaponSkillExp		(int nSkillType, int nExp);
	bool		CheckWeaponSubType		(int nSubType, int nNum=0);

	BOOL		AwardWeaponSkill	(int nSkillType, int nLev);
	CUserWeaponSkill* GetWeaponSkill(int nSkillType);

	DWORD		GetWeaponSkillLev	(OBJID idWeaponType);
	bool		UnlearnAllSkill		();

protected: 
	BOOL		CreateWeaponSkill	(IDatabase* pDb);
	bool		SaveAllWeaponSkillInfo	();

public:
	virtual bool	SpendMoney	(DWORD nMoney, bool bSynchro);
	virtual bool	GainMoney	(DWORD nMoney, bool bSynchro);
	bool			SaveMoney	(DWORD nMoney, bool bSynchro = false);
	bool			DrawMoney	(DWORD nMoney, bool bSynchro = false);
public:
	void			ProcessTick	(DWORD dwTime);
protected:
	deque<DWORD>	m_dequeServerTick;
	DWORD			m_dwFirstServerTick;
	DWORD			m_dwLastServerTick;

	DWORD			m_dwFirstClientTick;
	DWORD			m_dwLastClientTick;

	DWORD			m_dwLastRcvClientTick;

public:
	OBJID			GetWeatherID()					{ return m_idWeather; }
	void			SetWeatherID(OBJID id)			{ m_idWeather = id; }
	bool			SetWeather(int nType, int nIntensity, int nDir, DWORD nColor, DWORD nKeepSecs, DWORD nSpeedSecs);
protected:
	OBJID			m_idWeather;

public:
	void		SetEnergy			(int nEnergy)	{ m_data.m_Info.usEnergy = nEnergy; }
	int			GetEnergy			()				{ return m_data.m_Info.usEnergy; }
	int			GetMaxEnergy		()				{ IStatus* pStatus = QueryStatus(STATUS_MAXENERGY); if (pStatus) return ::CutTrail(0, AdjustData(m_data.m_Info.usMaxEnergy, pStatus->GetPower(), 100)); return m_data.m_Info.usMaxEnergy; }
	void		AddEnergy			(int nEnergy)	{ m_data.m_Info.usEnergy = ::CutRange(m_data.m_Info.usEnergy+nEnergy, 0, GetMaxEnergy()); }
	void		ResetEnergyInc		()				{ m_tEnergy.Update(); }
protected:
	CTimeOut		m_tEnergy;

public:
	void		SetLight			(int dwRGB, int nSecs=0);
	void		SendLight			();

public:
	CBooth*		QueryBooth()						{ return m_pBooth; }
	bool		CreateBooth(int nPosX, int nPosY, int nDir)	{ if(m_pBooth) return false; return (m_pBooth = CBooth::CreateNew(m_idProcess, this, nPosX, nPosY, nDir)) != NULL; }
	void		DestroyBooth()						{ if(m_pBooth) m_pBooth->ReleaseByOwner(); m_pBooth = NULL; }
protected:
	CBooth*			m_pBooth;

public:
	bool			EnterMap		();
	bool			LeaveMap		();
	bool			SendItemSet		();
	bool			SendGoodFriend	();

public:
	bool		Rebirth(int nProf, int nLook);
protected:
	bool		CheckRebirth(int nProf, CRebirthData* pData);
	void		ResetUserAttrib(int nOldProf, int nOldLevel, int nNewProf, int nNewLevel, int nNewLook);
	void		ResetEquipLevel(int nNewLevel);
	int			GetRebirthAddPoint(int nOldProf, int nOldLevel);

public:
	bool			ChangeMapGroup	(PROCESS_ID idProcess, OBJID idMap, int nPosX, int nPosY);
	bool			JoinMap			(OBJID idMap, int nPosX, int nPosY);
	bool			AppendObjInfo	(INFO_ID nType, void* pInfo);
protected:
	bool			AppendItem		(ItemInfoStruct* pInfo);
	bool			AppendFriend	(FriendInfoStruct* pInfo);
	bool			AppendWeaponSkill	(UserWeaponSkillInfoStruct* pInfo);
	bool			AppendStatus	(StatusInfoStruct* pInfo);
	bool			LeaveMapGroup	();

public:
	CAutoLink<CUser>&	QueryLink	()					{ return m_link; }

public:
	bool	CreateSquareDeal		(CUser* pTarget);
	ISquareDeal*	QuerySquareDeal	()		{ m_ifaceSquareDeal.CheckDistance(); return m_ifaceSquareDeal.m_pSquareDeal; }

	class XUserSquareDeal : IUserSquareDeal
	{
	public:
		XUserSquareDeal()			{ m_pSquareDeal = NULL; }
		~XUserSquareDeal()			{ if(m_pSquareDeal) m_pSquareDeal->Release(); }
		void	CheckDistance();

	public:
		virtual bool	Create		(ISquareDeal* pSquareDeal);
		virtual ULONG	Release		();
		virtual CUser*	QueryUser	()					{ return This(); }

	public:
		virtual bool	AddItem		(CItem* pItem, int nAmount, int nAllWeight);
		virtual bool	AddMoney	(int nMoney, int nHaving);
		virtual void	ClickOK		();

	protected:
		ISquareDeal*		m_pSquareDeal;

	private:
		CUser*		This()	{ return m_pParent; }
		CUser*		m_pParent;
		friend class CUser;
	}	m_ifaceSquareDeal;

	friend class CUser::XUserSquareDeal;

protected:
	enum { STEP_NONE=0, STEP_LOGIN, STEP_ENTERMAP };
	int				m_nStep;
	
protected:
	typedef vector<CFriend*>	FRIEND_SET;
	FRIEND_SET	m_setFriend;
	
	typedef vector<CTutor*>		TUTOR_SET;
	TUTOR_SET	m_setStudent;
	CTutor*		m_pTutor;
	DWORD		m_dwExpToTutor;

	IUserPackage*	m_pPackage;
public:
	IUserPackage*	QueryPackage()		{ ASSERT(m_pPackage); return m_pPackage; }

protected:

	CItemPtr	m_pHelmet;
	CItemPtr	m_pNecklace;	
	CItemPtr	m_pArmor;	
	CItemPtr	m_pWeaponR;	
	CItemPtr	m_pWeaponL;	
	CItemPtr	m_pRingR;	
	CItemPtr	m_pRingL;	
	CItemPtr	m_pShoes;
	CItemPtr	m_pMount;
	CItemPtr	m_pSprite;
	CItemPtr	m_pMantle;

	CTimeOut	m_tTimeOnline;
	CTimeOut	m_tDoubleExp;
	int			m_nSynEmblem;

	CUserData	m_data;

protected:
	int			m_nPose;
	int			m_nEmotin;
	int			m_dwXP;
	Array<int>	m_setSlowHealUp2Life;
	Array<int>	m_setSlowHealUp2Mana;

protected:
public:
public:	
	CTaskDetail* GetTaskDetail();
	int		GetDoubleExpSecs();
	int		GetDoubleExpStored();
	bool	StartDoubleExp();
	void	ProcDoubleExp();
	bool	ChooseSynEmblem(int nEmblem);
	int		GetSynEmblem()			{ return m_nSynEmblem; }
protected:
	int		GetDoubleExpData	(OBJID idTask, int idx);
	void	SetDoubleExpData	(OBJID idTask, int idx, int nData);
public:
	bool ApplyAttackSyn(CNpc * pNpc);
	int GetAvailableSynFund();
	bool FlyToRandomPos();
	bool FlyToMainMap();
	DWORD GetLastLogin();
	void AddMoney(DWORD dwMoney);
	bool IsSynLeader();
	bool CheckBadge(int nItemType=0);
	bool DelAllBadge();
	bool AddBadge();
	void ProcessMsgAction(int nAction, int nData, OBJID id);
	DWORD		m_dwLastCoolShow;

private:
	IUserWeaponSkillSet*	m_pUserWeaponSkillSet;

protected:
	CBattleSystem*		m_pBattleSystem;
	CTimeOutMS			m_tFight;
	CTimeOut			m_tXp;
	CTimeOut			m_tPK;
	CTimeOutMS			m_tSlowHealLife;
	CTimeOutMS			m_tSlowHealMana;
	CTimeOut			m_tAutoHealLife;
	CTimeOut			m_tEquipmentDurability;
	CTimeOut			m_tAutoHealMaxLife;
	int					m_nFightRate;
	int					m_nFightPause;

protected:
	CAutoLink<CUser>	m_link;

protected:
	SOCKET_ID	m_idSocket;
protected:
	map<OBJID,CTimeOut*> m_mapEquipmentsUsed ;
	typedef pair <OBJID,CTimeOut*> PairID;	

	MYHEAP_DECLARATION(s_heap)
};

#endif
