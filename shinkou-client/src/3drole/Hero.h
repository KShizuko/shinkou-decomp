#if !defined(AFX_HERO_H__E1E1F17C_8E9A_439A_B54A_E7A6D3213111__INCLUDED_)
#define AFX_HERO_H__E1E1F17C_8E9A_439A_B54A_E7A6D3213111__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetworkDef.h"
#include "Player.h"
#include "Pet.h"
#include "Friend.h"
#include "Enemy.h"
#include "Item.h"
#include "Trade.h"
#include "Package.h"
#include "Bank.h"
#include "XpCounterDown.h"
#include "WeaponSkill.h"
#include "TaskDialog.h"
#include "Team.h"
#include "Professional.h"
#include "Magic.h"
#include "MyTimer.h"
#include "ImageString.h"
#include "Booth.h"
#include "BoothManager.h"
#include "Bulletin.h"
#include "Dummy.h"
#include "DiceManager.h"
#include "Check.h"
#include <list>
const int _MAGIC_DECDELAY_PER_LEVEL		= 100;
const int _MAGIC_DELAY					= 600;

const int _MAX_FRIEND_AMOUNT	= 50;
const int _MAX_HEROITEM			= 56;
const int _POWERCOST_JUMP		= 10;

enum {_DEL_PT = false, _DEL_OBJ = true};

enum {PKMODE_FREE=0, PKMODE_MONSTERONLY, PKMODE_TMEXCLUDE, PKMODE_ARRESTMENT, PKMODE_SYNDICATE};

enum {REJECT_FRIEND=0, REJECT_TRADE=1, REJECT_TEAM=2, REJECT_TEACHER =3 ,REJECT_STUDENT = 4};

#include <deque>
typedef deque<char*> DEQUE_STRING;

typedef struct
{
	int		ucRank;
	BOOL	bOnLine;
	DWORD	dwUnknown;
	char	szProffer[_MAX_NAMESIZE];
	char	szName[_MAX_NAMESIZE];
	char	szRank[_MAX_NAMESIZE];
}SynMemberInfo;
typedef deque<SynMemberInfo*> DEQUE_SYNMEMBER;

const int _LEVELEXP_AMOUNT = 129;

typedef struct
{
	OBJID			idStudent;
	char			szName[_MAX_NAMESIZE];
	DWORD			dwLevel;
	DWORD			dwFace;
	DWORD			dwBody;
	DWORD			dwOnline;
	unsigned char	ucNobility;
	unsigned short	usMercenaryExp;
	unsigned char	ucMercenaryLevel;
	char			szMate[_MAX_NAMESIZE];
	char			szSyndicate[_MAX_NAMESIZE];
	unsigned char	ucOther;
} StudentInfo;

class CHero : public CPlayer
{
public:
	CHero();
	virtual ~CHero();

	void	Init	(void);
	void	Reset	(void);

public:
	void	Walk			(int nPosX, int nPosY);
	void	Run				(int nPosX, int nPosY);
	void	Direction		(int nPosX, int nPosY);
	void	Reject			(int nType);

	void	TeamFollow		();

	void	Emotion			(int nEmotionType, CPlayer* pTarget=NULL);
	void	Stop			(void);

	void	DeleteRole		(void);

	void	SetAlignPos(int nPosX, int nPosY);
	CMyPos	GetAlignPos(void)	{return m_posAlign;}

	DWORD	SetCommand		(CCommand* pCommand);
	BOOL	ProcessCommand	();

	OBJID	m_idAccount;

public:
	BOOL	ProcessChgMap	(void);

	void	Process(void* pInfo);
	void	Show	(void* pInfo);
	void	ShowXp	(void);

public:
	void	Talk			(CPlayer* pTarget, const char* pszWords, const char* pszEmotion=NULL, DWORD dwColor=0xffffff, unsigned short unAttribute=_TXTATR_NORMAL, unsigned short unStyle=_TXT_NORMAL);
	void	Talk			(const char* pszTarget, const char* pszWords, const char* pszEmotion=NULL, DWORD dwColor=0xffffff, unsigned short unAttribute=_TXTATR_NORMAL, unsigned short unStyle=_TXT_NORMAL);

private:
	DWORD	m_dwLastTalk;
	OBJID	m_idDialogPara;

public:
	void	Mine	(void);
	BOOL	IsMiner		(void);

public:

	void	EmbedGem	(OBJID idItem, OBJID idGem, int nPos);
	void	TakeOutGem	(OBJID idItem, int nPos);

	BOOL	SplitItem	(OBJID idItem, int nAmount);
	void	IdentItem	(OBJID idItem);
	BOOL	SendDataArray(OBJID id0, OBJID id1, OBJID id2, OBJID id3, OBJID id4);

public:
	void	AllotPoint(int nForce, int nSpeed, int nHealth, int nSoul);
	void	DoLevelUp();
	DWORD	GetNextLevelExp();

private:
	CMyPos	m_posAlign;
	DWORD	m_dwMoney;
	DWORD	m_dwAutoAllot;
	DWORD	m_dwKoXpAdd;
	DWORD	m_dwTimeAction72;
	DWORD	m_dwLifeForeCast;
	DWORD	m_dwLastLifeSync;
	OBJID	m_idTaskDialog;
	BOOL	m_bTaskDialogOpen;
	BOOL	m_bTradeLeft;
	BOOL	m_bShopLeft;
	BOOL	m_bShowHpBar;
	DWORD	m_dwReserved0;
	DWORD	m_dwReserved1[5];
public:
	void	OpenHpBar(){m_bShowHpBar = true;}
	void	CloseHpBar(){m_bShowHpBar = false;}
	BOOL	IsShowLife(){return m_bShowHpBar;}
public:
	DWORD	GetKoXpAdd(){return m_dwKoXpAdd;}
	void	SetKoXpAdd(DWORD dwKoXpAdd){m_dwKoXpAdd = dwKoXpAdd;}

public:
	void	LockAttack		(CPlayer* pTarget, BOOL bForced=false, BOOL bMove = true);
	void	CutMeat			(CPlayer* pTarget, BOOL bForced=false);
	void	StopCutMeat		();
	void	SetCutMeat		();
	BOOL	CanCutMeat		();
	BOOL	IsPM			();

	void	SetLifeForeCast	(DWORD dwLife){m_dwLifeForeCast = dwLife; m_dwLastLifeSync = ::TimeGet();}
	DWORD	GetLifeForeCast	(){return m_dwLifeForeCast;}
	void	ProcessLifeForeCast();
	virtual void	SetData(DWORD dwDataType, DWORD dwData);

	BOOL	m_bFirstAtk;

public:
	enum {XPFULL_TIME = 20000,KILLAWARD_XPTIME = 0};

	void	ResetXpFullTime();
	BOOL	AddXp(int nXp);
	void	ProcessXp	(void);

private:
	CXpCounterDown	m_objXpCounterDown;
	DWORD	m_dwXpStartTime;
	CMyTimer	m_tmXpAdd;
public:
	void	AddKoCount	();

	enum {KILL_AWARD_SPSOLDIER = 800, KILL_AWARD_TORNADO = 1000};

	DWORD	m_dwSuperSoldierBegin;
	DWORD	m_dwSuperSoldierBeginCopy;
	DWORD	m_dwKoCount;
	DWORD	m_dwKoScale;
public:
	void	ProcessReborn	(void);
	DWORD	m_timeDie, m_timeGhost;
private:
	DWORD	m_dwTimeSynWarReportLastFlash;
public:
	void	SynContribute	(DWORD dwMoney);
	int		GetSynWarReportAmount ();
	char*	GetSynWarReportLine(int nIndex);
	void	ClearSynWarReport();
	void	AddSynWarReport(char* pszLine);
	void	ShowSynWarReport();
	void	UniteSubSyn(OBJID idSource, OBJID idTarget);
	void	QuerySynMember(char* pszName);
private:
	DEQUE_STRING m_dequeSynWarReport;
public:
	void	Court			(CPlayer* pTarget);
	void	Marriage		(CPlayer* pTarget);
	void	Divorce			(CPlayer* pTarget);
public:
	CItem*	GetItem			(OBJID id, BOOL bExcludeEquipment = true);
	BOOL	AddItem			(CItem* pItem);
	int		GetItemAmount	()	{return (int)m_dequeItem.size();}
	CItem*	GetItemByIndex	(UINT uIndex);
	BOOL	DelItem			(OBJID id, BOOL bDelete=_DEL_PT);
	void	ClearItem		(void);
	DWORD	GetCarryingCapacity	();
	DWORD	GetItemTotalWeight	();
	BOOL	TryItem			(CItem* pItem);
	BOOL	TryItem			(OBJID idItem, int nPosition);
	BOOL	UseItem			(OBJID id);
	void	RepairItem		(OBJID id);
	void	SellItem		(OBJID id);
	void	BuyItem			(OBJID idType, DWORD dwData = 0);
	BOOL	DropItem		(OBJID id, int x, int y);
	void	PickUpItem		(OBJID id, int x, int y);
	DWORD	GetMoney(){return m_dwMoney;}
	void	SetMoney(DWORD dwMoney){m_dwMoney = dwMoney;}
private:
	DEQUE_ITEM	m_dequeItem;
public:
	CItem*	GetEquipment(int nPosition)	{ MYASSERT(nPosition-1>=0 && nPosition-1<_MAX_EQUIPMENT); return m_pEquipment[nPosition-1]; }
	void	SetEquipment(int nPosition, CItem* pItem);

	BOOL	EquipItem	(int nPosition, OBJID idItem);
	BOOL	UnequipItem	(int nPosition, DWORD dwData = 0);

	CItem*	SearchEquipment	(OBJID idItem);

private:
	CItem*	m_pEquipment[_MAX_EQUIPMENT];

public:
	DWORD	GetMaxAtk();
	DWORD	GetMinAtk();
	DWORD	GetDef();
	DWORD	GetMagicDef();
	DWORD	GetMaxMagicAtk();
	DWORD	GetMinMagicAtk();
	DWORD	GetAdditionAtk();
	DWORD	GetAdditionDef();
	DWORD	GetAdditionMAtk();
	DWORD	GetAdditionMDef();
	DWORD	GetSoul();
	DWORD	GetOriginalSoul();
	DWORD	GetAdditionalSoul();

	DWORD	GetMaxLife();
	DWORD	GetMaxMana();

	void	SetAutoAllot(DWORD dwAutoAllot){m_dwAutoAllot = dwAutoAllot;}
	DWORD	GetAutoAllot(void) {return m_dwAutoAllot;}

	DWORD	m_dwNobility;
	DWORD   m_dwMetempsychosis;

	int		GetAtkRange	(void);

private:
	DEQUE_FRIEND		m_setFriend;
	OBJID				m_idFriendQuery;
	DWORD				m_dwFriendBeginQuery;
	BOOL				m_bFriendQueryBusy;
	BOOL				m_bFriendQueryReturn;
	OBJID				m_idFriendLastApply;
	char				m_szFriendLastApplyInfo[256];
	char				m_szFriendLastAcceptInfo[256];
	char				m_szNameFriendLastAccept[16];
public:
	BOOL	AddFriend		(CFriend* pFriend);
	BOOL	DelFriend		(OBJID id);
	void	QueryFriend	(OBJID id);
	void	ProcessFriend();
	void	QueryFriendReturn(){m_bFriendQueryReturn = true;}
	OBJID	GetCurrentQueryFriendID(){return m_idFriendQuery;}
	void ClearFriendList();

	BOOL MakeFriend		(OBJID id);
	BOOL BreakOffFriend	(OBJID id);

	int  GetFriendAmount();
	CFriend* GetFriend	(OBJID id);
	CFriend* GetFriendByIndex	(int nIndex);
	CFriend* GetFriendByName	(const char* pszName);
	void LeaveWords2Friend(OBJID idFriend, char* pszWords);
	OBJID	GetIdFriendLastApply();
	void	SetIdFriendLastApply(OBJID id);
	const   char*	GetFriendLastApplyInfo();
	void	SetFriendLastApplyInfo(const char* pszInfo);
	const	char*	GetFriendLastAcceptInfo();
	void	SetFriendLastAcceptInfo(const char* pszInfo);
	const	char*	GetNameFriendLastApply(){return m_szNameFriendLastAccept;}
	void	SetNameFriendLastApply(char* pszName)
				{if(pszName && strlen(pszName) < _MAX_NAMESIZE) strcpy(m_szNameFriendLastAccept, pszName);}

private:
	DEQUE_ENEMY			m_setEnemy;
	OBJID				m_idEnemyQuery;
	DWORD				m_dwEnemyBeginQuery;
	BOOL				m_bEnemyQueryBusy;
	BOOL				m_bEnemyQueryReturn;
public:
	BOOL	AddEnemy		(CEnemy* pEnemy);
	BOOL	DelEnemy		(OBJID id, BOOL bSendMsg = true);
	void	QueryEnemy		(OBJID id);
	void	ProcessEnemy	();
	void	QueryEnemyReturn(){m_bEnemyQueryReturn = true;}
	OBJID	GetCurrentQueryEnemyID(){return m_idEnemyQuery;}
	void	ClearEnemyList();

	int			GetEnemyAmount();
	CEnemy*	GetEnemy(OBJID id);
	CEnemy*	GetEnemyByIndex	(int nIndex);
	CEnemy*	GetEnemyByName	(const char* pszName);

public:
	void	CloseTrade(BOOL	bSuc);
	void	OpenTrade(OBJID idPlayer);
	BOOL	IsTradeActive();

	DWORD	GetHeroTradeMoney();
	DWORD	GetPlayerTradeMoney();
	CItem*	GetHeroTradeItemByIndex(int nIndex);
	CItem*	GetPlayerTradeItemByIndex(int nIndex);
	int		GetHeroTradeItemAmount();
	int		GetPlayerTradeItemAmount();
	char*	GetPlayerTradeName();
	char*	GetApplyTradeName();

	void	SetPlayerTradeMoney(DWORD dwMoney);
	void	SetHeroTradeMoney(DWORD dwMoney);
	void	AddHeroTradeMoney(DWORD dwMoney);
	void	AddHeroTradeItem(CItem* pItem);
	void	AddPlayerTradeItem(CItem* pItem);
	void	TradePlayerAgree();
	void	AddApply(OBJID idPlayer);
	void	AddItemFalse(OBJID idItem);

	void	ApplyTrade(CPlayer* pPlayer);
	void	AcceptTrade();
	void	AgreeTrade();
	void	QuitTrade();

public:
	void	OpenPackage(OBJID idPackage, int nType);
	int		GetPackageItemAmount();
	CItem*	GetPackageItemByIndex(int nIndex);
	void	AddPackageItem(CItem* pItem);
	int		GetPackageMaxItemAmount();
	void	QueryPackage();
	void	CheckInItem(OBJID idItem, UCHAR ucData);
	void	CheckOutItem(OBJID idItem, UCHAR ucData);
	int		GetPackageType()	{return m_objPackage.GetType();}
	void	ResetPackage();
	void	DelPackageItem(OBJID idItem);

public:
	void	DrawMoney		(DWORD dwMoney);
	void	SaveMoney		(DWORD dwMoney);
	DWORD	GetSavedMoney	();
	void	SetSavedMoney	(DWORD dwMoney);
	void	QueryMoney		();
	void	OpenBank		(OBJID idBank);
	void	CloseBank		();
	BOOL	DropMoney		(DWORD dwMoney, int x, int y);

public:
	int				GetTaskDialogLineAmount();
	TaskDialogLine*	GetTaskDialogLineByIndex(int nIndex);
	void			AddTaskDialogLine(TaskDialogLine* pLine);
	void			AnswerTaskDialog(int nIndex, char* pszEdit);
	void			CreateTaskDialog();

	void			ActiveNpc(OBJID idNpc);
	void			SetTaskDialogID(OBJID idDialog){m_idTaskDialog = idDialog;}
	OBJID			GetTaskDialogID(){return m_idTaskDialog;}
public:
	void	SetLastDialogPara(OBJID idDialog){m_idDialogPara = idDialog;}
	OBJID	GetLastDialogPara(){return m_idDialogPara;}
public:
	virtual void	ReplaceStatus	(DWORD dwStatus);

private:
	CMyTimer		m_tmNameAlert;

private:
	int		m_nPkMode;

public:
	void	SetPkMode(int nPkMode, BOOL bSubmit = true);
	int	GetPkMode(){return m_nPkMode;}
private:
	BOOL	CanPk	(CPlayer* pTarget);

private:
	CProfessional		m_objProfessional;
	CTeam				m_objTeam;
	DWORD				m_dwLastQueryTeamLeader;

	CTrade				m_objTrade;
	CPackage			m_objPackage;
	CBank				m_objBank;
	CTaskDialog			m_objTaskDialog;
	DEQUE_WEAPONSKILL	m_setSingleHandWeaponSkill;
	DEQUE_WEAPONSKILL	m_setDoubleHandWeaponSkill;
	DEQUE_WEAPONSKILL	m_setOtherWeaponSkill;
	DWORD				m_setLevelExp[_LEVELEXP_AMOUNT];

	VECTOR_MAGIC		m_setMagic;

	DWORD				m_dwMagicAttackBegin;
	DWORD				m_dwMagicAttackBusy;
	BOOL				m_bMagicAttackBusy;
private:
	void			DestroyWeaponSkill();
	CWeaponSkill*	GetWeaponSkillByType(DEQUE_WEAPONSKILL& setSkill, int nType);
	void			AddNewWeaponSkill(DEQUE_WEAPONSKILL& setSkill, int nSkillType, DWORD dwLevel, DWORD dwExp);

	void			CreateLevelExp();
public:
	CWeaponSkill*	GetWeaponSkill(int nWeaponSkillType);
	void			AddNewWeaponSkill(int nSkillType, DWORD dwLevel, DWORD dwExp);

public:
	void			TeamCreate();
	void			TeamApplyJion(OBJID idTarget);
	void			TeamLeave();
	void			TeamAcceptInvite();
	void			SetTeamLeaderPos(CMyPos pos)	{ m_objTeam.m_posLeader = pos, m_dwLastQueryTeamLeader = ::TimeGet();}
	DWORD			GetTeamLeaderFlashTime()		{ return m_dwLastQueryTeamLeader;}
	CMyPos			GetTeamLeaderPos(void)			{ return m_objTeam.m_posLeader; }
	void			SetTeamMoneyAccess(BOOL bAccess);
	void			SetTeamItemAccess(BOOL bAccess);
	void			SetTeamGemAccess(BOOL bAccess);
	BOOL			IsTeamClosed(){return m_objTeam.IsTeamClosed();}
	void			TeamInvite(OBJID idTarget);
	void			TeamKickOut(OBJID idTarget);
	void			TeamDismiss();
	void			TeamAgreeApply();
	char*			GetTeamApplyerName();

	void			ClearTeamMember();
	void			SetTeamMemberHp(OBJID idMember, int nHp);
	void			SetTeamMemberMaxHp(OBJID idMember, int nMaxHp);
	int				GetTeamMemberAmount();
	TeamMemberInfo* GetTeamMemberInfo(int nIndex);
	TeamMemberInfo* GetTeamMemberInfoByID(OBJID idMember);
	BOOL			SetTeamLastApply(OBJID idPlayer);
	void			AddTeamMember(TeamMemberInfo* pInfo);
	void			DelTeamMember(OBJID id);
	void			CloseTeam();
	void			OpenTeam();
	BOOL			IsTeamMember(OBJID idPlayer);
	BOOL			IsTeamMember(char* pszPlayer);

	BOOL			IsTeamLeader();
	void			SetTeamMemberFace(OBJID idMember, int nFace);

public:
	char*			GetProfessionalName(DWORD dwIndex);

private:
	int			 m_nHeightCanJump;
	DWORD		 m_dwBeginUseTransformMagicTime;

	DWORD		 m_dwFlyBegin;
	DWORD		 m_dwFlyDuration;

	DWORD		 m_dwTransformBegin;
	DWORD		 m_dwTransformDuration;
	BOOL		 m_bShowAbortTransformDialog;

public:
	void		 BeginFly(DWORD dwMagicType, DWORD dwLevel);
	BOOL		 IsTransform();
	void		 BeginTransForm(DWORD dwMagicType, DWORD dwLevel);
	void		 ProcessAbortTransformDialog();
	void		 AbortTransform();
public:
	void		DestroyMagicSet();
	void		AddMagic(OBJID idMagic, DWORD dwLevel, DWORD dwExp);
	void		StartMagicBusy(DWORD dwDuration);
	void		EndMagicBusy();
	void		ProcessMagicBusy();
	int			GetMagicAmount();
	CMagic*		GetMagicByIndex(int nIndex);
	CMagic*		GetMagic(OBJID idType);

	int			GetXpSkillAmount();
	CMagic*		GetXpSkillByIndex(int nIndex);

	int			GetKongfuAmount();
	CMagic*		GetKongfuByIndex(int nIndex);

	BOOL		IsMagicAttackBusy(void)	{return m_bMagicAttackBusy;}
	void		MagicAttack(OBJID idMagicType, OBJID idPlayer, BOOL bForce=false);
	void		MagicAttack(OBJID idMagicType, CMyPos posTarget);
	DWORD		GetMagicDelay(){return _MAGIC_DELAY - _MAGIC_DECDELAY_PER_LEVEL*this->GetProfessionLevel();}
	void		AbortIntone();
	void		ProcessMagic();
private:
	DWORD		m_dwLastBump;
	DWORD		m_dwRemainTime;
	DWORD		m_dwRemainTimeBegin;

private:
	OBJID		m_idLastSyndicateApply;
	OBJID		m_idLastSyndicate;
	char		m_szSyndicateAnnounce[_MAX_STRING];
	char		m_szActionMessageBox[_MAX_STRING];
	char		m_szSyndicateAnnounceLogin[_MAX_STRING];
	int			m_nSynListIndex;
	DEQUE_SYNMEMBER m_setSyndicateMember;
	SynMemberInfo m_objSynMemberInfo;
	OBJID		m_idLastSynAlly;
	char		m_szLastSynAllyName[_MAX_STRING];

public:
	SynMemberInfo* GetReturnSynMemberInfo(){return &m_objSynMemberInfo;}

	void		QuerySynicateInfo();
	void		SetSynListIndex(int nIndex){m_nSynListIndex = nIndex;}
	void		SetSyndicateRank(DWORD dwRank);
	void		SetLastSyndicateApplyID(OBJID idApply);
	void		SetLastSyndicateID(OBJID idSynDicate);
	OBJID		GetLastSyndicateID();
	OBJID		GetLastSyndicateApplyID()	{ return m_idLastSyndicateApply; }
	void		SyndicateApplyJoin(OBJID idTarget);
	void		SynDicateAcceptJoin();
	void		SyndicateApplyInvite(OBJID idTarget);
	void		SyndicateAcceptInvite();
	void		SetSyndicateAnnounce(char* pszWord, BOOL bSend);
	char*		GetSyndicateAnnounce();
	void		SetSyndicateAnnounceLogin(char* pszWord, BOOL bSend);
	const char*	GetSyndicateAnnounceLogin(){return m_szSyndicateAnnounceLogin;}

	void		QuerySynMemberList(int nIndex);
	int			GetSynMemberAmount();
	SynMemberInfo*	GetSynMemberByIndex(int nIndex);
	void		ClearSynMember();
	void		AddSynMember(char* pszMember);
	BOOL		IsAllEquipmentNonsuch();
	void		SetActionMessage(const char* pszStr);
	char*		GetActionMessage();
	void		SelectMedal(DWORD dwMedalSelect);
	void		SelectHonorTitle(DWORD dwSelectedTitle);
	void		UniteSyn(OBJID idSource, OBJID idTarget);

	OBJID		GetLastSynAlly(){return m_idLastSynAlly;}
	void		SetLastSynAlly(OBJID idSyn){m_idLastSynAlly = idSyn;}
	const char*	GetLastSynAllyName(){return m_szLastSynAllyName;}
	void		SetLastSynAllyName(const char* pszName)
					{if(pszName && strlen(pszName) < _MAX_NAMESIZE) strcpy(m_szLastSynAllyName, pszName);}

public:
	void ReBorn();
	BOOL IsRebornEnable()	{ return (this->IsGhost() && (::TimeGet() - m_timeGhost) > 20000); }

public:
	CDummy  m_objDummy;
	CDummy  m_objPlayerDummy;

public:
	void CreateStatuty();
public:
	CBooth m_objBooth;
	CBoothManager m_objBoothManager;

public:
	CBulletin m_objBulletin;
	void LockBooth(CPlayer* pTarget);
	BOOL CanBooth(CPlayer* pTarget);

public:
	void ChangeFace(int nFace);

private:
	BOOL m_bMousePlayerFixed;
	BOOL n_bMousePlayerTerrain;
public:
	void ProcessMousePlayer();
	void FixMousePlayer();
	void CreateMousePlayer(int nLookType, BOOL bTerrain = false);
	void SetMousePlayerDir(int nDir);
	void PutMousePlayer();
	void DelMousePlayer();
public:
	void DelNpc(OBJID idNpc);

public:
	char m_szWanted[_MAX_NAMESIZE];
	char m_szPoliceWanted[_MAX_NAMESIZE];
public:
	DiceManager m_objDiceManager;
public:
	void ApplyLanding();

private:
	BOOL	m_bChargeUp;
	DWORD	m_dwTimeChargeUp;
	DWORD	m_dwChargeUpTotalTime;

public:
	void BeginChangeUp(OBJID idMagicType, DWORD dwDelay);
	void StopChargeUp();
	void ShowChargeUp();

private:
	BOOL	m_bShowArrow;
public:
	CCheck  m_objCheck;

private:
	OBJID	m_idWhoAttackMe;
	OBJID	m_idMyTarget;
	OBJID	m_idSpecialTarget;
	DWORD	m_idQuestText;
	DWORD	m_dwReserved2;
	vector<OBJID>	m_setPetInfo;
public:
	void	SetIDWhoAttackMe(OBJID id){m_idWhoAttackMe = id; this->FlashLastAttackTime();}
	void	SetIDMyTarget(OBJID id){m_idMyTarget = id;}
	OBJID	GetIDWhoAttackMe(){return m_idWhoAttackMe;}
	OBJID	GetIDMyTarget(){return m_idMyTarget;}
	OBJID	GetSpecialTarget();
	void	AddPet(OBJID idPet);
	void	DelPet(OBJID idPet);
	int		GetCallPetAmount() {return m_setPetInfo.size();}
	void	ClearPet();
	DWORD	GetMonsterNameColor(int nMonsterLevel);
	DWORD	GetRemainTime();
	void	SetRemainTime(DWORD dwSeconds);
	void	SetQuestText(DWORD dwData){m_idQuestText = dwData;}
	DWORD	GetQuestText(){return m_idQuestText;}
	void	SetTaskDialogOpen(BOOL bOpen){m_bTaskDialogOpen = bOpen;}
	BOOL	CheckPet(OBJID idPet);

private:
	StudentInfo	m_infoStudent1;
	StudentInfo	m_infoStudent2;
	StudentInfo	m_infoStudent3;
	StudentInfo	m_infoStudent4;
	StudentInfo	m_infoStudent5;
	StudentInfo	m_infoStudent6;
	char		m_szTeacherName[_MAX_NAMESIZE];
	OBJID		m_idTeacher;
public:
	void	ResetStudentInfo();
	void	GetStudentInfo1(StudentInfo& info);
	void	GetStudentInfo2(StudentInfo& info);
	void	GetStudentInfo3(StudentInfo& info);
	void	GetStudentInfo4(StudentInfo& info);
	void	GetStudentInfo5(StudentInfo& info);
	void	GetStudentInfo6(StudentInfo& info);
	void	SetStudentInfo(StudentInfo info);
	void	GetStudentInfo(StudentInfo& info);
	void	TeacherApply(OBJID idTeacher);
	void	AgreeStudentApply(OBJID idStudent);
	void	AgreeTeacherApply();
	void	QueryStudentInfo(OBJID idStudent);
	void	DismissStudent(OBJID idStudent);
	void	SetTeacher(OBJID idTeacher, const char* pszName)
			{m_idTeacher = idTeacher; if(pszName) strcpy(m_szTeacherName, pszName);}
	OBJID	GetTeacher()	{return m_idTeacher;}
	const char*	GetTeacherName()	{return m_szTeacherName;}
};

extern CHero	g_objHero;
const int Statuary1037[7][3] =
{
	{187, 191, 100},
	{184, 198, 100},
	{194, 188, 100},
	{185, 210, 100},
	{200, 210, 100},
	{206, 204, 100},
	{206, 189, 100}
};
const int Statuary1038[7][3] =
{
	{379, 384, 100},
	{373, 387, 100},
	{382, 378, 100},
	{380, 394, 100},
	{382, 399, 100},
	{389, 385, 100},
	{394, 387, 100}
};

#endif
