#if !defined(AFX_MAGIC_H__B2689767_419D_487F_B0F9_EC8017A92C9F__INCLUDED_)
#define AFX_MAGIC_H__B2689767_419D_487F_B0F9_EC8017A92C9F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "define.h"
#include "GameObj.h"
#include "GameData.h"
#include "UserTable.h"
#include "MagicType.h"
#include "T_SingleObjSet2.h"
#include "Myheap.h"
#include "MagicData.h"

#pragma warning(disable:4786)
#include <vector>

char	szMagicTable[];

enum {
		MAGICSORT_ATTACK			= 1,
		MAGICSORT_RECRUIT			= 2,
		MAGICSORT_CROSS				= 3,
		MAGICSORT_FAN				= 4,
		MAGICSORT_BOMB				= 5,
		MAGICSORT_ATTACHSTATUS		= 6,
		MAGICSORT_DETACHSTATUS		= 7,
		MAGICSORT_SQUARE			= 8,
		MAGICSORT_JUMPATTACK		= 9,
		MAGICSORT_RANDOMTRANS		= 10,
		MAGICSORT_DISPATCHXP		= 11,
		MAGICSORT_COLLIDE			= 12,
		MAGICSORT_SERIALCUT			= 13,
		MAGICSORT_LINE				= 14,
		MAGICSORT_ATKRANGE			= 15,
		MAGICSORT_ATKSTATUS			= 16,
		MAGICSORT_CALLTEAMMEMBER	= 17,
		MAGICSORT_RECORDTRANSSPELL	= 18,
		MAGICSORT_TRANSFORM			= 19,
		MAGICSORT_ADDMANA			= 20,
		MAGICSORT_LAYTRAP			= 21,
		MAGICSORT_DANCE				= 22,
		MAGICSORT_CALLPET			= 23,
		MAGICSORT_VAMPIRE			= 24,
		MAGICSORT_INSTEAD			= 25,
		MAGICSORT_DECLIFE			= 26,
		MAGICSORT_GROUNDSTING		= 27,
		MAGICSORT_REBORN			= 28,
		MAGICSORT_TEAM_MAGIC		= 29,
		MAGICSORT_BOMB_LOCKALL		= 30,
		MAGICSORT_SORB_SOUL			= 31,
		MAGICSORT_STEAL				= 32,
		MAGICSORT_LINE_PENETRABLE	= 33,

		MAGICSORT_BLAST_THUNDER			= 34,
		MAGICSORT_MULTI_ATTACHSTATUS	= 35,
		MAGICSORT_MULTI_DETACHSTATUS	= 36,
		MAGICSORT_MULTI_CURE			= 37,
		MAGICSORT_STEAL_MONEY			= 38,
		MAGICSORT_KO					= 39,
		MAGICSORT_ESCAPE				= 40,
};

const int	WEAPONMAGIC_OFFSET				= 10000;
const int	WEAPONMAGIC_MIN					= WEAPONMAGIC_OFFSET;
const int	WEAPONMAGIC_MAX					= WEAPONMAGIC_OFFSET+256;
const int	WEAPONMAGIC_LEVEL	= 0;
const int	WEAPONR_MAGICID		= 4200000001;
const int	WEAPONL_MAGICID		= 4200000002;

const int	MAGICDAMAGE_ALT					= 26;
const int	AUTOLEVELUP_EXP					= -1;
const int	DISABLELEVELUP_EXP				= 0;
const int	AUTOMAGICLEVEL_PER_USERLEVEL	= 10;
const int	USERLEVELS_PER_MAGICLEVEL		= 10;

const int	KILLBONUS_PERCENT				= 5;
const int	HAVETUTORBONUS_PERCENT			= 10;
const int	WITHTUTORBONUS_PERCENT			= 20;

const int	MAGIC_DELAY						= 1000;
const int	MAGICTYPE_MULTISHOT				= 2006;
const int	MAGICTYPE_CARRIONVINE			= 1503;
const int	MAGIC_DECDELAY_PER_LEVEL		= 100;
const int	RANDOMTRANS_TRY_TIMES			= 10;
const int	DISPATCHXP_NUMBER				= 20;
const int	COLLIDE_POWER_PERCENT			= 80;
const int	COLLIDE_SHIELD_DURABILITY		= 3;
const int	LINE_WEAPON_DURABILITY			= 2;
const int	MAX_SERIALCUTSIZE				= 10;
const int	AWARDEXP_BY_TIMES				= 1;
const int	AUTO_MAGIC_DELAY_PERCENT		= 150;
const int	BOW_SUBTYPE						= 500;
const int	POISON_MAGIC_TYPE				= 1501;
const int	DEFAULT_MAGIC_FAN				= 120;

const int	MAGIC_KO_LIFE_PERCENT			= 15;
const int	MAGIC_ESCAPE_LIFE_PERCENT		= 15;

typedef	CGameData<MAGICDATA, szMagicTable, szID>	CMagicDataBase;
class	CMagicData : public IMagicData
{
protected:
	CMagicData()			{ m_pData = NULL; }
	virtual ~CMagicData();
public:
	static IMagicData* CreateNew()		{ return new CMagicData; }
	virtual void	ReleaseByOwner()	{ delete this; }
	virtual bool	Create(IRecordset* pRecordset);
	virtual bool	Create(IRecordset* pDefaultRecord, OBJID idNewKey);
	virtual bool	Create(ST_MAGIC_DATA* pMagicData);
	virtual int		GetInt(MAGICDATA nDataName);
	virtual void	SetInt(MAGICDATA idx, int nData);
	virtual bool	FindType();

	virtual OBJID	GetID()				{ CHECKF(m_pData); return m_pData->GetID(); }
	virtual bool	Update()			{ CHECKF(m_pData); return m_pData->Update(); }
	virtual void	ClearUpdateFlags()	{ CHECK(m_pData); m_pData->ClearUpdateFlags(); }
	virtual OBJID	InsertRecord()		{ CHECKF(m_pData); return m_pData->InsertRecord(); }
	virtual bool	DeleteRecord()		{ CHECKF(m_pData); return m_pData->DeleteRecord(); }
		
protected:
	CMagicDataBase*	m_pData;

protected:
	MYHEAP_DECLARATION(s_heap)
};

typedef	ISingleObjSet2<IMagicData>		IMagicSet;
typedef	CSingleObjSet2<IMagicData>		CMagicSet;

struct MagicInfoStruct
{
	OBJID	id;
	OBJID	idOwner;
	int		nType;
	int		nLevel;
	DWORD	dwExp;
};

enum
{
	TYPE_MAGIC		= 0,
	TYPE_XPSKILL	= 1,
	TYPE_KONGFU		= 2,
};

enum
{
	MAGICSTATE_NONE		= 0,
	MAGICSTATE_INTONE	= 1,
	MAGICSTATE_LAUNCH	= 2,
	MAGICSTATE_DELAY	= 3,
};

enum AUTO_ACTIVE{
	AUTOACTIVE_KILL			= 0x01,
	AUTOACTIVE_FOREVER		= 0x02,
	AUTOACTIVE_RANDOM		= 0x04,
	AUTOACTIVE_HIDDEN		= 0x08,
	AUTOACTIVE_EXPDISABLE	= 0x10,
	AUTOACTIVE_TASKUPLEV	= 0x20,
};

enum THROW_WEAPON{
	THROW_WERPONR_TARGET			= 1,
};

inline bool		IsWeaponMagic(int nType)			{ return nType >= WEAPONMAGIC_MIN && nType < WEAPONMAGIC_MAX; }
inline int		MagicType(int idx)					{ int nType = idx + WEAPONMAGIC_OFFSET; CHECKF(IsWeaponMagic(nType)); return nType; }
inline OBJID	POSITION2MAGIC_ID(int nPosition)	{ if(nPosition == ITEMPOSITION_WEAPONR) return WEAPONR_MAGICID; else return WEAPONL_MAGICID; }
void	DDALine(int x0, int y0, int x1, int y1, int nRange, vector<POINT>& vctPoint);

class CMagic  
{
protected:
	CMagic(PROCESS_ID idProcess, IRole* pRole);
	virtual ~CMagic();

private:
	CMagic() { m_bAutoAttack = false;}

public:
	static CMagic* CreateNew(PROCESS_ID idProcess, IRole* pRole);
	ULONG	ReleaseByOwner()	{ delete this; return 0; }
	void	OnTimer(DWORD tCurr);

public:
	bool	CreateAll();
	bool	SendInfoToClient();

public:
	bool	SaveInfo();
	bool	GetInfoByIndex(MagicInfoStruct* pInfo, int idx);
	bool	AppendMagic(const MagicInfoStruct* pInfo);

public:
	IMagicSet*	QuerySet()		{ CHECKF(m_setData); return m_setData; }
	bool		MagicAttack(int nType, OBJID idTarget, int x, int y, UCHAR ucAutoActive = 0);
	bool		AbortMagic(bool bSynchro=false);
	void		OwnerUpLevel(int nOwnerLev);

	bool		AutoLearnMagic();
	
	void		UserWeaponSkillUpLevel(int nWeaponSkillType, int nWeaponSkillLevel);
	bool		AutoLearnWeaponSkill(int nWeaponSkillType, int nWeaponSkillLevel, int nWeaponSkillExp=0);
	bool		UserKillTarget(IRole* pTarget);
	bool		AutoAttackTarget(IRole* pTarget);
	IMagicData*	FindMagic(int nType);
	int			GetExtendAtkRange	(CItem* pWeaponR, CItem* pWeaponL);
	bool		AwardExp(int nType, int nBattleExp, int nExp);
	bool		AwardExp(int nBattleExp, int nExp = AWARDEXP_BY_TIMES, bool bIgnoreFlag=false);
	void		BreakAutoAttack();
	void		DebugReloadAll(){
					for(int i = 0; i < m_setData->GetAmount(); i++)
						m_setData->GetObjByIndex(i)->FindType();
				}

	bool		IsIntone()		{ return m_nMagicState == MAGICSTATE_INTONE; }
	bool		IsInLaunch()	{ return m_nMagicState == MAGICSTATE_LAUNCH; }
	bool		IsActive()		{ return (m_nMagicState != MAGICSTATE_NONE); }

public:
	static CMagicTypeData*	FindMagicType(int nType, int nLevel);
	static int 	CalcMagicPower(IRole* pAtker, IRole* pTarget, int* pAdjustAtk=0);

protected:
	bool		AwardExpOfLife(IRole* pRole, int nLoseLife, BOOL bMagicRecruit=false);
	void		ShowMiss();
	int			Attack(int nType, IRole* pRole);
	int			Attack(int nType, int x, int y);
	int			Launch();
	bool		UpLevel(bool bSynchro = true);
	bool		CheckCondition(IMagicData* pData, OBJID idTarget, int x, int y);
	bool		CheckCrime(const vector<IRole*>* pSet);
	bool		CheckCrime(IRole* pRole);

	bool		LockTarget(bool bLock);
	bool		AdjustPosByTrack(int nStepIndex, bool bAtkerPenetrable=false, bool bTargetPenetrable=false);

	bool		CheckProfession(DWORD dwProf, DWORD dwNeedProf);

protected:
	bool		CheckAwardExpEnable(DWORD dwProf);
	void		OtherMemberAwardExp(IRole* pTarget, int nRawExp);

public:
	enum { HIT_BY_MAGIC, HIT_BY_WEAPON, HIT_BY_ITEM };
	bool		IsImmunity(IRole* pRole);
	int			HitByMagic();
	bool		HitByWeapon();
	int			GetDieMode();
	bool		IsKeepBow()						{ return false; }
	int			GetPower(int nStepIndex = -1);
	
public:
	bool		CheckType(int nType);
	bool		CheckLevel(int nType, int nLevel);
	bool	CheckFull			(int nType, int nLevel);
	bool		UpLevelByTask(int nType);

public:
	void		ResetDelay();
	OBJID		LearnMagic(int nType, int nLevel=0, bool bSaveMagic=true);
	bool		UnlearnMagic(int nType, bool bDrop);
	bool		EquipWeaponMagic(OBJID idMagic, int nType, int nLevel);
	bool		UnequipWeaponMagic(OBJID idMagic);

protected:
	bool		ProcessAttack();
	bool		ProcessAtkStatus();
	bool		ProcessRecruit();
	bool		ProcessCross();
	bool		ProcessLine();
	bool		ProcessFan();
	bool		ProcessBomb();
	bool		ProcessBombLockAll();
	bool		ProcessSquare();
	bool		ProcessAttach();
	bool		ProcessDetach();
	bool		ProcessJumpAttackFaild(int x, int y);
	bool		ProcessJumpAtk();
	bool		ProcessRandomTrans();
	bool		ProcessDispatchXP();
	bool		ProcessCollideFail(int x, int y, int nDir);
	bool		ProcessCollide();
	bool		ProcessSerialCut();
	bool		ProcessCallTeamMember();
	bool		ProcessRecordTransSpell();
	bool		ProcessTransform();
	bool		ProcessAddMana();
	bool		ProcessLayTrap();
	bool		ProcessCallPet();
	bool		ProcessDecLife();
	bool		ProcessGroundSting();
	bool		ProcessReborn();
	bool		ProcessSorbSoul();
	bool		ProcessSteal();

	bool		ProcessBlastThunder();
	bool		ProcessMultiAttach();
	bool		ProcessMultiDetach();
	bool		ProcessMultiCure();
	bool		ProcessStealMoney();
	bool		ProcessKO();
	bool		ProcessEscape();

	typedef std::vector<IRole*>	ROLE_SET;
	enum { LOCK_NONE, LOCK_ONE, LOCK_ALL };
	bool		CollectTargetSet_Bomb(ROLE_SET& setRole, POINT& pos, int nLockType=LOCK_NONE);
	bool		CollectTargetSet_Team(ROLE_SET& setRole);

protected:
	static OBJID	SpawnMagicID()						{ return InterlockedIncrement(&m_lockNextID); }

protected:
	IMagicSet*		m_setData;

protected:
	IMagicData*		m_pMagic;
	OBJID			m_idTarget;
	POINT			m_pos;
	int				m_nData;
	bool			m_bAutoAttack;
	int				m_nRawDelay;
	int				m_nDelay;

	int				m_nMagicState;

	CTimeOutMS		m_tIntone;
	CTimeOutMS		m_tApply;
	int				m_nApplyTimes;
	CTimeOutMS		m_tDelay;

	vector<OBJID>	m_setTargetLocked;
	bool			m_bTargetLocked;

private:
	OBJID			m_cheatTargetID;
	int				m_cheatCount;

public:
	BOOL HaveXpMagic();

protected:
	PROCESS_ID		m_idProcess;
	IRole*			m_pOwner;
	static long		m_lockNextID;
	MYHEAP_DECLARATION(s_heap)
};

#endif
