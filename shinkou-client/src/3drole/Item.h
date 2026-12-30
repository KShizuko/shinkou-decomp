#ifndef _ITEM_H
#define _ITEM_H

#include "basefunc.h"
#include "ItemData.h"
#include "3DSimpleObj.h"
#include "2DMapItem.h"

const int _ARROW	=	170001;
const int _DART		=	171001;

const int _NOT_MONOPOLY_NOT_DISAPPEAR	=	0;
const int _MONOPOLY_NOT_DISAPPEAR		=	2;
const int _MONOPOLY_DISAPPEAR			=	3;

const int _MAX_EQUIPMENT				=	11;

const int	ITEMPOSITION_BACKPACK	=	0;
const int	ITEMPOSITION_HELMET		=	1;
const int	ITEMPOSITION_NECKLACE	=	2;
const int	ITEMPOSITION_ARMOR		=	3;
const int	ITEMPOSITION_WEAPONR	=	4;
const int	ITEMPOSITION_WEAPONL	=	5;
const int	ITEMPOSITION_RINGR		=	6;
const int	ITEMPOSITION_TREASURE	=	7;
const int	ITEMPOSITION_SHOES		=	8;
const int	ITEMPOSITION_MOUNT		=	9;
const int	ITEMPOSITION_SPRITE		=	10;
const int ITEMPOSITION_MANTLE		=	11;

const int	ITEMSORT_INVALID				=	-1;
const int	ITEMSORT_EXPEND					=	0;
const int	ITEMSORT_HELMET					=	1;
const int	ITEMSORT_NECKLACE				=	2;
const int	ITEMSORT_ARMOR					=	3;
const int	ITEMSORT_WEAPON_SINGLE_HAND		=	4;
const int	ITEMSORT_WEAPON_DOUBLE_HAND		=	5;
const int	ITEMSORT_SHIELD					=	6;
const int	ITEMSORT_RING					=	7;
const int	ITEMSORT_SHOES					=	8;
const int	ITEMSORT_OTHER					=	9;
const int	ITEMSORT_MOUNT					=	10;
const int	ITEMSORT_SPRITE					=	11;

const int	ITEMTYPEMONEY_MIN			= 1090000;
const int	ITEMTYPEMONEY_MAX			= 1091020;

const int	OTHER_GEM					=	00000;
const int	OTHER_TASKITEM				=	10000;
const int	OTHER_ACTIONITEM			=	20000;

const int	EXPEND_INVALID				=	-1;
const int	EXPEND_MEDICINE				=	00000;
const int	EXPEND_POISON				=	10000;
const int	EXPEND_DART					=	20000;
const int	EXPEND_BOOK					=	30000;
const int	EXPEND_ARROW				=	50000;
const int	EXPEND_SPELL				=	60000;

const int	DWEAPON_BOW					=	00000;
enum
{
	_ITEM_STATUS_NONE			=	0,
	_ITEM_STATUS_NOT_IDENT		=	1,
	_ITEM_STATUS_CANNOT_REPAIR	=	2,
	_ITEM_STATUS_NEVER_DAMAGE	=	4,
	_ITEM_STATUS_MAGIC_ADD		=	8,

};

const OBJID MONEYITEM_TYPE = 720000;

class CItem
{
public:
	CItem();
	virtual ~CItem();

	static	CItemData s_ItemData;
	static  int ItemGetSort		(OBJID idType);
	static  int ItemGetSubType	(OBJID idTyep);

protected:
	OBJID			m_idItem;
	OBJID			m_idOwner;
	ItemTypeInfo	m_infoType;
	unsigned char	m_ucPosition;
	DWORD			m_dwSellPrice;
	int				m_nMaxAttackModify;
	int				m_nMinAttackModify;
	int				m_nDefenceModify;
	int				m_nDexterityModify;
	int				m_nDodgeModify;
	int				m_nMagicAttackModify;
	int				m_nMagicDefenceModify;
	C3DSimpleObj	m_obj3DSimpleObj;
	int				m_nFrameIndex;
	unsigned short	m_usPercent;
	unsigned short  m_usOriginalAmount;
	unsigned short  m_usOriginalAmountLimit;
	unsigned char	m_ucItemData;
public:

	BOOL			Create(OBJID idItem, OBJID idItemType);
	void			SetAmount(unsigned short usAmount){m_infoType.usAmount = usAmount;}
	void			SetAmountLimit(unsigned short usAmountLimit){m_infoType.usAmountLimit = usAmountLimit;}
	void			SetGem1(unsigned char ucGem1){m_infoType.ucGem1 = ucGem1;}
	void			SetGem2(unsigned char ucGem2){m_infoType.ucGem2 = ucGem2;}
	void			SetMagic1(unsigned char ucMagic1){m_infoType.ucMagic1 = ucMagic1;}
	void			SetMagic2(unsigned char ucMagic2){m_infoType.ucMagic2 = ucMagic2;}
	void			SetMagic3(unsigned char ucMagic3){m_infoType.ucMagic3 = ucMagic3;}
	void			SetPosition(unsigned char ucPosition){m_ucPosition = ucPosition;}
	void			SetItemData(unsigned char ucData){m_ucItemData = ucData;}

	void			SetStatus(unsigned char ucStatus);
	unsigned char	GetStatus();
	BOOL			TestStatus(unsigned char ucStatus);

	OBJID			GetID(){return m_idItem;}
	int				GetSort();
	int				GetSubType();
	OBJID			GetTypeID(){return m_infoType.uID;}
	char*			GetName(){return m_infoType.szName;}
	unsigned char	GetProfessionRequired(){return m_infoType.ucRequiredProfession;}
	unsigned char	GetWeaponSkillRequired(){return m_infoType.ucRequiredWeaponSkill;}
	unsigned char	GetLevelRequired(){return m_infoType.ucRequiredLevel;}
	unsigned char	GetSexRequried(){return m_infoType.ucRequiredSex;}
	unsigned short	GetForceRequired(){return m_infoType.usRequiredForce;}
	unsigned short	GetSpeedRequired(){return m_infoType.usRequiredSpeed;}
	unsigned short	GetHealthRequired(){return m_infoType.usRequiredHealth;}
	unsigned short	GetSoulRequired(){return m_infoType.usRequiredSoul;}
	unsigned char	GetMonopoly(){return m_infoType.ucMonopoly;}
	unsigned short	GetWeight();
	unsigned int	GetPrice(){return m_infoType.uPrice;}
	unsigned short	GetMaxAttack(){return m_infoType.usMaxAttack;}
	unsigned short	GetMinAttack();
	short			GetDefense(){return m_infoType.usDefense;}
	short			GetDexterity(){return m_infoType.usDexterity;}
	short			GetDodge(){return m_infoType.usDodge;}
	short			GetLife(){return m_infoType.sLife;}
	short			GetMana(){return m_infoType.sMana;}
	unsigned short	GetAmount(){return m_infoType.usAmount;}
	unsigned short	GetOriginalAmountLimit(){return m_usOriginalAmountLimit;}
	unsigned short	GetOriginalAmount(){return m_usOriginalAmount;}

	unsigned short	GetAmountLimit(){return m_infoType.usAmountLimit;}
	unsigned char	GetGem1(){return m_infoType.ucGem1;}
	unsigned char	GetGem2(){return m_infoType.ucGem2;}
	unsigned char	GetMagic1(){return m_infoType.ucMagic1;}
	unsigned char	GetLucky(){return m_infoType.ucMagic2;}
	unsigned char	GetAddition(){return m_infoType.ucMagic3;}
	unsigned char	GetPosition(){return m_ucPosition;}
	DWORD			GetSellPrice();
	DWORD			GetRepairCost();

	DWORD			GetWeaponSkillType();

	int				GetAtkRange () { return m_infoType.usRange; }

	unsigned short	GetMinMagicAttack(){return m_infoType.usDexterity;}
	unsigned short	GetMaxMagicAttack(){return m_infoType.usMagicAttack;}
	unsigned short	GetSoul(){return m_infoType.usDodge;}
	unsigned short	GetMagicDefence();
	unsigned short  GetAttackSpeed(){return m_infoType.usAttackSpeed;}

	enum {TREASURE_DRAGONBALL=1088000, TREASURE_SHOOTINGSTAR=1088001,TREASURE_SOULSTONE=1037150};

	BOOL	IsDragonBall(void)		{ return (TREASURE_DRAGONBALL == GetTypeID()); }
	BOOL	IsShootingStar(void)	{ return (TREASURE_SHOOTINGSTAR == GetTypeID()); }
	BOOL	IsSoulStone(void)		{return (TREASURE_SOULSTONE == GetTypeID()); }

	enum {SOULSTONE_ALIVE=1033020,SOULSTONE_IMPROVE=1033030};
	BOOL	IsAliveSoulStone(void)   {return (SOULSTONE_ALIVE == GetTypeID()); }
	BOOL	IsImproveSoulStone(void) {return (SOULSTONE_IMPROVE == GetTypeID()); }

	char*	GetDesc();

	BOOL	IsActionItem(void)	{ return ITEMSORT_OTHER == GetSort() && OTHER_ACTIONITEM == GetSubType(); }
	BOOL	IsTaskItem	(void)	{ return ITEMSORT_OTHER == GetSort() && OTHER_TASKITEM == GetSubType(); }
	BOOL	IsMonopolyItem(void) {return this->GetMonopoly() == _MONOPOLY_NOT_DISAPPEAR || this->GetMonopoly() == _MONOPOLY_DISAPPEAR; }
	BOOL	IsGem		(void)	{ return ITEMSORT_OTHER == GetSort() && OTHER_GEM == GetSubType(); }
	BOOL	IsArrow		(void)	{ return ITEMSORT_EXPEND == GetSort() && EXPEND_ARROW == GetSubType(); }
	BOOL	IsBow		(void)	{ return ITEMSORT_WEAPON_DOUBLE_HAND == GetSort() && DWEAPON_BOW == GetSubType(); }

	BOOL    IsMoneyItem(){ return GetTypeID () == MONEYITEM_TYPE;}

	void	SetBoothSellPrice(DWORD dwPrice);
	DWORD	GetBoothSellPrice();
	void	SetOwnerID(OBJID idOwner);
	OBJID	GetOwnerID(){return m_idOwner;}

	int		GetMaxAttackModify(){return m_nMaxAttackModify;}
	int		GetMinAttackModify(){return m_nMinAttackModify;}
	int		GetDefenceModify(){return m_nDefenceModify;}
	int		GetDexterityModify(){return m_nDexterityModify;}
	int		GetDodgeModify(){return m_nDodgeModify;}
	int		GetMagicAttackModify(){return m_nMagicAttackModify;}
	int		GetMagicDefenceModify(){return m_nMagicDefenceModify;}
	int		GetQuality(void);
	static	BOOL	IsNonsuchItem(OBJID idItemType);

	BOOL	IsComposeItem();
	void	Show(int nScrX, int nScrY, BOOL bAnimate, BOOL bScale);
	BOOL	IsSprite();
	DWORD	GetSpriteExp();
	DWORD	GetSpriteNextExp();
	int		GetIdentCost();
};

#include <deque>
using namespace std;
typedef deque<CItem*>DEQUE_ITEM;

#endif
