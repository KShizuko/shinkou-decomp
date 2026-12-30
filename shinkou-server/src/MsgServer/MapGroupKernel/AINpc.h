#if !defined(AFX_AINPC_H__52682938_5D82_4101_B888_6AD6C60302F6__INCLUDED_)
#define AFX_AINPC_H__52682938_5D82_4101_B888_6AD6C60302F6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "define.h"
#include "gameobj.h"
#include "GameBlock.h"
#include "Timeout.h"
#include "Item.h"
#include "battlesystem.h"
#include "Myheap.h"
#include "GameMap.h"
#include "StatusMore.h"
#include "protocol.h"
#include "UserTable.h"
#include "autolink.h"
#include "maptrap.h"
#include "Role.h"
#include "Magic.h"
enum {	ATKUSER_LEAVEONLY				= 0,
		ATKUSER_PASSIVE					= 0x01,
		ATKUSER_ACTIVE					= 0x02,
		ATKUSER_RIGHTEOUS				= 0x04,
		ATKUSER_GUARD					= 0x08,
		ATKUSER_PPKER					= 0x10,
		ATKUSER_JUMP					= 0x20,
		ATKUSER_FIXED					= 0x40,
		ATKUSER_FASTBACK				= 0x0080,
		ATKUSER_LOCKUSER				= 0x0100,
		ATKUSER_LOCKONE					= 0x0200,
		ATKUSER_ADDLIFE					= 0x0400,
		ATKUSER_EVIL_KILLER				= 0x0800,
		ATKUSER_WING					= 0x1000,
		ATKUSER_NEUTRAL					= 0x2000,
		ATKUSER_ROAR					= 0x4000,
		ATKUSER_NOESCAPE				= 0x8000,
		ATKUSER_EQUALITY				= 0x00010000,
};

const int	MONSTERDROPITEM_RANGE		= 2;
const int	NPCDIEDELAY_SECS			= 10;
const int	SIMPLEMAGIC_RECRUIT			= 1002;
const OBJID	TYPE_TASK_MONSTER			= 3000;
const bool	DEL_NOW						= true;

enum PETDATA{
		PETDATA_OWNERID=1,
		PETDATA_OWNERTYPE,
		PETDATA_GENID,
		PETDATA_TYPE,
		PETDATA_NAME,
		PETDATA_LIFE,
		PETDATA_MANA,
		PETDATA_MAPID,
		PETDATA_RECORD_X,
		PETDATA_RECORD_Y,
		PETDATA_DATA,
};

enum MONSTER_NAME_TYPE{
	NAME_GREEN,
	NAME_WHITE,
	NAME_RED,
	NAME_BLACK,
};

enum MONSTER_MASKDATA {
	MASK_NONE				= 0,
	MASK_DISABLE_SORB_SOUL	= 1,
	MASK_DISABLE_STEAL_MONEY= 2,
};

char	szPetTable[];
typedef		CGameData<PETDATA, szPetTable, szID>	CPetData;

class CUser;
class CMonster : public CGameObj, public CRole
{
protected:
	CMonster();
	virtual ~CMonster();
public:
	static CMonster*	CreateNew() 	{ return new CMonster; }

	bool	Create(PROCESS_ID idProcess, CNpcType* pType, const struct ST_CREATENEWNPC* pInfo, LPCTSTR pszName=NULL);
	bool	Create(PROCESS_ID idProcess, CNpcType* pType, const struct ST_CREATENEWNPC* pInfo, CUser* pUser, OBJID idItem=ID_NONE);
	void	ReleaseByOwner()					{ delete this; }

	virtual		bool		FindAroundObj	(OBJID idObjType, OBJID idObj, void** pp)		{ return GetMap()->QueryObj(GetPosX(), GetPosY(), idObjType, idObj, pp); }
	virtual		IRole*		FindAroundRole	(OBJID id)		{ return GetMap()->QueryRole(GetPosX(), GetPosY(), id); }

	virtual CUser*		QueryOwnerUser		()				{ if(IsCallPet()) return m_pOwner; return NULL; }
protected:
	virtual bool		QueryRole(void** ppv)	{ return *ppv=(IRole*)this,true; }
	virtual bool		QueryObj(OBJID idObjType, void** ppv)			{ if(idObjType == OBJ_MONSTER) return *ppv=this,true; return *ppv=NULL,false; }
public:
	virtual IMapThing*	QueryMapThing()			{ return (IMapThing*)this; }
	IRole*				QueryRole()				{ return (IRole*)this; }

public:
	virtual LPCTSTR	GetName();
	virtual LPCTSTR	GetTitle()							{ return TITILE_NONE; }

	virtual DWORD 	GetHair				()				{ return 0; }
	virtual int 	GetPosX				()				{ return m_nPosX; }
	virtual int 	GetPosY				()				{ return m_nPosY; }
	virtual int 	GetDir				()				{ return m_nDir; }
	virtual I64		GetEffect			()				{ return m_i64Effect; }
	virtual int 	GetPose				()				{ return m_nPose; }
	virtual DWORD	GetLev				()				{ return m_pType->GetInt(NPCTYPEDATA_LEVEL); }

	virtual	DWORD	GetLife				();
	virtual DWORD	GetMaxLife			();
	virtual DWORD	GetMinAtk			();
	virtual DWORD	GetMaxAtk			();
	virtual DWORD	GetMgcMinAtk			();
	virtual DWORD	GetMgcMaxAtk			();
	virtual DWORD	GetAttack			()				{ return (GetMaxAtk()+GetMinAtk())/2; }
	virtual DWORD	GetAtkHitRate		()				{ return (m_pType->GetInt(NPCTYPEDATA_ATK_HITRATE)); }
	virtual DWORD	GetDef				();
	virtual DWORD	GetDefence			()				{ return m_pType->GetInt(NPCTYPEDATA_DEFENCE); }
	virtual DWORD	GetDefence2			()				{ return m_pType->GetInt(NPCTYPEDATA_DEFENCE2); }
	virtual DWORD	GetDex				();
	virtual DWORD	GetDexterity		()				{ return m_pType->GetInt(NPCTYPEDATA_DEXTERITY); }
	virtual DWORD	GetDdg				();
	virtual DWORD	GetDodge			()				{ return m_pType->GetInt(NPCTYPEDATA_DODGE); }
	virtual DWORD	GetMagicDef			();
	virtual	DWORD	GetInterAtkRate		();
	virtual	DWORD	GetIntervalAtkRate	()				{ return m_pType->GetInt(NPCTYPEDATA_ATKSPEED); }

	virtual int		AdjustExp(IRole* pTarget, int nRawExp, bool bNewbieBonusMsg=false);
	virtual void	AwardBattleExp		(int nExp, bool bGemEffect=true, bool bIncludeOwner=true);
	virtual int 	AdjustHitRate		(int nHitRate)	{ IStatus* pStatus = QueryStatus(STATUS_HITRATE); if(pStatus) return ::CutTrail(0, AdjustData(nHitRate, pStatus->GetPower())); return nHitRate; }
	virtual int 	AdjustAttack		(int nAtk);
	virtual int 	AdjustDefence		(int nDef);
	virtual int 	AdjustMagicAtk		(int nAtk)		{ IStatus* pStatus = QueryStatus(STATUS_SUPER_MATK); if(pStatus) return ::CutTrail(0, AdjustData(nAtk, pStatus->GetPower())); return nAtk; }
	virtual int 	AdjustMagicDef		(int nDef);
	virtual int 	AdjustBowDefence	(int nDef)		{ return nDef; }
	virtual int 	AdjustWeaponDamage	(int nDamage);
	virtual int 	AdjustMagicDamage	(int nDamage);
	virtual void	SetFightPause		(int nInterval)			{ m_nFightPause = nInterval; }

	int				AdjustFrenzy2Dmg	(int nDamage);

	virtual DWORD	GetLookFace()						{ return m_pType->GetInt(NPCTYPEDATA_LOOKFACE); }
	virtual char	GetLength			()				{ return m_pType->GetInt(NPCTYPEDATA_LENGTH); }
	virtual char	GetFat				()				{ return m_pType->GetInt(NPCTYPEDATA_FAT); }

	virtual int		GetHelmetTypeID		()				{ return m_pType->GetInt(NPCTYPEDATA_HELMET_TYPE); }
	virtual int		GetArmorTypeID		()				{ return m_pType->GetInt(NPCTYPEDATA_ARMOR_TYPE); }
	virtual int 	GetWeaponRTypeID	()				{ return m_pType->GetInt(NPCTYPEDATA_WEAPONR_TYPE); }
	virtual int 	GetWeaponLTypeID	()				{ return m_pType->GetInt(NPCTYPEDATA_WEAPONL_TYPE); }

	virtual void	BroadcastRoomMsg(CNetMsg* pMsg, bool bSendSelf = false);
	virtual void	BroadcastRoomMsg(LPCTSTR szMsg, bool bSendSelf = false);
	virtual void	BroadcastMapMsg(CNetMsg* pMsg, bool bSendSelf = false);
	virtual void	BroadcastMapMsg(LPCTSTR szMsg, bool bSendSelf = false);
	virtual bool	SendMsg(CNetMsg* pMsg);
	virtual bool	SendSysMsg(const char* fmt, ...);
	virtual void	OnTimer(time_t tCurr);

	virtual DWORD	GetSynID			()				{ return m_pData && m_pData->GetInt(PETDATA_OWNERTYPE)==OWNER_SYN ? m_pData->GetInt(PETDATA_OWNERID) : ID_NONE; }
	virtual DWORD	GetSynRank			()				{ return RANK_NONE; }
	virtual DWORD	GetSynRankShow		()				{ return RANK_NONE; }

	virtual bool	IsSimpleMagicAtk	()				{ return m_pType->GetInt(NPCTYPEDATA_MAGIC_TYPE) != ID_NONE && m_pType->GetInt(NPCTYPEDATA_MAGIC_TYPE) != SIMPLEMAGIC_RECRUIT && m_pType->GetInt(NPCTYPEDATA_MAGIC_HITRATE) !=0; }
	virtual int 	GetSimpleMagicHitRate()				{ return m_pType->GetInt(NPCTYPEDATA_MAGIC_HITRATE); }
	int 			GetRecruitMagicPercent()			{ return m_pType->GetInt(NPCTYPEDATA_MAGIC_HITRATE); }

	virtual CMagic*	QueryMagic()						{ return m_pMagic; }
	virtual DWORD	GetProfession()						{ return m_pType->GetInt(NPCTYPEDATA_PROFESSION); }

public:
	bool	EnterMapGroup();
	bool	LeaveMapGroup();
	virtual bool	SendSelfToBlock();
	bool	SendLeaveFromBlock();

	bool	KickBack();

public:
	void	GetFootPrint	(int& nPosX, int& nPosY);

protected:
	DWORD	m_tFootPrint;
	POINT	m_posFootPrint;

public:
	virtual OBJID	GetID()			{ return m_idNpc; }
	virtual int		GetObjType()	{ return CGameObj::GetObjType(); }
	virtual void	SendShow(IRole* pRole);

public:
	virtual int		GetType			()		{ return m_pType->GetID(); }
	virtual bool	IsAlive			();
	virtual bool	IsTalkEnable	()		{ return m_dwStatus == STATUS_NORMAL; }
	virtual bool	IsMonster		()		{ return IsMonsterID(GetID()) && !IsGuard() && !IsPkKiller(); }
	virtual bool	IsDelThis		()		{ return IsDeleted() && m_tDie.IsTimeOut(); }
	virtual bool	IsVirtuous()			{ return IsGuard() || IsPkKiller(); }
	virtual bool	IsEvil()				{ return ((m_pType->GetInt(NPCTYPEDATA_ATKUSER)&ATKUSER_RIGHTEOUS) == 0 || QueryStatus(STATUS_CRIME)); }
	virtual bool	IsBowman()				{ return CItem::IsBowSort(GetWeaponRTypeID()); }
	virtual bool	IsShieldEquip()			{ return CItem::IsShield(GetWeaponLTypeID()); }
	virtual bool	IsWing()				{ return (m_pType->GetInt(NPCTYPEDATA_ATKUSER)&ATKUSER_WING) != 0; }
	virtual bool	IsSendBlockInfo()		{ return !IsCallPet(); }

	static	bool	IsMonsterID(OBJID id)	{ return id>=MONSTERID_FIRST && id<=MONSTERID_LAST; }
	bool		IsGuard()			{ return (m_pType->GetInt(NPCTYPEDATA_ATKUSER)&ATKUSER_GUARD) != 0; }
	bool		IsPkKiller()		{ return (m_pType->GetInt(NPCTYPEDATA_ATKUSER)&ATKUSER_PPKER) != 0; }
	bool		IsDeleted()			{ return m_tDie.IsActive(); }
	void		DelMonster(bool bNow=false);
	bool		IsSynPet()				{ return m_idNpc >= PETID_FIRST && m_idNpc <= PETID_LAST; }
	bool		IsSynMonster()			{ return (m_idNpc >= PETID_FIRST && m_idNpc <= PETID_LAST) && !m_pData; }
	bool		IsCallPet()				{ return m_idNpc >= CALLPETID_FIRST && m_idNpc <= CALLPETID_LAST; }
	OBJID		GetMasterID();
	int			GetData()			{ CHECKF(m_pData); return m_pData->GetInt(PETDATA_DATA); }
	OBJID		GetGenID()			{ return m_idGen; }
	enum { MEAT_DISTANCE = 3, MEAT_BETTER_PERCENT = 50 };
	bool		CutMeat(CUser* pUser);
	bool		IsTaskMonster()		{ return this->GetType() >= TYPE_TASK_MONSTER; }
	bool		IsMagicAtk()			{ return m_pType->GetInt(NPCTYPEDATA_MAGIC_TYPE) != ID_NONE && m_pType->GetInt(NPCTYPEDATA_MAGIC_HITRATE) ==0; } 
	OBJID		GetMagicType()			{ return m_pType->GetInt(NPCTYPEDATA_MAGIC_TYPE); }
	bool		IsMapRoar()				{ return (m_pType->GetInt(NPCTYPEDATA_ATKUSER)&ATKUSER_ROAR) != 0; }
	bool		IsEquality()			{ return (m_pType->GetInt(NPCTYPEDATA_ATKUSER)&ATKUSER_EQUALITY) != 0; }
	static int	GetNameType(int nAtkerLev, int nMonsterLev);
	static int	GetNameBand(int nPlayerLev);

public:
	virtual void	SetDir(int nDir)			{ m_nDir = nDir%8; }
	virtual void	SetPose(int nPose)			{ m_nPose=nPose;}

	virtual	void	SetStatus(int nStatus, bool bSynchro=true);
	virtual	void	ClsStatus(int nStatus, bool bSynchro=true);

	virtual bool	AddAttrib(int idxAttr, __int64 i64Data, int nSynchro);
	virtual	void	ProcessOnMove(int nMoveMode);
	virtual void	ProcessAfterMove();
public:

public:
	virtual void	ClrAttackTarget		()									{ SetAttackTarget(NULL); }
	virtual bool	SetAttackTarget(IRole* pTarget);
	virtual bool	AutoSkillAttack(IRole* pTarget);
	virtual bool	AdditionMagic(int nLifeLost, int nDamage);
	virtual int		Attack(IRole* pTarget);
	virtual bool	BeAttack(bool bMagic, IRole* pTarget, int nPower, bool bReflectEnable=true);
	virtual bool	MagicAttack(int nType, OBJID idTarget, int x, int y)	{ if (m_pMagic) return m_pMagic->MagicAttack(nType, idTarget, x, y); return false; }
	virtual void	Kill(IRole* pTarget, DWORD dwDieWay);
	virtual void	BeKill(IRole* pRole = NULL);
	virtual bool	IsAtkable(IRole* pTarget, bool bSendHint=false);
	virtual bool	IsBeAtkable();
	virtual int		GetAttackRange(int nTargetSizeAdd)		{ return m_pType->GetInt(NPCTYPEDATA_ATKRANGE)+(GetSizeAdd()+nTargetSizeAdd+1)/2; }
	virtual int		GetSizeAdd()							{ return m_pType->GetInt(NPCTYPEDATA_SIZEADD); }
	virtual	int		GetLuck				()					{ return 0; }
	virtual void	SendDamageMsg(OBJID idTarget, int nDamage);
	void	ProcessBomb();
	int 	GetDieMode();
	bool	IsInsteadMagic();
	bool	IsImmunity			(IRole* pRole);		

public:
	virtual bool	Freeze(int nSecs);

public:
	bool	ProcessAction	(CUser* pUser, OBJID idAction, LPCTSTR pszAccept = NULL);

public:
public:
	void		ClearAllStatus	();
protected:

public:

public:
	bool	Create(PROCESS_ID idProcess, IRecordset* pRes);
	void	SaveInfo();

public:
	CAutoLink<CMonster>&	QueryLink()			{ return m_link; }
protected:
	CAutoLink<CUser>	m_pOwner;
	CAutoLink<CMonster>	m_link;
	CMagicTypeData*		m_pMagicType;
	CTimeOut			m_tMagic;

	CMagic*				m_pMagic;

public:
	DWORD	GetDropMoneyAvg();
	bool	DropMoney	(DWORD dwMoney, OBJID idOwner);
	bool	DropItem	(OBJID idItemType, OBJID idOwner, int nMagic2 = 0, int nMagic3 = 0, int nUserLuck = 0,bool bIsAllowDropUnident=false);

protected:
	CPetData*	m_pData;

protected:
	bool	DropMedicine	(OBJID idOwner);
	bool	DropEquipment	(DWORD dwValue, OBJID idOwner, DWORD dwQuality=0);

protected:
	OBJID		m_idNpc;
	DWORD		m_dwStatus;
	I64			m_i64Effect;
	int			m_nPose;

	int			m_nCurrLife;
	int			m_nCurrMana;

	DWORD		m_dwMaskData;
public:
	DWORD	GetMaskData()		{ return m_dwMaskData; }
	void	SetMaskData(DWORD dwMask)		{ m_dwMaskData = dwMask; }
	void	AddMaskData(DWORD dwMask)		{ m_dwMaskData |= dwMask; }
	void	ClsMaskData(DWORD dwMask)		{ m_dwMaskData &= ~dwMask; }

public:
	bool DropTrap(TRAP_INFO &trapInfo, UINT ulLifePeriod);

protected:

protected:

protected:
	CBattleSystem*		m_pBattleSystem;
	CTimeOutMS			m_tFight;
	int					m_nFightPause;
	
	CTimeOut			m_tSorbReflect;
	int					m_nTotalDamage;
	
	int					m_nKillNum;

protected:
	CNpcType*	m_pType;

protected:
	CTimeOut	m_tDie;
	auto_long	m_bLeaveMap;
	bool		m_bDecRole;

protected:
	CTimeOut	m_tAddLife;
	CTimeOut	m_tIncLife;
	OBJID		m_idGen;
	OBJID		m_idKiller;

	MYHEAP_DECLARATION(s_heap)
};

#endif
