#include "basefunc.h"
#include "item.h"
#include "3DRoleData.h"
#include "3DGameMap.h"
#include "Hero.h"

CItemData CItem::s_ItemData;

CItem::CItem()
{
	m_nMaxAttackModify		=0;
	m_nMinAttackModify		=0;
	m_nDefenceModify		=0;
	m_nDexterityModify		=0;
	m_nDodgeModify			=0;
	m_nMagicAttackModify	=0;
	m_nMagicDefenceModify	=0;
	m_nFrameIndex			=0;
}
CItem::~CItem()
{
}
unsigned short	CItem::GetWeight()
{
	if(this->GetTypeID() == _ARROW || this->GetTypeID() == _DART)
		return (this->GetAmount()-1)*m_infoType.usWeight/100 + 1;
	if(this->GetSort() == ITEMSORT_EXPEND)
		return m_infoType.usWeight * m_infoType.usAmount;
	return m_infoType.usWeight;
}

BOOL CItem::Create(OBJID idItem, OBJID idItemType)
{
	if(idItem == ID_NONE || idItemType == ID_NONE)
		return false;

	if(!s_ItemData.GetItemTypeInfo(idItemType, m_infoType))
		return false;
	m_idItem = 	idItem;
	OBJID idMesh = (OBJID)this, idTexture = idItemType;
	unsigned short usData;
	MYASSERT(g_obj3DRoleData.Get3DItem(idItemType, idMesh, idTexture, m_usPercent, usData));
	m_usOriginalAmountLimit = this->GetAmountLimit();
	m_usOriginalAmount = this->GetAmount();

	m_obj3DSimpleObj.Create(idMesh, idTexture);
	return true;
}
int	CItem::GetSort()
{
	return CItem::ItemGetSort(m_infoType.uID);
}
int	CItem::GetSubType()
{
	return CItem::ItemGetSubType(m_infoType.uID);
}
DWORD CItem::GetSellPrice()
{
	if(this->GetAmountLimit() == 0)
		return 0;

	int nAmount = this->GetAmount();
	if (nAmount > this->GetAmountLimit())
		nAmount = this->GetAmountLimit();

		DWORD dwPrice = this->GetPrice();
	dwPrice = dwPrice + MulDiv(dwPrice, this->GetQuality()*5, 100)
				+ MulDiv(dwPrice, (this->GetAddition()/10)*5, 100)
				+ MulDiv(dwPrice, this->GetLucky()*5, 100);
	dwPrice = MulDiv(dwPrice/3, nAmount, this->GetOriginalAmount());

	const int UNIDENT_SALE_FEE = 1;
	if(this->TestStatus(_ITEM_STATUS_NOT_IDENT))
		dwPrice = UNIDENT_SALE_FEE;

	if(this->GetTypeID() == _ARROW || this->GetTypeID() == _DART)
		dwPrice = 0;

	return dwPrice;
}

DWORD CItem::GetRepairCost()
{
	int nRecoverDurability = __max(0,  this->GetAmountLimit() - this->GetAmount());
	int nQuality = this->GetQuality();
	int nAddition = this->GetAddition();
	int nLucky = this->GetLucky();
	int nBase = this->GetPrice() * nRecoverDurability / __max(1, this->GetAmountLimit()) / 10;
	int nRepairCost = nBase;
	if(nQuality > 3)
		nRepairCost = (nQuality - 3 + 1.5) * nBase;
	if(nLucky)
		nRepairCost = (nLucky + 1.5) * nBase + nRepairCost;
	if(nAddition > 30)
		nRepairCost = ((nAddition - 30)/10 + 1.5) * nBase + nRepairCost;
	return __max(0, nRepairCost);
}

DWORD CItem::GetWeaponSkillType ()
{
	if (ITEMSORT_WEAPON_SINGLE_HAND != this->GetSort()
			&& ITEMSORT_WEAPON_DOUBLE_HAND != this->GetSort()
			&& ITEMSORT_SHIELD != this->GetSort())
		return 0;

	return (this->GetTypeID()%1000000)/1000;
}
BOOL CItem::IsComposeItem()
{
	OBJID idType = this->GetTypeID();
	if(idType == 2020013 || idType == 2020003 || idType == 2020011 || idType == 2020001 || idType == 2020002 || idType == 2020014)
		return true;
	return false;
}

int CItem::ItemGetSort (OBJID idType)
{
	int nType = ITEMSORT_INVALID;
	switch((idType%10000000)/100000)
	{
	case 10:
		nType = ITEMSORT_EXPEND;
		break;

	case 1:
		{
			switch((idType%1000000)/10000)
			{
			case 11:
				nType = ITEMSORT_HELMET;
				break;
			case 12:
				nType = ITEMSORT_NECKLACE;
				break;
			case 13:
				nType = ITEMSORT_ARMOR;
				break;
			case 15:
				nType = ITEMSORT_RING;
				break;
			case 16:
				nType = ITEMSORT_SHOES;
				break;
			}
		}
		break;

	case 4:
		nType = ITEMSORT_WEAPON_SINGLE_HAND;
		break;

	case 5:
		nType = ITEMSORT_WEAPON_DOUBLE_HAND;
		break;
	case 6:
		nType = ITEMSORT_MOUNT;
		break;
	case 7:
		nType = ITEMSORT_OTHER;
		break;

	case 9:
		nType = ITEMSORT_SHIELD;
		break;
	case 20:
		if(((idType%1000000)/10000)*10000 == 30000)
			nType = ITEMSORT_SPRITE;
		break;
	}

	return nType;
}

int CItem::ItemGetSubType(OBJID idType)
{
	int nType = EXPEND_INVALID;
	switch((idType%10000000)/100000)
	{
	case 7:
	case 10:
		nType = ((idType%100000)/10000)*10000;
		break;

	case 4:
	case 5:
		nType = ((idType%100000)/1000)*1000;
		break;
	}

	return nType;
}

unsigned short CItem::GetMagicDefence()
{
	return m_infoType.usMagicDefence;
}
char* CItem::GetDesc()
{
	return m_infoType.szDesc;
}
void	CItem::SetBoothSellPrice(DWORD dwPrice)
{
	m_dwSellPrice = dwPrice;
}
DWORD	CItem::GetBoothSellPrice()
{
	return m_dwSellPrice;
}
void	CItem::SetOwnerID(OBJID idOwner)
{
	m_idOwner = idOwner;
}
BOOL	CItem::IsNonsuchItem(OBJID idItemType)
{
	if ((idItemType / 100000 ) < 10 && !( idItemType >= 700000 && idItemType <= 800000) && idItemType%10 == 9)
		return true;
	return false;
}
void	CItem::SetStatus(unsigned char ucStatus)
{
	m_infoType.ucStatus = ucStatus;
}
unsigned char	CItem::GetStatus()
{
	return m_infoType.ucStatus;
}
BOOL	CItem::TestStatus(unsigned char ucStatus)
{
	if ( m_infoType.ucStatus == 0  && ucStatus == 0)
		return true;

	return m_infoType.ucStatus & ucStatus;
}
void	CItem::Show(int nScrX, int nScrY, BOOL bAnimate, BOOL bScale)
{
	int nWorldX, nWorldY;
	g_objGameMap.Screen2World(nScrX, nScrY, nWorldX, nWorldY);
	int nBgX, nBgY;
	g_objGameMap.World2Bg(nWorldX, nWorldY, nBgX, nBgY);
	if(bAnimate)
		m_nFrameIndex ++;
	else
		m_nFrameIndex = 0;
	m_obj3DSimpleObj.Rotate(0, 0, 0);
	m_obj3DSimpleObj.SetFrame(m_nFrameIndex/4);
	if(bScale)
		m_obj3DSimpleObj.SetPos(nBgX, nBgY, 0, 0, m_usPercent*0.01);
	else
		m_obj3DSimpleObj.SetPos(nBgX, nBgY, 0, 0, 1.0f);
	m_obj3DSimpleObj.SetOblique(false);
	m_obj3DSimpleObj.SetLightOffset(0, 300, -300, -1000, 0.8f, 0.1f, 0.1f, 0.1f);
	CMyPos posView;
	g_objGameMap.GetViewPos(posView);
	int nViewportBgX, nViewportBgY;
	g_objGameMap.World2Bg(posView.x, posView.y, nViewportBgX, nViewportBgY);
	m_obj3DSimpleObj.Draw2BG(nViewportBgX, nViewportBgY);
	m_obj3DSimpleObj.ClearMatrix();
}
int	CItem::GetQuality(void)
{
	return (this->GetTypeID()/1000000000)*10 + (this->GetTypeID()%10);
}
BOOL	CItem::IsSprite()
{
	return this->GetSort() == ITEMSORT_SPRITE;
}
DWORD	CItem::GetSpriteExp()
{
	return m_infoType.usAmount;
}
DWORD	CItem::GetSpriteNextExp()
{
	return m_infoType.usMinAttack;
}
unsigned short	CItem::GetMinAttack()
{
	if(this->IsSprite())
		return 0;
	return m_infoType.usMinAttack;
}
int		CItem::GetIdentCost()
{
	int nData = m_infoType.ucRequiredWeaponSkill;
	if(nData <= 3)
		return nData*20 - 20;
	if(nData <= 6)
		return nData*100 - 100;
	if(nData <= 9)
		return (nData + 4)*100;
	return 0;
}
