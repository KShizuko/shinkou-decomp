#include "basefunc.H"
#include "hero.H"
#include "gamemsg.H"
#include "allmsg.H"
#include "GamePlayerSet.h"
#include "Shop.h"
#include "3DGameMap.h"
#include "GameDataSet.h"
#include "NDsound.h"

CItem* CHero::GetItem(OBJID id, BOOL bExcludeEquipment)
{
	int nAmount = m_dequeItem.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CItem* pItem = m_dequeItem[i];
		if(pItem && pItem->GetID() == id)
			return pItem;
	}

	if(!bExcludeEquipment)
	{
		for (int i=0; i<_MAX_EQUIPMENT; i++)
		{
			if(m_pEquipment[i] && m_pEquipment[i]->GetID() == id)
				return m_pEquipment[i];
		}
	}
	return NULL;
}
BOOL CHero::AddItem(CItem* pItem)
{
	if(!pItem)
		return false;
	if(m_dequeItem.size() >= _MAX_HEROITEM)
		return false;
	if(this->GetItem(pItem->GetID()))
		return false;

	m_dequeItem.push_back(pItem);
	return true;
}
CItem* CHero::GetItemByIndex(UINT uIndex)
{
	if(uIndex >= m_dequeItem.size())
		return NULL;
	return m_dequeItem[uIndex];
}

BOOL CHero::DelItem(OBJID id, BOOL bDelete)
{
	int nAmount = m_dequeItem.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CItem* pItem = m_dequeItem[i];
		if(pItem && pItem->GetID() == id)
		{
			m_dequeItem.erase(m_dequeItem.begin() + i);
			if(bDelete)
				SAFE_DELETE(pItem);
			return true;
		}
	}

	int nItemCount = g_objHero.m_objBoothManager.GetItemAmount();
	for(int i = 0; i < nItemCount; i ++)
	{
		CItem* pItem = g_objHero.m_objBoothManager.GetItemByIndex(i);
		if(pItem && pItem->GetID() == id)
		{
			if(bDelete)
				SAFE_DELETE(pItem);
			g_objHero.m_objBoothManager.m_dequeItem.erase(g_objHero.m_objBoothManager.m_dequeItem.begin() + i);
		}
	}
	return false;
}

void CHero::ClearItem(void)
{
	int nAmount = m_dequeItem.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CItem* pItem = m_dequeItem[i];
		SAFE_DELETE(pItem);
	}
	m_dequeItem.clear();

	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		SAFE_DELETE(m_pEquipment[i]);
	}
}

BOOL CHero::DropItem(OBJID id, int x, int y)
{
	if(g_objGameMap.GetType() & MAPTYPE_FAMILY)
	{
		OBJID idCanNotDrop = 100146;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idCanNotDrop));
		return false;
	}
	if (!this->GetItem(id))
	{
		OBJID idItemError = 100044;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idItemError));
		return false;
	}

	CMyPos posCell;
	g_objGameMap.Screen2Cell(x, y, posCell.x, posCell.y);

	CMyPos posHero;
	g_objHero.GetPos(posHero);
	int nDir = g_objGameMap.GetDirection(posHero.x, posHero.y, posCell.x, posCell.y);

	posCell.x = posHero.x+_DELTA_X[nDir];
	posCell.y = posHero.y+_DELTA_Y[nDir];

	CellInfo* pInfo = g_objGameMap.GetCell(posCell.x, posCell.y);
	if(!pInfo || g_objGameMap.Get3DMapItem(posCell) || g_objGameMap.GetGroundMask(pInfo) != 0)
	{
		int nX[8]={1, -1, 0, 1, 1, -1, -1, 0};
		int nY[8]={1, -1, 1, 0, -1, 1, 0, -1};
		int i;
		for(i = 0; i < 8; i ++)
		{
			CMyPos posItem;
			posItem.x = posHero.x + nX[i];
			posItem.y = posHero.y + nY[i];
			CellInfo* pInfo = g_objGameMap.GetCell(posItem.x, posItem.y);
			if(pInfo)
			{
				if(!g_objGameMap.Get3DMapItem(posItem) && g_objGameMap.GetGroundMask(pInfo) == 0 && !g_objPlayerSet.GetPlayer(posItem.x, posItem.y))
				{
					posCell = posItem;
					break;
				}
			}
		}

		if (i >= 8)
			return false;
	}

	CItem *pItem = g_objHero.GetItem( id ) ;
	if ( pItem != NULL )
	{
		switch ( pItem->GetSort() )
		{
		case ITEMSORT_WEAPON_SINGLE_HAND:
		case ITEMSORT_WEAPON_DOUBLE_HAND:
			DXPlaySound( "Sound/Dropweapon.wav" ) ;
			break ;
		case ITEMSORT_HELMET:
		case ITEMSORT_ARMOR:
		case ITEMSORT_SHIELD:
		case ITEMSORT_SHOES:
			DXPlaySound( "Sound/Droploricae.wav" ) ;
			break ;
		case ITEMSORT_NECKLACE:
		case ITEMSORT_RING:
			DXPlaySound( "Sound/Dropaccouterment.wav" ) ;
			break ;
		default:
			DXPlaySound( "Sound/Dropdrug.wav" ) ;
			break ;
		}
	}

	CMsgItem msg;
	if(msg.Create(id, posCell.x, posCell.y, ITEMACT_DROP))
		msg.Send();

	return true;
}

void CHero::PickUpItem(OBJID id, int x, int y)
{
	if (id == ID_NONE)
		return;

	if(m_objBoothManager.IsActive())
		return;

	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(x, y);
	if (pPlayer && !pPlayer->IsDead())
		return;

	CCommand cmd;
	cmd.iType		=_COMMAND_PICKUP;
	cmd.iStatus		=_CMDSTATUS_BEGIN;
	cmd.idTarget	=id;
	cmd.posTarget.x =x;
	cmd.posTarget.y =y;

	this->SetCommand(&cmd);
}

void CHero::BuyItem(OBJID idType, DWORD dwData)
{
	if (this->GetItemAmount() >= _MAX_HEROITEM)
	{
		OBJID idPackageFull = 100045 ;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idPackageFull));
		return;
	}
	CMsgItem msg;
	if (msg.Create(g_objShop.GetShopID(), idType, ITEMACT_BUY))
		msg.Send();
}

void CHero::SellItem(OBJID id)
{
	if (!this->GetItem(id))
	{
		OBJID idItemError = 100044;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idItemError), _TXTATR_SHOP);
		return;
	}

	CMsgItem msg;
	if(msg.Create(g_objShop.GetShopID(), id, ITEMACT_SELL))
		msg.Send();
}

void CHero::RepairItem(OBJID id)
{
	if (id == ID_NONE)
		return;

	DXPlaySound("Sound/repair.wav");

	CMsgItem msg;
	if(msg.Create(id, 0, ITEMACT_REPAIR))
		msg.Send();
}

BOOL CHero::UseItem(OBJID id)
{
	if (this->IsDead())
		return false;


	CItem* pItem = this->GetItem(id);
	if (!pItem)
	{
		OBJID idItemError = 100044;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idItemError));
		return false;
	}

	if (::TimeGet() - m_tmLastAtk < 10000 && pItem->GetTypeID() == 1020001)
	{
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(100164));
		return false;
	}

	if (!this->TryItem(pItem))
		return false;

	int nPosition = 0;
	if(pItem->GetTypeID() == _ARROW && this->GetRWeapon()/1000%1000 != 500)
		return false;
	else if (pItem->GetTypeID() == _ARROW && this->GetRWeapon()/1000%1000 == 500)
	{
		nPosition = ITEMPOSITION_WEAPONL;
		CMsgItem msg;
		if(msg.Create(id, nPosition, ITEMACT_USE))
			msg.Send();
		return true;
	}

	if(pItem->GetTypeID() == _DART && this->GetRWeapon()/1000%1000 != 501)
		return false;
	else if (pItem->GetTypeID() == _DART && this->GetRWeapon()/1000%1000 == 501)
	{
		nPosition = ITEMPOSITION_WEAPONL;
		CMsgItem msg;
		if(msg.Create(id, nPosition, ITEMACT_USE))
			msg.Send();
		return true;
	}

	switch(pItem->GetSort())
	{
	case ITEMSORT_EXPEND:
 		if(pItem->GetLife() > 0)
		{
			m_objCheck.AddLife();
			int n = this->GetMaxLife();
			int k = this->GetLifeForeCast();
			int j = pItem->GetLife();
			this->SetLifeForeCast(this->GetLifeForeCast() + pItem->GetLife());
			int l = this->GetLifeForeCast();

		}
		else if (pItem->GetMana() > 0)
			m_objCheck.AddMana();
		DXPlaySound("Sound/drug.wav");
		break;
	case ITEMSORT_HELMET:
		nPosition = ITEMPOSITION_HELMET;
		DXPlaySound("Sound/equiploricae.wav");
		break;

	case ITEMSORT_NECKLACE:
		nPosition = ITEMPOSITION_NECKLACE;
		DXPlaySound("Sound/equipaccouterment.wav");
		break;

	case ITEMSORT_ARMOR:
		nPosition = ITEMPOSITION_ARMOR;
		DXPlaySound("Sound/equiploricae.wav");
		break;

	case ITEMSORT_WEAPON_SINGLE_HAND:
		if (this->GetEquipment(ITEMPOSITION_WEAPONL))
		{
			const OBJID idUnequipLeftWeaponFirst = 100053;
			g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idUnequipLeftWeaponFirst));
			return false;
		}
		nPosition = ITEMPOSITION_WEAPONR;
		DXPlaySound("Sound/equipweapon.wav");
		break;

	case ITEMSORT_WEAPON_DOUBLE_HAND:
		if (this->GetEquipment(ITEMPOSITION_WEAPONL))
		{
			const OBJID idEqumipError = 100047;
			g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idEqumipError));
			return false;
		}
		nPosition = ITEMPOSITION_WEAPONR;
		DXPlaySound("Sound/equipweapon.wav");
		break;
	case ITEMSORT_SHIELD:
		{
			CItem* pItem = this->GetEquipment(ITEMPOSITION_WEAPONR);
			if(!pItem)
				return false;
			if (pItem && ITEMSORT_WEAPON_DOUBLE_HAND == pItem->GetSort())
			{
				const OBJID idEqumipError = 100048;
				g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idEqumipError));
				return false;
			}
		}

		nPosition = ITEMPOSITION_WEAPONL;
		DXPlaySound("Sound/equiploricae.wav");
		break;

	case ITEMSORT_RING:
		nPosition = ITEMPOSITION_RINGR;
		DXPlaySound("Sound/equipaccouterment.wav");
		break;

	case ITEMSORT_SHOES:
		nPosition = ITEMPOSITION_SHOES;
		DXPlaySound("Sound/equiploricae.wav");
		break;

	case ITEMSORT_MOUNT:
		nPosition = ITEMPOSITION_MOUNT;
		DXPlaySound("Sound/equiploricae.wav");
		break;

	case ITEMSORT_SPRITE:
		nPosition = ITEMPOSITION_SPRITE;
		break;

	default:
		break;
	}

	CMsgItem msg;
	if(msg.Create(id, nPosition, ITEMACT_USE))
		msg.Send();
	return true;
}
BOOL CHero::TryItem(CItem* pItem)
{
	if (!pItem)
		return false;

	if (pItem->IsTaskItem())
		return false;

	if (pItem->GetLevelRequired() != 0 &&
			this->GetLev() < pItem->GetLevelRequired())
		return false;

	if (pItem->GetForceRequired() != 0 &&
			this->GetForce() < pItem->GetForceRequired())
		return false;

	if (pItem->GetSpeedRequired() != 0 &&
			this->GetSpeed() < pItem->GetSpeedRequired())
		return false;

	if (pItem->GetHealthRequired() != 0 &&
			this->GetHealth() < pItem->GetHealthRequired())
		return false;

	if (pItem->GetSoulRequired() != 0 &&
			this->GetOriginalSoul() < pItem->GetSoulRequired())
		return false;

	if(pItem->GetSexRequried() == SEX_MALE || pItem->GetSexRequried() == SEX_FEMALE)
		if(this->GetSex() != pItem->GetSexRequried())
			return false;
	if(pItem->TestStatus(_ITEM_STATUS_NOT_IDENT))
		return false;
	int nReqProfession = pItem->GetProfessionRequired ();
	int nProfession = this->GetProfession();
	if ( nReqProfession != 0 )
	{
		int nRequireProfSort	= nReqProfession/10;
		int nRequireProfLevel	= nReqProfession%10;

		if (nRequireProfSort != (nProfession%1000)/10)
			return false;
		if (nProfession%10 < nRequireProfLevel)
			return false;
	}


	return true;
}
BOOL	CHero::TryItem(OBJID idItem, int nPosition)
{
	CItem* pItem = g_objHero.GetItem(idItem);
	if(!pItem)
		return false;
	if(!this->TryItem(pItem))
		return false;

	if(pItem->GetTypeID() == _ARROW)
	{
		if(this->GetRWeapon()/1000%1000 == 500 && nPosition == ITEMPOSITION_WEAPONL)
			return true;
		else
			return false;
	}


	if(pItem->GetTypeID() == _DART)
	{
		if(this->GetRWeapon()/1000%1000 == 501 && nPosition == ITEMPOSITION_WEAPONL)
			return true;
		else
			return false;
	}

	switch(pItem->GetSort())
	{
	case ITEMSORT_EXPEND:
		return false;
		break;

	case ITEMSORT_HELMET:
		return (nPosition == ITEMPOSITION_HELMET);

	case ITEMSORT_NECKLACE:
		return (nPosition == ITEMPOSITION_NECKLACE);

	case ITEMSORT_ARMOR:
		return (nPosition == ITEMPOSITION_ARMOR);

	case ITEMSORT_WEAPON_SINGLE_HAND:
		if (this->GetEquipment(ITEMPOSITION_WEAPONL))
		{
			const OBJID idUnequipLeftWeaponFirst = 100053;
			g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idUnequipLeftWeaponFirst));
			return false;
		}
		return (nPosition == ITEMPOSITION_WEAPONR);

	case ITEMSORT_WEAPON_DOUBLE_HAND:
		{
			if (this->GetEquipment(ITEMPOSITION_WEAPONL))
			{
				const OBJID idEqumipError = 100047;
				g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idEqumipError));
				return false;
			}
			else
				return true;
		}

	case ITEMSORT_SHIELD:
		{
			CItem* pItem = this->GetEquipment(ITEMPOSITION_WEAPONR);
			if(!pItem)
				return false;
			if (pItem && ITEMSORT_WEAPON_DOUBLE_HAND == pItem->GetSort())
				return false;
			else
				return true;
		}

	case ITEMSORT_RING:
		return (nPosition == ITEMPOSITION_RINGR);

	case ITEMSORT_SHOES:
		return (nPosition == ITEMPOSITION_SHOES);

	case ITEMSORT_MOUNT:
		return (nPosition == ITEMPOSITION_MOUNT);

	case ITEMSORT_SPRITE:
		return (nPosition == ITEMPOSITION_SPRITE);
	default:
		return false;
	}
}
void CHero::SetEquipment (int nPosition, CItem* pItem)
{
	MYASSERT(nPosition-1>=0 && nPosition-1<_MAX_EQUIPMENT);

	int nType = nPosition-1;
	switch(nPosition)
	{
	case ITEMPOSITION_HELMET:
		m_pEquipment[nType] = pItem;
		break;

	case ITEMPOSITION_NECKLACE:
		m_pEquipment[nType] = pItem;
		break;

	case ITEMPOSITION_ARMOR:
		m_pEquipment[nType] = pItem;
		if (pItem)
			this->SetArmor(pItem->GetTypeID());
		else
			this->SetArmor(ID_NONE);
		break;

	case ITEMPOSITION_WEAPONR:
		m_pEquipment[nType] = pItem;
		if (pItem)
		{
			this->SetRWeapon(pItem->GetTypeID());
			if(pItem->GetSort() == ITEMSORT_WEAPON_DOUBLE_HAND)
			{
				CItem* pLItem = g_objHero.GetEquipment(ITEMPOSITION_WEAPONL);
				if(pItem->IsBow() && pLItem && (pLItem->GetTypeID() == _ARROW || pLItem->GetTypeID() == _DART))
				{
				}
				else
				{
					this->AddItem(m_pEquipment[nPosition]);
					m_pEquipment[nPosition] = NULL;
					this->SetLWeapon(ID_NONE);
				}
			}
		}
		else
		{
			this->SetRWeapon(ID_NONE);
		}
		break;

	case ITEMPOSITION_WEAPONL:
		m_pEquipment[nType] = pItem;
		if (pItem)
			this->SetLWeapon(pItem->GetTypeID());
		else
			this->SetLWeapon(ID_NONE);
		break;

	case ITEMPOSITION_RINGR:
		m_pEquipment[nType] = pItem;
		break;

	case ITEMPOSITION_TREASURE:
		m_pEquipment[nType] = pItem;
		break;

	case ITEMPOSITION_SHOES:
		m_pEquipment[nType] = pItem;
		break;

	case ITEMPOSITION_MOUNT:
		m_pEquipment[nType] = pItem;
		if (pItem)
			this->SetMount(pItem->GetTypeID());
		else
			this->SetMount(ID_NONE);
		break;

	case ITEMPOSITION_SPRITE:
		m_pEquipment[nType] = pItem;
		break;
	}
	::PostCmd(CMD_FLASHEQUIPMENT);
}

BOOL CHero::EquipItem (int nPosition, OBJID id)
{
	if (this->IsDead())
		return false;

	CItem* pItem	=this->GetItem(id);
	if (!pItem)
		return false;

	if (!this->TryItem(pItem))
		return false;

	if(pItem->GetTypeID() == _ARROW && pItem->GetTypeID() == _DART)
	{
		if(pItem->GetTypeID() == _ARROW && this->GetRWeapon()/1000%1000 != 500)
			return false;
		else if(pItem->GetTypeID() == _ARROW && nPosition == ITEMPOSITION_WEAPONL)
		{
			CMsgItem msg;
			if (msg.Create(id, nPosition, ITEMACT_USE))
				msg.Send();
			return true;
		}

		if(pItem->GetTypeID() == _DART && this->GetRWeapon()/1000%1000 != 501)
			return false;
		else if(pItem->GetTypeID() == _DART && nPosition == ITEMPOSITION_WEAPONL)
		{
			CMsgItem msg;
			if (msg.Create(id, nPosition, ITEMACT_USE))
				msg.Send();
			return true;
		}
		return false;
	}

	switch(pItem->GetSort())
	{
	case ITEMSORT_HELMET:
		if (nPosition != ITEMPOSITION_HELMET)
			return false;
		break;

	case ITEMSORT_NECKLACE:
		if (nPosition != ITEMPOSITION_NECKLACE)
			return false;
		break;

	case ITEMSORT_ARMOR:
		if (nPosition != ITEMPOSITION_ARMOR)
			return false;
		break;

	case ITEMSORT_WEAPON_SINGLE_HAND:
		{
			if (nPosition != ITEMPOSITION_WEAPONR)
			{
					return false;
			}

		}
		break;

	case ITEMSORT_WEAPON_DOUBLE_HAND:
		{
			if (nPosition != ITEMPOSITION_WEAPONR)
			{
				const OBJID idEqumipError = 100049;
				g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idEqumipError));
				return false;
			}

			if (this->GetEquipment(ITEMPOSITION_WEAPONL))
			{
				const OBJID idEqumipError = 100047;
				g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idEqumipError));
				return false;
			}
		}
		break;

	case ITEMSORT_SHIELD:
		{
			if (nPosition != ITEMPOSITION_WEAPONL)
				return false;

			CItem* pEquipment = this->GetEquipment(ITEMPOSITION_WEAPONR);
			if(!pEquipment)
				return false;
			if (pEquipment && ITEMSORT_WEAPON_DOUBLE_HAND == pEquipment->GetSort())
			{
				const OBJID idEqumipError = 100048;
				g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idEqumipError));
				return false;
			}
		}
		break;

	case ITEMSORT_RING:
		if (nPosition != ITEMPOSITION_RINGR)
			return false;
		break;

	case ITEMSORT_SHOES:
		if (nPosition != ITEMPOSITION_SHOES)
			return false;
		break;
	}

	CMsgItem msg;
	if (msg.Create(id, nPosition, ITEMACT_USE))
		msg.Send();

	return true;
}

BOOL CHero::UnequipItem(int nPosition, DWORD dwData)
{
	if (this->IsDead())
		return false;

	if (m_dequeItem.size() >= _MAX_HEROITEM)
	{
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(100052));
		return false;
	}

	if (nPosition == ITEMPOSITION_WEAPONR)
	{
		if (this->GetEquipment(ITEMPOSITION_WEAPONL))
		{
			const OBJID idUnequipLeftWeaponFirst = 100053;
			g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idUnequipLeftWeaponFirst));
			return false;
		}
	}

	CItem* pItem = this->GetEquipment(nPosition);
	if (!pItem)
		return false;

	switch(pItem->GetSort())
	{
	case ITEMSORT_WEAPON_SINGLE_HAND:
	case ITEMSORT_WEAPON_DOUBLE_HAND:
		DXPlaySound("Sound/rescindweapon.wav");
		break;
	case ITEMSORT_HELMET:
	case ITEMSORT_ARMOR:
	case ITEMSORT_SHIELD:
	case ITEMSORT_SHOES:
		DXPlaySound("Sound/rescindloricae.wav");
		break;
	case ITEMSORT_NECKLACE:
	case ITEMSORT_RING:
		DXPlaySound("Sound/rescindaccouterment.wav");
		break;
	}

	CMsgItem msg;
	if(msg.Create(pItem->GetID(), nPosition, ITEMACT_UNEQUIP))
		msg.Send();

	return true;
}

CItem* CHero::SearchEquipment(OBJID idItem)
{
	if (ID_NONE == idItem)
		return NULL;

	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		CItem* pEquip = m_pEquipment[i];
		if (pEquip && pEquip->GetID() == idItem)
			return pEquip;
	}

	return NULL;
}

DWORD CHero::GetCarryingCapacity()
{
	int nStep = 0;
	int nBaseWeight = 0;
	switch(this->GetProfessionSort())
	{
	case PROFSORT_SOLDIER:
		nStep = 3;
		nBaseWeight = 30;
		break;

	case PROFSORT_ARCHER:
		nStep = 2;
		nBaseWeight = 20;
		break;

	case PROFSORT_MAGICIAN:
		nStep = 2;
		nBaseWeight = 20;
		break;
	}
	int nWeight = nBaseWeight + this->GetLev() * nStep - nStep;
	return __max(0, nWeight);
}
DWORD CHero::GetItemTotalWeight()
{
	DWORD dwWeight = 0;
	int nAmount = m_dequeItem.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CItem* pItem = this->GetItemByIndex(i);
		if(pItem)
			dwWeight += pItem->GetWeight();
	}

	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		if(m_pEquipment[i])
			dwWeight += m_pEquipment[i]->GetWeight();
	}
	return dwWeight;
}
int CHero::GetAtkRange()
{
	if (this->IsTransform())
		return 1;

	int nRange = 1, nRangeR = 0, nRangeL = 0;
	CItem* pRWeapon = this->GetEquipment(ITEMPOSITION_WEAPONR);
	if (pRWeapon)
		nRangeR = pRWeapon->GetAtkRange();

	CItem* pLWeapon = this->GetEquipment(ITEMPOSITION_WEAPONL);
	if (pLWeapon)
		nRangeL = pLWeapon->GetAtkRange();

	if(nRangeR && nRangeL)
		nRange = (nRangeR + nRangeL) / 2;
	else if(nRangeR)
		nRange = nRangeR;
	else if(nRangeL)
		nRange = nRangeL;

	int nAmount = m_setMagic.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		if (pMagic && (MAGICSORT_ATKRANGE == pMagic->m_infoMagicType.dwActionSort))
		{
			CItem* pWeaponR = this->GetEquipment(ITEMPOSITION_WEAPONR);
			CItem* pWeaponL = this->GetEquipment(ITEMPOSITION_WEAPONL);

			if ((pWeaponR && pWeaponR->GetWeaponSkillType() == pMagic->GetWeaponRequired())
					|| (pWeaponL && pWeaponL->GetWeaponSkillType() == pMagic->GetWeaponRequired()))
			{
				nRange += pMagic->GetPower();
			}
		}
	}
	return nRange;
}

void CHero::EmbedGem	(OBJID idItem, OBJID idGem, int nPos)
{
	if (!this->GetItem(idItem))
		return;
	if (!this->GetItem(idGem))
		return;
	if (nPos != 1 && nPos != 2)
		return;
	CMsgGemEmbed msg;
	IF_OK (msg.Create(this->GetID(), idItem, idGem, nPos))
		msg.Send();
}

void CHero::TakeOutGem	(OBJID idItem, int nPos)
{
	if (!this->GetItem(idItem))
		return;

	if (nPos != 1 && nPos != 2)
		return;

	CMsgGemEmbed msg;
	IF_OK (msg.Create(this->GetID(), idItem, ID_NONE, nPos, GEM_TAKEOUT))
		msg.Send();
}

BOOL CHero::IsMiner(void)
{
	CItem* pWeapon = this->GetEquipment(ITEMPOSITION_WEAPONR);
	if (!pWeapon)
		return false;

	OBJID idType = pWeapon->GetTypeID();
	if (ID_NONE == idType || 562 != (idType/1000)%1000)
		return false;

	return true;
}

void CHero::Mine(void)
{
	if(this->IsTransform())
	{
		return;
	}
	CItem* pWeapon = this->GetEquipment(ITEMPOSITION_WEAPONR);
	if (!pWeapon)
	{
		OBJID idMineToolError = 100054;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idMineToolError));
		return;
	}

	OBJID idType = pWeapon->GetTypeID();
	if (ID_NONE == idType || 562 != (idType/1000)%1000)
	{
		OBJID idMineToolError = 100054;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idMineToolError));
		return;
	}

	if (_COMMAND_MINE == this->GetCommandType())
		return;

	CCommand cmd;
	cmd.iType	= _COMMAND_MINE;
	cmd.iStatus	= _CMDSTATUS_BEGIN;

	this->SetCommand(&cmd);

	CMsgAction msg;
	IF_SUC (msg.Create(this->GetID(), 0, 0, this->GetDir(), actionMine))
		msg.Send();
}

BOOL CHero::IsAllEquipmentNonsuch()
{
	BOOL bReturn = true;
	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		if(!m_pEquipment[i])
		{
			bReturn = false;
		}
		else
		{
			if(!CItem::IsNonsuchItem(m_pEquipment[i]->GetTypeID()))
			{
				bReturn = false;
			}
		}
	}
	return bReturn;
}
BOOL CHero::SplitItem	(OBJID idItem, int nAmount)
{
	CItem* pItem = g_objHero.GetItem(idItem);
	if(!pItem)
		return false;
	if(nAmount <= 0)
		return false;
	if(pItem->GetSort() != ITEMSORT_EXPEND)
		return false;
	if(pItem->GetAmount() <= nAmount)
		return false;
	CMsgItem msg;
	if(msg.Create(idItem, nAmount, ITEMACT_SPLITITEM))
		msg.Send();
	return true;
}
void CHero::IdentItem(OBJID idItem)
{
	CItem* pItem = this->GetItem(idItem);
	if(pItem && pItem->TestStatus(_ITEM_STATUS_NOT_IDENT))
	{
		CMsgItem msgItem;
		if(msgItem.Create(idItem, 0, ITEMACT_IDENT))
			msgItem.Send();
	}
	else
	{
		const OBJID idStr = 100158;
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(idStr));
	}
}
