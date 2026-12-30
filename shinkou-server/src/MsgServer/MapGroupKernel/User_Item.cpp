#include "AllMsg.h"
#include "User.h"
#include "MapGroup.h"
#include "netmsg.h"
#include "ItemType.h"
#include "MapItem.h"
#include "Package.h"

const int	MINI_ADDLIFE_DRAG				= 100;
const int	STORAGE_NPC_ID					= 1005;

bool CUser::CreateAllItem(IDatabase* pDb)
{
	ASSERT(m_pPackage);

	if (!m_pPackage->Create(this, pDb))
	{
		return false;
	}

	SQLBUF		szSQL;
	sprintf(szSQL, "SELECT * FROM %s WHERE owner_id=%u && position >= %u && position<%u LIMIT %d", _TBL_ITEM, GetID(), ITEMPOSITION_EQUIPBEGIN, ITEMPOSITION_EQUIPEND, ITEMPOSITION_EQUIPEND - ITEMPOSITION_EQUIPBEGIN);
	IRecordset*	pRes = pDb->CreateNewRecordset(szSQL);
	if(pRes)
	{
		for(int i = 0; i < pRes->RecordCount(); i++)
		{
			CItemPtr	pItem = CItem::CreateNew();
			if(pItem)
			{
				if(pItem->Create(pRes, pDb))
				{
					int nPosition = pItem->GetInt(ITEMDATA_POSITION);
					CItemPtr& refpEquip = GetEquipItemRef(nPosition);
					if(!refpEquip)
					{
						refpEquip = pItem;
						EquipMagicItem(pItem, nPosition);
					}
					else
					{
						char err[256];
						sprintf(err,"Found same position of user equip.The Item ID: %d",pItem->GetID());
						LOGWARNING("%s", err);
						pItem->ReleaseByOwner();
					}
				}
				else
				{
					LOGERROR("玩家[%s]无法加载物品[%u]", GetName(), pItem->GetID());
					pItem->ReleaseByOwner();
				}
			}

			pRes->MoveNext();
		}
		pRes->Release();
	}

	UpdateWeight();
	return true;
}

void CUser::SaveItemInfo()
{
	if(m_pHelmet)
		m_pHelmet->SaveInfo();
	if(m_pNecklace)
		m_pNecklace->SaveInfo();
	if(m_pArmor)
		m_pArmor->SaveInfo();
	if(m_pWeaponR)
		m_pWeaponR->SaveInfo();
	if(m_pWeaponL)
		m_pWeaponL->SaveInfo();
	if(m_pRingR)
		m_pRingR->SaveInfo();
	if(m_pRingL)
		m_pRingL->SaveInfo();
	if(m_pShoes)
		m_pShoes->SaveInfo();
	if(m_pMount)
		m_pMount->SaveInfo();
	if(m_pSprite)
		m_pSprite->SaveInfo();
	if (m_pMantle)
		m_pMantle->SaveInfo();

	m_pPackage->SaveAllInfo();
}

void CUser::DeleteAllItem()
{
	SAFE_RELEASEBYOWNER(m_pHelmet);
	SAFE_RELEASEBYOWNER(m_pNecklace);
	SAFE_RELEASEBYOWNER(m_pArmor);
	SAFE_RELEASEBYOWNER(m_pWeaponR);
	SAFE_RELEASEBYOWNER(m_pWeaponL);
	SAFE_RELEASEBYOWNER(m_pRingR);
	SAFE_RELEASEBYOWNER(m_pRingL);
	SAFE_RELEASEBYOWNER(m_pShoes);
	SAFE_RELEASEBYOWNER(m_pMount);
	SAFE_RELEASEBYOWNER(m_pSprite);
	SAFE_RELEASEBYOWNER(m_pMantle);

	m_pPackage->ClearAll();

	UpdateWeight();
}

void CUser::SendAllItemInfo()
{
	if(m_pHelmet)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pHelmet, ITEMINFO_ADDITEM))
			this->SendMsg(&msg);
	}
	if(m_pNecklace)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pNecklace, ITEMINFO_ADDITEM))
			this->SendMsg(&msg);
	}
	if(m_pArmor)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pArmor, ITEMINFO_ADDITEM))
			this->SendMsg(&msg);
	}
	if(m_pWeaponR)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pWeaponR, ITEMINFO_ADDITEM))
			this->SendMsg(&msg);
	}
	if(m_pWeaponL)
	{
		{
		}
		{
			CMsgItemInfo	msg;
			if(msg.Create(m_pWeaponL, ITEMINFO_ADDITEM))
				this->SendMsg(&msg);
		}
	}
	if(m_pRingR)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pRingR, ITEMINFO_ADDITEM))
			this->SendMsg(&msg);
	}
	if(m_pRingL)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pRingL, ITEMINFO_ADDITEM))
			this->SendMsg(&msg);
	}
	if(m_pShoes)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pShoes, ITEMINFO_ADDITEM))
			this->SendMsg(&msg);
	}
	if(m_pMount)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pMount, ITEMINFO_ADDITEM))
			this->SendMsg(&msg);
	}
	if(m_pSprite)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pSprite, ITEMINFO_ADDITEM))
			this->SendMsg(&msg);
	}
	if(m_pMantle)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pMantle, ITEMINFO_ADDITEM))
			this->SendMsg(&msg);
	}

	m_pPackage->SendAllItemInfo();
}

void CUser::SendAllEquipInfoTo(CUser* pRecv)
{
	CHECK(pRecv);

	if(m_pHelmet)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pHelmet, ITEMINFO_OTHERPLAYER_EQUIPMENT, GetID()))
			pRecv->SendMsg(&msg);
	}
	if(m_pNecklace)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pNecklace, ITEMINFO_OTHERPLAYER_EQUIPMENT, GetID()))
			pRecv->SendMsg(&msg);
	}
	if(m_pArmor)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pArmor, ITEMINFO_OTHERPLAYER_EQUIPMENT, GetID()))
			pRecv->SendMsg(&msg);
	}
	if(m_pWeaponR)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pWeaponR, ITEMINFO_OTHERPLAYER_EQUIPMENT, GetID()))
			pRecv->SendMsg(&msg);
	}
	if(m_pWeaponL)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pWeaponL, ITEMINFO_OTHERPLAYER_EQUIPMENT, GetID()))
			pRecv->SendMsg(&msg);
	}
	if(m_pRingR)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pRingR, ITEMINFO_OTHERPLAYER_EQUIPMENT, GetID()))
			pRecv->SendMsg(&msg);
	}
	if(m_pRingL)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pRingL, ITEMINFO_OTHERPLAYER_EQUIPMENT, GetID()))
			pRecv->SendMsg(&msg);
	}
	if(m_pShoes)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pShoes, ITEMINFO_OTHERPLAYER_EQUIPMENT, GetID()))
			pRecv->SendMsg(&msg);
	}
	if(m_pMount)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pMount, ITEMINFO_OTHERPLAYER_EQUIPMENT, GetID()))
			pRecv->SendMsg(&msg);
	}
	if(m_pSprite)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pSprite, ITEMINFO_OTHERPLAYER_EQUIPMENT, GetID()))
			pRecv->SendMsg(&msg);
	}
	if(m_pMantle)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pMantle, ITEMINFO_OTHERPLAYER_EQUIPMENT, GetID()))
			pRecv->SendMsg(&msg);
	}
}

CItem* CUser::GetItem(OBJID idItem)
{
	return m_pPackage->GetItem(idItem);
}

CItem* CUser::GetItemByType(OBJID idType)
{
	return m_pPackage->GetItemByType(idType);
}

CItem* CUser::GetTaskItem(LPCTSTR szItemName)
{
	return m_pPackage->GetTaskItem(szItemName);
}

CItem* CUser::GetTaskItemByType(OBJID idType, int nAmount)
{
	return m_pPackage->GetTaskItemByType(idType, nAmount);
}

CItem* CUser::FindSpaceTransSpell()
{
	return m_pPackage->FindSpaceTransSpell();
}

CItem* CUser::GetEquipItem(OBJID idItem)
{
	if(m_pHelmet && m_pHelmet->GetID() == idItem)
		return m_pHelmet;
	else if(m_pNecklace && m_pNecklace->GetID() == idItem)
		return m_pNecklace;
	else if(m_pArmor && m_pArmor->GetID() == idItem)
		return m_pArmor;
	else if(m_pWeaponR && m_pWeaponR->GetID() == idItem)
		return m_pWeaponR;
	else if(m_pWeaponL && m_pWeaponL->GetID() == idItem)
		return m_pWeaponL;
	else if(m_pRingR && m_pRingR->GetID() == idItem)
		return m_pRingR;
	else if(m_pRingL && m_pRingL->GetID() == idItem)
		return m_pRingL;
	else if(m_pShoes && m_pShoes->GetID() == idItem)
		return m_pShoes;
	else if(m_pMount && m_pMount->GetID() == idItem)
		return m_pMount;
	else if(m_pSprite && m_pSprite->GetID() == idItem)
		return m_pSprite;
	else if(m_pMantle && m_pMantle->GetID() == idItem)
		return m_pMantle;

	return NULL;
}

CItem* CUser::GetEquipItemByPos(int nPosition)
{
	CItemPtr* ppEquip = this->GetEquipItemPtr(nPosition);
	if (!ppEquip)
		return NULL;
	
	return *ppEquip;
}

CItemPtr* CUser::GetEquipItemPtr(int nPosition)
{
	switch(nPosition)
	{
	case	ITEMPOSITION_HELMET:
		return &m_pHelmet;
	case	ITEMPOSITION_NECKLACE:
		return &m_pNecklace;
	case	ITEMPOSITION_ARMOR:
		return &m_pArmor;
	case	ITEMPOSITION_WEAPONR:
		return &m_pWeaponR;
	case	ITEMPOSITION_WEAPONL:
		return &m_pWeaponL;
	case	ITEMPOSITION_RINGR:
		return &m_pRingR;
	case	ITEMPOSITION_RINGL:
		return &m_pRingL;
	case	ITEMPOSITION_SHOES:
		return &m_pShoes;
	case	ITEMPOSITION_MOUNT:
		return &m_pMount;
	case	ITEMPOSITION_SPRITE:
		return &m_pSprite;
	case	ITEMPOSITION_MANTLE:
		return &m_pMantle;
	}

	return NULL;
}

bool CUser::DelItem	(OBJID idItem, bool bSynchro)
{
	if (m_pPackage->DelItem(idItem))
	{
		if(bSynchro)
		{
			CMsgItem msg;
			if(msg.Create(idItem, ITEMACT_DROP))
				this->SendMsg(&msg);
		}
		return true;
	}
	else
		return false;
}

bool CUser::AddItem (CItem* pItem, bool bSynchro, bool bUpdate)
{
	CHECKF(pItem);
	
	if (pItem->GetInt(ITEMDATA_OWNERID) != GetID())
		pItem->SetInt(ITEMDATA_OWNERID, GetID());

	if (pItem->GetInt(ITEMDATA_PLAYERID) != GetID())
		pItem->SetInt(ITEMDATA_PLAYERID, GetID());
	
	if (!m_pPackage->AddItem(pItem, bUpdate))
		return false;

	if(bSynchro)
	{
		CMsgItemInfo msg;
		if(msg.Create(pItem, ITEMINFO_ADDITEM))
			this->SendMsg(&msg);
	}

	UpdateWeight();
	return true;
}

bool CUser::DelItemPt (OBJID idItem)
{
	if (m_pPackage->PopItem(idItem))
	{
		UpdateWeight();
		return true;
	}
	return false;
}

CItem* CUser::PopItem (OBJID idItem, bool bSynchro, bool bUpdate)
{
	CItemPtr pItem = m_pPackage->PopItem(idItem);
	if (pItem)
	{
		pItem->SetInt(ITEMDATA_PLAYERID, ID_NONE, UPDATE_FALSE);
		pItem->SetInt(ITEMDATA_OWNERID, ID_NONE, bUpdate);
		if(bSynchro)
		{
			CMsgItem msg;
			if(msg.Create(idItem, ITEMACT_DROP))
				this->SendMsg(&msg);
		}

		UpdateWeight();
		return pItem;
	}
	return NULL;
}

CItem* CUser::AwardItem(int nItemType, bool bSynchro, bool bIdentOK, bool bAutoCombine)
{
	ItemInfoStruct info;
	ASSERT(ItemType()->GetInfo(nItemType, &info));
	info.idOwner	= GetID();
	info.idPlayer	= GetID();
	info.nPosition	= this->QueryPackage()->GetItemPositionByType(nItemType);
	if(bIdentOK)
		info.nIdent	&= ~_ITEM_STATUS_NOT_IDENT;

	return AwardItem(&info, bSynchro, bAutoCombine);
}

CItem* CUser::AwardItem(ItemInfoStruct* pInfo, bool bSynchro, bool bAutoCombine)
{
	CHECKF (pInfo);

	int nItemType = pInfo->idType;
	if(GetWeight() + CItem::GetWeight(nItemType) > GetWeightLimit())
	{
		this->SendSysMsg(STR_HEAVEY_BAG);
		return NULL;
	}

	if(bAutoCombine && CItem::IsCountable(nItemType))
	{
		if(!CItem::IsNeedIdent(pInfo->nIdent) && pInfo->nAmount < pInfo->nAmountLimit)
		{
			CItem* pItem = FindCombineItem(nItemType);
			if(pItem)
			{
				if(pItem->GetInt(ITEMDATA_AMOUNT) + pInfo->nAmount > pInfo->nAmountLimit
						&& m_pPackage->IsPackFull(pItem))
				{
					this->SendSysMsg(STR_ITEMBAG_FULL);
					return NULL;
				}

				return CombineNewItem(pItem, pInfo, bSynchro);
			}
		}
	}

	if (m_pPackage->IsPackFull(m_pPackage->GetItemPositionByType(nItemType)))
	{
		this->SendSysMsg(STR_ITEMBAG_FULL);
		return NULL;
	}

	CItemPtr pItem = CItem::CreateNew();
	CHECKF(pItem);
	bool INSERT_TRUE = true;
	if(!pItem->Create(GameDataDefault()->GetGameItemData(), pInfo, INSERT_TRUE, pInfo->id))
	{
		pItem->ReleaseByOwner();

		ASSERT(!"Create");
		this->SendSysMsg(STR_FAILED_GENERATE_ITEM);
		return NULL;
	}

	if (!AddItem(pItem, bSynchro))
	{
		::LogSave("AddItem failed in CUser::AwardItem.");
		pItem->DeleteRecord();
		pItem->ReleaseByOwner();
		return NULL;
	}
	return pItem;
}

bool CUser::EraseItem(OBJID idItem, bool bSynchro)
{
	CItemPtr pItem = m_pPackage->PopItem(idItem);
	if (pItem)
	{
		pItem->DeleteRecord();
		pItem->ReleaseByOwner();

		if(bSynchro)
		{
			CMsgItem msg;
			if(msg.Create(idItem, ITEMACT_DROP))
				this->SendMsg(&msg);
		}

		UpdateWeight();
		return true;
	}
	else
		return false;
}

bool CUser::EraseEquip(int nPosition, bool bSynchro)
{
	CItemPtr& refpEquip = GetEquipItemRef(nPosition);
	CHECKF(refpEquip);

	OBJID idItem = refpEquip->GetID();
	refpEquip->DeleteRecord();
	refpEquip->ReleaseByOwner();
	refpEquip = NULL;

	if(bSynchro)
	{
		CMsgItem msg;
		if(msg.Create(idItem, ITEMACT_DROPEQUIPMENT, nPosition))
			this->SendMsg(&msg);

		if(nPosition == ITEMPOSITION_HELMET
				|| nPosition == ITEMPOSITION_ARMOR
				|| nPosition == ITEMPOSITION_WEAPONR
				|| nPosition == ITEMPOSITION_WEAPONL
				|| nPosition == ITEMPOSITION_MANTLE )
		{
			CMsgPlayer msgPlayer;
			if (msgPlayer.Create(this->QueryRole()))
				this->BroadcastRoomMsg(&msgPlayer, EXCLUDE_SELF);
		}
	}

	UpdateWeight();
	return true;
}

bool CUser::EquipItem(CItem* pItem, int nPosition, bool bSynchro)
{
	CHECKF(pItem);

	if (QueryMagic())
		QueryMagic()->AbortMagic();

	OBJID idItem = pItem->GetID();
	if (!this->TryItem(idItem, nPosition))
		return false;

	if(nPosition >= ITEMPOSITION_PACK_BEGIN && nPosition < ITEMPOSITION_PACK_END)
	{
		if (this->IsWing())
			return false;

		if(pItem->IsHelmet())
		{
			nPosition	= ITEMPOSITION_HELMET;
		}
		else if(pItem->IsNecklace())
		{
			nPosition	= ITEMPOSITION_NECKLACE;
		}
		else if(pItem->IsArmor())
		{
			nPosition	= ITEMPOSITION_ARMOR;
		}
		else if(pItem->IsHoldEnable())
		{
			if(pItem->IsArrowSort())
			{
				nPosition	= ITEMPOSITION_WEAPONL;
			}
			else if(pItem->IsWeapon2())
			{
				nPosition	= ITEMPOSITION_WEAPONR;
			}
			else if(pItem->IsWeapon1() && (!m_pWeaponR || m_pWeaponL))
			{
				nPosition	= ITEMPOSITION_WEAPONR;
			}
			else
			{
				nPosition	= ITEMPOSITION_WEAPONL;
			}
		}
		else if(pItem->IsRing())
		{
			nPosition	= ITEMPOSITION_RINGR;
		}
		else if (pItem->IsBangle())
		{
			nPosition	= ITEMPOSITION_RINGL;
		}
		else if(pItem->IsShoes())
		{
			nPosition	= ITEMPOSITION_SHOES;
		}
		else if(pItem->IsMount())
		{
			nPosition	= ITEMPOSITION_MOUNT;
		}
		else if(pItem->IsSprite())
		{
			nPosition	= ITEMPOSITION_SPRITE;
		}
		else if(pItem->IsMantle())
		{
			nPosition	= ITEMPOSITION_MANTLE;
		}
	}

	CHECKF(DelItemPt(idItem));
	bool	bRet	= false;
	switch(nPosition)
	{
	case	ITEMPOSITION_HELMET:
		{
			if(pItem->IsHelmet())
			{
				UnEquipOnly(nPosition);
				m_pHelmet = pItem;
				pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_HELMET);
				bRet	= true;
			}
		}
		break;
	case	ITEMPOSITION_NECKLACE:
		{
			if(pItem->IsNecklace())
			{
				UnEquipOnly(nPosition);
				m_pNecklace = pItem;
				pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_NECKLACE);
				bRet	= true;
			}
		}
		break;
	case	ITEMPOSITION_ARMOR:
		{
			if(pItem->IsArmor())
			{
				UnEquipOnly(nPosition);
				m_pArmor = pItem;
				pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_ARMOR);
				bRet	= true;
			}
		}
		break;
	case	ITEMPOSITION_WEAPONR:
		{
			if(pItem->IsHoldEnable())
			{
				if(pItem->IsWeapon2())
				{
					if(!( m_pWeaponR && m_pWeaponL && !IsBackPackSpare(2, 0, ID_NONE, ITEMPOSITION_BACKPACK) ))
					{
						UnEquipOnly(ITEMPOSITION_WEAPONR);
						if(m_pWeaponL && !(m_pWeaponL->IsArrow() && pItem->IsBow() || m_pWeaponL->IsDart() && pItem->IsCrossBow()))
							UnEquipOnly(ITEMPOSITION_WEAPONL);

						m_pWeaponR = pItem;
						pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_WEAPONR);
						bRet	= true;
					}
				}
				else if(pItem->IsWeapon1())
				{
					if(!(m_pWeaponL && (m_pWeaponL->IsArrow() || m_pWeaponL->IsDart()) && !IsBackPackSpare(2, 0, ID_NONE, ITEMPOSITION_BACKPACK) ))
					{
						UnEquipOnly(ITEMPOSITION_WEAPONR);
						if(m_pWeaponL && m_pWeaponL->IsArrowSort())
							UnEquipOnly(ITEMPOSITION_WEAPONL);

						m_pWeaponR = pItem;
						pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_WEAPONR);
						bRet	= true;
					}
				}
			}
		}
		break;
	case	ITEMPOSITION_WEAPONL:
		{
			if(pItem->IsHoldEnable())
			{
				if(m_pWeaponR)
				{
					if( m_pWeaponR->IsWeapon1() && (pItem->IsWeapon1()||pItem->IsShield())
						|| m_pWeaponR->IsBow() && pItem->IsArrow() || m_pWeaponR->IsCrossBow() && pItem->IsDart() )
					{
						UnEquipOnly(nPosition);
						m_pWeaponL = pItem;
						pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_WEAPONL);
						UnequipMagicItem(ITEMPOSITION_WEAPONL);
						bRet	= true;
					}
				}
			}
		}
		break;
	case	ITEMPOSITION_RINGR:
		{
			if(pItem->IsRing())
			{
				UnEquipOnly(nPosition);
				m_pRingR = pItem;
				pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_RINGR);
				bRet	= true;
			}
		}
		break;
	case	ITEMPOSITION_RINGL:
		{
			if(pItem->IsBangle())
			{
				UnEquipOnly(nPosition);
				m_pRingL = pItem;
				pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_RINGL);
				bRet	= true;
			}
		}
		break;
	case	ITEMPOSITION_SHOES:
		{
			if(pItem->IsShoes())
			{
				UnEquipOnly(nPosition);
				m_pShoes = pItem;
				pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_SHOES);
				bRet	= true;
			}
		}
		break;
	case	ITEMPOSITION_MOUNT:
		{
			if(pItem->IsMount())
			{
				UnEquipOnly(nPosition);
				m_pMount = pItem;
				pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_MOUNT);
				bRet	= true;
			}
		}
		break;
	case	ITEMPOSITION_SPRITE:
		{
			if (pItem->IsSprite())
			{
				UnEquipOnly(nPosition);
				m_pSprite = pItem;
				pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_SPRITE);
				bRet	= true;
			}
		}
		break;
	case	ITEMPOSITION_MANTLE:
		{
			if (pItem->IsMantle())
			{
				UnEquipOnly(nPosition);
				m_pMantle = pItem;
				pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_MANTLE);
				bRet	= true;
			}
		}
		break;
	default:
		ASSERT(!"switch");
	}
	if(!bRet)
		AddItem(pItem, SYNCHRO_FALSE);

	if(bRet)
	{

		if(bSynchro)
		{
			CMsgItem msg;
			if(msg.Create(idItem, ITEMACT_EQUIP, nPosition))
				this->SendMsg(&msg);

			if(nPosition == ITEMPOSITION_HELMET
					|| nPosition == ITEMPOSITION_ARMOR
					|| nPosition == ITEMPOSITION_WEAPONR
					|| nPosition == ITEMPOSITION_WEAPONL
					|| nPosition == ITEMPOSITION_MANTLE
					|| nPosition == ITEMPOSITION_MOUNT )
			{
				CMsgPlayer msgPlayer;
				if (msgPlayer.Create(this->QueryRole()))
					this->BroadcastRoomMsg(&msgPlayer, EXCLUDE_SELF);
			}
		}

		CalcFightRate();
		EquipMagicItem(pItem, nPosition);
		return true;
	}
	else
	{
		return false;
	}
}

bool CUser::TryItem(OBJID idItem, int nPosition)
{
	CItemPtr pItem = GetItem(idItem);
	if(!pItem)
		return false;

	if (pItem->IsTaskItem())
		return false;

	if (pItem->GetInt(ITEMDATA_REQ_LEVEL) && pItem->GetInt(ITEMDATA_REQ_LEVEL) > GetLev())
		return false;

	if (pItem->IsNeedIdent())
		return false;

	if (pItem->GetInt(ITEMDATA_REQ_SEX) && 
			(pItem->GetInt(ITEMDATA_REQ_SEX) & (1<<GetSex())) == 0)
		return false;

	if(pItem->IsMount() && pItem->GetInt(ITEMDATA_AMOUNT) == 0)
		return false;

	if(this->GetMetempsychosis() && GetLev() >= 70)
		return true;

	if (pItem->GetInt(ITEMDATA_REQ_PROF) != 0)
	{
		int nRequireProfSort	= (pItem->GetInt(ITEMDATA_REQ_PROF)%1000)/10;
		int nRequireProfLevel	= pItem->GetInt(ITEMDATA_REQ_PROF)%10;

		int nProfSort  = this->GetProfessionSort();
		int nProfLevel = this->GetProfessionLevel();
		if (nRequireProfSort == 19)
		{
			if (nProfSort < 10)
				return false;
			else 
			{
				if (ITEMPOSITION_WEAPONL == nPosition)
					return false;
			}
		}
		else
		{
			if (nRequireProfSort != nProfSort)
				return false;
		}

		if (nProfLevel < nRequireProfLevel)
			return false;
	}

	if ((pItem->GetInt(ITEMDATA_REQ_FORCE) && pItem->GetInt(ITEMDATA_REQ_FORCE) > GetForce())
		|| (pItem->GetInt(ITEMDATA_REQ_DEX) && pItem->GetInt(ITEMDATA_REQ_DEX) > GetDex())
		|| (pItem->GetInt(ITEMDATA_REQ_HEALTH) && pItem->GetInt(ITEMDATA_REQ_HEALTH) > GetHealth())
		|| (pItem->GetInt(ITEMDATA_REQ_SOUL) && pItem->GetInt(ITEMDATA_REQ_SOUL) > GetSoul()))
	{
		return false;
	}

	return true;
}

bool CUser::ChkUseItem(CItem* pItem, IRole* pTarget)
{
	CHECKF (pItem);
	CHECKF (pTarget);

	USHORT	usTarget = pItem->GetInt(ITEMDATA_TARGET);
	if (usTarget == TARGET_NONE)
	{
		if (pTarget->GetID() == this->GetID())
			return true;
		else
			return false;
	}

	if (usTarget&TARGET_FORBIDDEN)
		return false;

	CUser* pUser = NULL;
	if (pTarget->QueryObj(OBJ_USER, IPP_OF(pUser)))
	{
		if ((usTarget&TARGET_SELF) && pUser->GetID() != this->GetID()
			|| (usTarget&TARGET_OTHERS) && pUser->GetID() == this->GetID())
			return false;

		if (((usTarget&TARGET_BODY) && pUser->IsAlive())
			|| (!(usTarget&TARGET_BODY) && !pUser->IsAlive()))
			return false;
	}
	else
	{
		CMonster* pMonster = NULL;
		if (!pTarget->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
			return false;

		if (!((usTarget&TARGET_MONSTER) && pMonster->IsMonster()))
			return false;

		CUser* pOwner = pMonster->QueryOwnerUser();
		if (pOwner)
		{
			if ((usTarget&TARGET_SELF) && pOwner->GetID() != this->GetID()
				|| (usTarget&TARGET_OTHERS) && pOwner->GetID() == this->GetID())
				return false;
		}

		if (((usTarget&TARGET_BODY) && pMonster->IsAlive())
			|| (!(usTarget&TARGET_BODY) && !pMonster->IsAlive()))
			return false;
	}

	return true;
}

bool CUser::UseItem(OBJID idItem, int nPosition, bool bSynchro)
{
	if (!this->TryItem(idItem, nPosition))
		return false;
		
	CItemPtr pItem = GetItem(idItem);
	if(!pItem)
		return false;

	if (!ChkUseItem(pItem, this->QueryRole()))
		return false;

	if(pItem->IsActionItem())
	{

		CHECKF(pItem->GetInt(ITEMDATA_ACTION));

		SetTaskItemID(pItem->GetID());
		GameAction()->ProcessAction(pItem->GetInt(ITEMDATA_ACTION), this, NULL, pItem);
		return true;
	}
	else if(pItem->IsEquipEnable())
		return EquipItem(pItem, nPosition, bSynchro);
	else if(pItem->IsEatEnable())
	{
		int	nAddLife	= pItem->GetInt(ITEMDATA_LIFE);
		int	nAddMana	= pItem->GetInt(ITEMDATA_MANA);

		DEBUG_TRY
		int nTimes = pItem->GetInt(ITEMDATA_ATKSPEED);
		if(nTimes == 0)
			nTimes = 3;
		IF_NOT(SpendItem(pItem))
			return false;

		if(nAddLife > 0)
		{
			int nFirstAdd	= (nTimes<2) ? nAddLife : 2*nAddLife/(nTimes+1);
			int nNextAdd	= (nTimes>=2) ? (nAddLife - nFirstAdd) / (nTimes - 1) : 0;
			int nLastAdd	= nAddLife - nFirstAdd;
			if (nTimes > 2)
				nLastAdd -= nNextAdd*(nTimes - 2);

			typedef std::vector<int>	ADDLIFE_LIST;
			ADDLIFE_LIST	setAddLife;
			if (m_setSlowHealUp2Life.Size() == 0)
			{
				AddAttrib(_USERATTRIB_LIFE, nFirstAdd, SYNCHRO_TRUE);
				this->BroadcastTeamLife();
			}
			else
				setAddLife.push_back(nFirstAdd);
			if (nNextAdd > 0)
			{				
				for (int i=1; i<nTimes-1; i++)
					setAddLife.push_back(nNextAdd);
			}
			if (nLastAdd > 0)
				setAddLife.push_back(nLastAdd);

			int nMinNum = __min(setAddLife.size(), m_setSlowHealUp2Life.Size());
			for (int i=0; i<nMinNum; i++)
			{
				if (setAddLife[i] > m_setSlowHealUp2Life[i])
					m_setSlowHealUp2Life[i] = setAddLife[i];
			}
			for (i=nMinNum; i<setAddLife.size(); i++)
				m_setSlowHealUp2Life.Push(setAddLife[i]);

			m_tSlowHealLife.Update();

			{
				if((IsCheater(_TYPE_WS)||IsCheater(_TYPE_FY)) && IsCheater(_TYPE_USE_LIFE) && ::RandGet(3)==0)
					KickoutCheat(_TYPE_USE_LIFE);
			}
		}
		else if (nAddLife < 0)
		{
			AddAttrib(_USERATTRIB_LIFE, nAddLife, SYNCHRO_TRUE);
			this->BroadcastTeamLife();
		}

		if(nAddMana > 0)
		{
			int nFirstAdd	= (nTimes<2) ? nAddMana : 2*nAddMana/(nTimes+1);
			int nNextAdd	= (nTimes>=2) ? (nAddMana - nFirstAdd) / (nTimes - 1) : 0;
			int nLastAdd	= nAddMana - nFirstAdd;
			if (nTimes > 2)
				nLastAdd -= nNextAdd*(nTimes - 2);
			
			typedef std::vector<int>	ADDMANA_LIST;
			ADDMANA_LIST	setAddMana;
			if (m_setSlowHealUp2Mana.Size() == 0)
			{
				AddAttrib(_USERATTRIB_MANA, nFirstAdd, SYNCHRO_TRUE);
			}
			else
				setAddMana.push_back(nFirstAdd);
			if (nNextAdd > 0)
			{				
				for (int i=1; i<nTimes-1; i++)
					setAddMana.push_back(nNextAdd);
			}
			if (nLastAdd > 0)
				setAddMana.push_back(nLastAdd);
			
			int nMinNum = __min(setAddMana.size(), m_setSlowHealUp2Mana.Size());
			for (int i=0; i<nMinNum; i++)
			{
				if (setAddMana[i] > m_setSlowHealUp2Mana[i])
					m_setSlowHealUp2Mana[i] = setAddMana[i];
			}
			for (i=nMinNum; i<setAddMana.size(); i++)
				m_setSlowHealUp2Mana.Push(setAddMana[i]);
			
			m_tSlowHealMana.Update();
			
			{
				if((IsCheater(_TYPE_WS)||IsCheater(_TYPE_FY)) && IsCheater(_TYPE_USE_MANA) && ::RandGet(3)==0)
					KickoutCheat(_TYPE_USE_MANA);
			}
		}
		else if (nAddMana < 0)
		{
			AddAttrib(_USERATTRIB_MANA, nAddMana, SYNCHRO_TRUE);
		}		
		DEBUG_CATCH("UseItem")

		UpdateWeight();
		return true;
	}

	return false;
}

bool CUser::UnEquipItem(int nPosition, bool bSynchro)
{
	if(!( nPosition >= ITEMPOSITION_EQUIPBEGIN && nPosition < ITEMPOSITION_EQUIPEND ))
		return false;

	if (QueryMagic())
		QueryMagic()->AbortMagic();

	CItem* pEquip = GetEquipItemByPos(nPosition);
	if(!pEquip)
		return false;

	if(nPosition == ITEMPOSITION_WEAPONR && m_pWeaponL && (m_pWeaponL->IsShield() || m_pWeaponL->IsArrowSort()))
	{
		if(!IsBackPackSpare(2, 0, ID_NONE, ITEMPOSITION_BACKPACK))
			return false;
	}
	else
	{
		if(!IsBackPackSpare(1, 0, ID_NONE, ITEMPOSITION_BACKPACK))
			return false;
	}

	CItemPtr pItem = UnEquipOnly(nPosition);
	CHECKF(pItem);

	if(!m_pWeaponR && m_pWeaponL)
	{
		if(m_pWeaponL->IsWeapon1())
		{
			m_pWeaponR = m_pWeaponL;
			m_pWeaponL = NULL;
		}
		else if(m_pWeaponL->IsShield() || m_pWeaponL->IsArrowSort())
		{
			UnEquipOnly(ITEMPOSITION_WEAPONL);
		}
	}

	if(bSynchro)
	{
		CMsgItem msg;
		if(msg.Create(pItem->GetID(), ITEMACT_UNEQUIP, nPosition))
			this->SendMsg(&msg);

		if(nPosition == ITEMPOSITION_HELMET
				|| nPosition == ITEMPOSITION_ARMOR
				|| nPosition == ITEMPOSITION_WEAPONR
				|| nPosition == ITEMPOSITION_WEAPONL
				|| nPosition == ITEMPOSITION_MANTLE )
		{
			CMsgPlayer msgPlayer;
			if (msgPlayer.Create(this->QueryRole()))
				this->BroadcastRoomMsg(&msgPlayer, EXCLUDE_SELF);
		}
	}

	if(GetMana() > GetMaxMana())
		SetAttrib(_USERATTRIB_MANA, GetMaxMana(), SYNCHRO_TRUE);

	CalcFightRate();
	return true;
}

CItem* CUser::UnEquipOnly(int nPosition)
{

	CItem* pItem = NULL;
	CItemPtr& refpEquip = GetEquipItemRef(nPosition);
	if (refpEquip == NULL)
		return NULL;

	CHECKF(!m_pPackage->IsPackFull(refpEquip));

	if(refpEquip)
	{
		pItem = refpEquip;
		m_pPackage->AddItem(pItem);

		refpEquip = NULL;

	}

	UnequipMagicItem(nPosition);
	return pItem;
}

void CUser::BuyItem (OBJID idNpc, OBJID idType)
{
	CNpc* pNpc; 
	if(!GetMap()->QueryObj(GetPosX(), GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
		return ;
	if(!pNpc->IsShopNpc())
		return;
	if(!pNpc->QueryShop()->IsOpen())
		return;

	CItemTypeData* pType = pNpc->QueryShop()->QueryItemType(idType);
	IF_NOT (pType)
		return;

	int nPrice = pType->GetInt(ITEMTYPEDATA_PRICE);
	nPrice = pNpc->QueryShop()->Rebate(nPrice, GetSynID(), GetSynRankShow());

	if(this->GetMoney() < nPrice)
	{
		this->SendSysMsg(STR_NOT_SO_MUCH_MONEY);
		return;
	}

	if(!AwardItem(idType, SYNCHRO_TRUE, CUser::IDENT_OK))
	{
		return;
	}

	ASSERT(this->SpendMoney(nPrice, SYNCHRO_TRUE));
	UpdateWeight();
}

void CUser::SellItem(OBJID idNpc, OBJID idItem)
{
	CNpc* pNpc; 
	if(!GetMap()->QueryObj(GetPosX(), GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
		return ;
	if(!pNpc->IsShopNpc())
		return;

	CItemPtr pItem = this->GetItem(idItem);
	if(!pItem)
	{
		this->SendSysMsg(STR_ITEM_NOT_FOUND);
		return;
	}

	if (!pItem->IsSellEnable())
	{
		this->SendSysMsg(STR_NOT_SELL_ENABLE);
		return;
	}

	if (pItem->IsNonsuchItem())
	{
		::MyLogSave("gmlog/sell_item", "%s(%u) sell item:[id=%u, type=%u], dur=%d, max_dur=%d", 
				this->GetName(),
				this->GetID(),
				pItem->GetID(), 
				pItem->GetInt(ITEMDATA_TYPE),
				pItem->GetInt(ITEMDATA_AMOUNT),
				pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
	}

	DEBUG_TRY
	DWORD	dwMoney = pItem->GetSellPrice();
	if(!this->EraseItem(idItem, SYNCHRO_TRUE))
	{
		this->SendSysMsg(STR_ITEM_INEXIST);
		return;
	}

	if(!this->GainMoney(dwMoney, SYNCHRO_TRUE))
		this->SendSysMsg(STR_MONEYBAG_FULL);
	DEBUG_CATCH("SellItem")

	UpdateWeight();
}

bool CUser::DropItem(OBJID idItem, int x, int y)
{
	CHECKF(GetMap()->IsLayItemEnable(x, y));

	ItemInfoStruct info;
	CItemPtr pItem = NULL;
	bool	bDropItem = false;
	int i;
	for(i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		CItemPtr& refpEquip = GetEquipItemRef(i);

		if(refpEquip && refpEquip->GetID() == idItem)
		{
			CMsgItem msg;
			if (msg.Create(refpEquip->GetID(), ITEMACT_DROPEQUIPMENT, i))
				this->SendMsg(&msg);

			char szPrompt[255];
			sprintf(szPrompt,STR_DROPITEM_PROMPT,refpEquip->GetStr(ITEMDATA_NAME));			
			this->SendSysMsg("%s", szPrompt);

			pItem	= refpEquip;
			refpEquip	= NULL;

			pItem->GetInfo(&info);
			bDropItem	= pItem->IsExchangeEnable();

			if (pItem->IsNonsuchItem())
			{
				::MyLogSave("gmlog/drop_item", "%s(%u) drop equip:[id=%u, type=%u], dur=%d, max_dur=%d", 
						this->GetName(),
						this->GetID(),
						pItem->GetID(), 
						pItem->GetInt(ITEMDATA_TYPE),
						pItem->GetInt(ITEMDATA_AMOUNT),
						pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
			}

			pItem->DeleteRecord();
			pItem->ReleaseByOwner();
			pItem = NULL;
			break;
		}
	}
	if(i >= ITEMPOSITION_EQUIPEND)
	{
		pItem = GetItem(idItem);
		if (pItem)
		{
			if (pItem->IsNonsuchItem())
			{
				::MyLogSave("gmlog/drop_item", "%s(%u) drop item:[id=%u, type=%u], dur=%d, max_dur=%d", 
						this->GetName(),
						this->GetID(),
						pItem->GetID(), 
						pItem->GetInt(ITEMDATA_TYPE),
						pItem->GetInt(ITEMDATA_AMOUNT),
						pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
			}

			if (pItem->IsDiscardable())
			{
				pItem->GetInfo(&info);
				bDropItem	= pItem->IsExchangeEnable();
				char szPrompt[255];
				sprintf(szPrompt,STR_DROPITEM_PROMPT,pItem->GetStr(ITEMDATA_NAME));			
				this->SendSysMsg("%s", szPrompt);
				EraseItem(idItem, SYNCHRO_TRUE);
				pItem = NULL;
			}
			else
			{
				this->SendSysMsg(STR_NOT_DISCARDABLE);
				return false;				
			}
		}
	}

	if(bDropItem)
	{
		POINT	pos;
		pos.x	= x;
		pos.y	= y;
		CMapItem* pMapItem = CMapItem::CreateNew();
		if(pMapItem)
		{
			IF_OK(pMapItem->Create(MapManager()->SpawnMapItemID(), GetMap(), pos, &info))
			{
				MapManager()->QueryMapItemSet()->AddObj(pMapItem);
			}
			else
			{
				this->SendSysMsg(STR_MAKE_ITEM_FAILED, pMapItem->GetInfo()->idType);
				pMapItem->ReleaseByOwner();
			}
		}
	}

	UpdateWeight();
	return true;
}

bool CUser::DropMoney (DWORD dwMoney, int x, int y)
{
	CHECKF(GetMap()->IsLayItemEnable(x, y));
	if(this->GetMoney() < dwMoney)
		return false;

	POINT	pos;
	pos.x	= x;
	pos.y	= y;
	CMapItem* pMapItem = CMapItem::CreateNew();
	if(pMapItem)
	{
		if(pMapItem->CreateMoney(MapManager()->SpawnMapItemID(), GetMap(), pos, dwMoney))
		{
			this->SpendMoney(dwMoney, SYNCHRO_TRUE);
			MapManager()->QueryMapItemSet()->AddObj(pMapItem);
			if (this->IsAlive())
				this->SendSysMsg(STR_DROP_MONEY_SUCC, dwMoney);
			else
				this->SendSysMsg(STR_DIE_DROP_MONEY, dwMoney);
		}
		else
		{
			this->SendSysMsg(STR_MAKE_MONEY_FAILED, dwMoney);
			pMapItem->ReleaseByOwner();
		}
	}

	return true;
}

bool CUser::SplitItem		(OBJID idItem, int nNum)
{

	CItemPtr pItem = GetItem(idItem);
	if(!pItem || !pItem->IsPileEnable() || nNum <= 0 || nNum >= pItem->GetInt(ITEMDATA_AMOUNT))
		return false;

	if (this->IsItemFull(0, pItem->GetInt(ITEMDATA_TYPE), pItem->GetInt(ITEMDATA_AMOUNTLIMIT)))
	{
		return false;
	}

	CItemPtr pOther = pItem->Split(nNum);
	CHECKF(pOther);
	AddItem(pOther, SYNCHRO_TRUE);

	{
		CMsgItem	msg;
		IF_OK(msg.Create(pItem->GetID(), ITEMACT_SYNCHRO_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNT)))
			SendMsg(&msg);
	}

	return true;
}

bool CUser::CombineItem		(OBJID idItem, OBJID idOther)
{
	CItemPtr pItem = GetItem(idItem);
	CItemPtr pOther = GetItem(idOther);
	if(!pItem || !pOther || idItem == idOther || !pItem->IsPileEnable() || pItem->GetInt(ITEMDATA_TYPE) != pOther->GetInt(ITEMDATA_TYPE))
		return false;

	int nNewNum		= pItem->GetInt(ITEMDATA_AMOUNT) + pOther->GetInt(ITEMDATA_AMOUNT);
	if(nNewNum > pItem->GetInt(ITEMDATA_AMOUNTLIMIT))
	{
		pOther->SetInt(ITEMDATA_AMOUNT, nNewNum - pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
		{
			CMsgItem	msg;
			IF_OK(msg.Create(pOther->GetID(), ITEMACT_SYNCHRO_AMOUNT, pOther->GetInt(ITEMDATA_AMOUNT)))
				SendMsg(&msg);
		}
		pItem->SetInt(ITEMDATA_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
		{
			CMsgItem	msg;
			IF_OK(msg.Create(pItem->GetID(), ITEMACT_SYNCHRO_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNT)))
				SendMsg(&msg);
		}
	}
	else
	{
		EraseItem(idOther, SYNCHRO_TRUE);
		pItem->SetInt(ITEMDATA_AMOUNT, nNewNum);
		{
			CMsgItem	msg;
			IF_OK(msg.Create(pItem->GetID(), ITEMACT_SYNCHRO_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNT)))
				SendMsg(&msg);
		}
	}

	return true;
}

CItem* CUser::CombineNewItem	(CItem* pItem, ItemInfoStruct* pInfo, bool bSynchro)
{
	CHECKF(CItem::IsCountable(pInfo->idType));
	CHECKF(pItem->GetInt(ITEMDATA_TYPE) == pInfo->idType);

	int nNewNum		= pItem->GetInt(ITEMDATA_AMOUNT) + pInfo->nAmount;
	if(nNewNum > pItem->GetInt(ITEMDATA_AMOUNTLIMIT))
	{
		pInfo->nAmount	= nNewNum - pItem->GetInt(ITEMDATA_AMOUNTLIMIT);

		CItemPtr pOther = CItem::CreateNew();
		CHECKF(pOther);
		if(!pOther->Create(GameDataDefault()->GetGameItemData(), pInfo))
		{
			pOther->ReleaseByOwner();
			return NULL;
		}

		this->AddItem(pOther, bSynchro);

		pItem->SetInt(ITEMDATA_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
		if(bSynchro)
		{
			CMsgItem	msg;
			IF_OK(msg.Create(pItem->GetID(), ITEMACT_SYNCHRO_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNT)))
				SendMsg(&msg);
		}

		return pOther;
	}
	else
	{
		pItem->SetInt(ITEMDATA_AMOUNT, nNewNum);
		if(bSynchro)
		{
			CMsgItem	msg;
			IF_OK(msg.Create(pItem->GetID(), ITEMACT_SYNCHRO_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNT)))
				SendMsg(&msg);
		}

		return pItem;
	}
}

CItem* CUser::FindCombineItem	(OBJID idType)
{
	return m_pPackage->FindCombineItem(idType);
}

bool CUser::SpendArrow()
{
	CItem* pArrow = GetEquipItemByPos(ITEMPOSITION_WEAPONL);
	if(!pArrow)
		return false;
	CHECKF(pArrow->IsArrowSort());

	return SpendItem(pArrow, 1, ITEMPOSITION_WEAPONL);
}

bool CUser::SpendItem(CItem* pItem, int nNum, int nPosition, bool bSynchro)
{
	if(pItem->IsPileEnable() && pItem->GetInt(ITEMDATA_AMOUNT) > nNum)
	{
		pItem->SetInt(ITEMDATA_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNT) - nNum);

		if(bSynchro)
		{
			CMsgItem	msg;
			IF_OK(msg.Create(pItem->GetID(), ITEMACT_SYNCHRO_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNT)))
				SendMsg(&msg);
		}
	}
	else
	{
		if(pItem->IsPileEnable())
			ASSERT(pItem->GetInt(ITEMDATA_AMOUNT) == nNum);

		if(nPosition >= ITEMPOSITION_PACK_BEGIN && nPosition < ITEMPOSITION_PACK_END)
			EraseItem(pItem->GetID(), bSynchro);
		else
		{
			ASSERT(nPosition >= ITEMPOSITION_EQUIPBEGIN && nPosition < ITEMPOSITION_EQUIPEND);
			EraseEquip(nPosition, bSynchro);
		}
	}

	UpdateWeight();
	return true;
}

bool CUser::SpendItemByType(OBJID idType, bool bSynchro)
{
	CHECKF(idType);

	CItem* pItem = GetTaskItemByType(idType);
	if(!pItem)
		return false;

	if(pItem->IsExpend() && pItem->GetInt(ITEMDATA_AMOUNT) > 1)
	{
		pItem->SetInt(ITEMDATA_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNT) - 1);

		if(bSynchro)
		{
			CMsgItem	msg;
			IF_OK(msg.Create(pItem->GetID(), ITEMACT_SYNCHRO_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNT)))
				SendMsg(&msg);
		}
	}
	else
	{
		if (pItem->IsNonsuchItem())
		{
			::MyLogSave("gmlog/SpendItemByType", "%s(%u) Spend item:[id=%u, type=%u], dur=%d, max_dur=%d", 
					this->GetName(),
					this->GetID(),
					pItem->GetID(), 
					pItem->GetInt(ITEMDATA_TYPE),
					pItem->GetInt(ITEMDATA_AMOUNT),
					pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
		}

		EraseItem(pItem->GetID(), bSynchro);
	}

	UpdateWeight();
	return true;
}

bool CUser::SpendEquipItem(int nSubType, int nNum, bool bSynchro)
{
	CHECKF(nNum > 0);

	CItem* pItem = NULL;
	if (m_pWeaponR && m_pWeaponR->GetItemSubType() == nSubType && m_pWeaponR->GetInt(ITEMDATA_AMOUNT) >= nNum)
		pItem = m_pWeaponR;
	else if (m_pWeaponL && m_pWeaponL->GetItemSubType() == nSubType && m_pWeaponL->GetInt(ITEMDATA_AMOUNT) >= nNum)
		pItem = m_pWeaponL;
	IF_NOT(pItem)
		return false;

	ASSERT(pItem->IsExpend() && pItem->GetInt(ITEMDATA_AMOUNT) >= nNum);

	if(pItem->IsExpend() && pItem->GetInt(ITEMDATA_AMOUNT) > nNum)
	{
		pItem->SetInt(ITEMDATA_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNT) - nNum);

		if(bSynchro)
		{
			CMsgItem	msg;
			IF_OK(msg.Create(pItem->GetID(), ITEMACT_SYNCHRO_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNT)))
				SendMsg(&msg);
		}
	}
	else
	{
		if (pItem->IsNonsuchItem())
		{
			::MyLogSave("gmlog/SpendEquipItem", "%s(%u) Spend item:[id=%u, type=%u], dur=%d, max_dur=%d", 
					this->GetName(),
					this->GetID(),
					pItem->GetID(), 
					pItem->GetInt(ITEMDATA_TYPE),
					pItem->GetInt(ITEMDATA_AMOUNT),
					pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
		}

		this->EraseEquip(pItem->GetInt(ITEMDATA_POSITION), bSynchro);
	}

	UpdateWeight();
	return true;
}

bool CUser::RepairItem		(OBJID idItem, bool bSynchro)
{
	CHECKF(idItem);
	CItemPtr pItem = GetEquipItem(idItem);
	if(!pItem)
		pItem = GetItem(idItem);

	if(!( pItem && pItem->IsRepairEnable() && pItem->GetInt(ITEMDATA_AMOUNTLIMIT) > pItem->GetInt(ITEMDATA_AMOUNT) ))
	{
		this->SendSysMsg(STR_REPAIR_FAILED);	
		return false;
	}

	int nMoney		= pItem->CalcRepairMoney();
	int	nRepair		= pItem->GetInt(ITEMDATA_AMOUNTLIMIT) - pItem->GetInt(ITEMDATA_AMOUNT);
	if(nRepair <= 0)
		return true;

	if (nMoney > 0 && !this->SpendMoney(nMoney, SYNCHRO_TRUE))
	{
		this->SendSysMsg(STR_REPAIR_NO_MONEY_d, nMoney);	
		return false;
	}

	CHECKF(pItem->IsEquipment());

	if (pItem->GetInt(ITEMDATA_AMOUNT) < pItem->GetInt(ITEMDATA_AMOUNTLIMIT) / 2)
	{
		if(::RandGet(100) < 5)
			pItem->SetInt(ITEMDATA_AMOUNTLIMIT, ::CutTrail(1, pItem->GetInt(ITEMDATA_AMOUNTLIMIT) - 1));
	}
	else if(pItem->GetInt(ITEMDATA_AMOUNT) < pItem->GetInt(ITEMDATA_AMOUNTLIMIT) / 10)
	{
		if(::RandGet(100) < 10)
			pItem->SetInt(ITEMDATA_AMOUNTLIMIT, ::CutTrail(1, pItem->GetInt(ITEMDATA_AMOUNTLIMIT) - 1));
	}
	else
	{
		if(::RandGet(100) < 80)
			pItem->SetInt(ITEMDATA_AMOUNTLIMIT, ::CutTrail(1, pItem->GetInt(ITEMDATA_AMOUNTLIMIT) - 1));
	}

	pItem->SetInt(ITEMDATA_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNTLIMIT), true);

	if (bSynchro)
	{
		CMsgItemInfo msg;
		CHECKF(msg.Create(pItem, ITEMINFO_UPDATE));
		SendMsg(&msg);
	}

	return true;
}

bool CUser::RepairAll		(bool bSynchro)
{

	return false;
}

bool CUser::IdentItem		(OBJID idItem, bool bSynchro)
{
	CHECKF(idItem);
	CItemPtr pItem = GetEquipItem(idItem);
	if(!pItem)
		pItem = GetItem(idItem);
	if(!( pItem && pItem->IsNeedIdent() ))
		return false;

	int  nQuality = pItem->GetQuality();
	int  nRate=100;
	
	int	nMoney	= pItem->CalcIdentMoney();
	if(nMoney && GetMoney() < nMoney)
		return false;	
	if(nMoney)
		this->SpendMoney(nMoney, SYNCHRO_TRUE);

	if(::RandGet(100) < nRate)
	{
		pItem->SetIdent(0, UPDATE_FALSE);

		char szBuff[255];
		if(nQuality==QUALITY_ZERO)
			sprintf(szBuff,STR_IDENT_NORMAL,pItem->GetStr(ITEMDATA_NAME));
		else if(nQuality==QUALITY_ONE)
			sprintf(szBuff,STR_IDENT_QUALITY_ONE, pItem->GetStr(ITEMDATA_NAME));
		else if(nQuality==QUALITY_TWO)
			sprintf(szBuff,STR_IDENT_QUALITY_TWO, pItem->GetStr(ITEMDATA_NAME));
		else if(nQuality==QUALITY_THREE)
			sprintf(szBuff,STR_IDENT_QUALITY_THREE, pItem->GetStr(ITEMDATA_NAME));
		else if(nQuality==QUALITY_FOUR)
			sprintf(szBuff,STR_IDENT_QUALITY_FOUR, pItem->GetStr(ITEMDATA_NAME));
		
		this->SendSysMsg("%s", szBuff);

		if(bSynchro)
		{
			CMsgItemInfo	msg;
			CHECKF(msg.Create(pItem));
			SendMsg(&msg);
		}
		return true;
	}		
	else
	{
		if(nQuality==QUALITY_ZERO)
			nRate = 70;
		else if(nQuality==QUALITY_ONE||nQuality==QUALITY_TWO)
			nRate = 50;
		else if(nQuality==QUALITY_THREE||nQuality==QUALITY_FOUR)
			nRate = 30;
		if(::RandGet(100) < nRate)
		{
			this->EraseItem(idItem,true);
			SendSysMsg(STR_ACTION_IDENT_FAIL_DISAPPEAR);
		}
		else
		{
			SendSysMsg(STR_ACTION_IDENT_FAIL);
		}		
		return false;
	}
}				

void CUser::EmbedGem (OBJID idItem, OBJID idGem, int nPos)
{
	CItem* pItem = this->GetItem(idItem);
	IF_NOT (pItem)
		return;

	CItem* pGem	= this->GetItem(idGem);
	if (!pGem || idGem == idItem || !pGem->IsGem())
		return;
 
	nPos = __min(2, __max(1, nPos));

	ItemInfoStruct info;
	pItem->GetInfo(&info);

	switch(nPos)
	{
	case 1:
		{
			IF_OK (GEM_HOLE == info.nGem1)
			{
				pItem->SetInt(ITEMDATA_GEM1, pGem->GetInt(ITEMDATA_TYPE)%1000);

				int nDurEffect = pItem->GetGemDurEffect(pGem->GetInt(ITEMDATA_TYPE));
				if (nDurEffect != 0)
				{
					int nDur = pItem->GetInt(ITEMDATA_AMOUNTLIMIT);
					pItem->SetInt(ITEMDATA_AMOUNTLIMIT, nDur*(100+nDurEffect)/100);
				}

				DEBUG_TRY
				pItem->SaveInfo();
				ASSERT(EraseItem(idGem, SYNCHRO_TRUE));
				DEBUG_CATCH("EmbedGem2")
			}
		}
		break;

	case 2:
		{
			IF_OK (GEM_HOLE == info.nGem2)
			{
				pItem->SetInt(ITEMDATA_GEM2, pGem->GetInt(ITEMDATA_TYPE)%1000);

				int nDurEffect = pItem->GetGemDurEffect(pGem->GetInt(ITEMDATA_TYPE));
				if (nDurEffect != 0)
				{
					int nDur = pItem->GetInt(ITEMDATA_AMOUNTLIMIT);
					pItem->SetInt(ITEMDATA_AMOUNTLIMIT, nDur*(100+nDurEffect)/100);
				}

				DEBUG_TRY
				pItem->SaveInfo();
				ASSERT(EraseItem(idGem, SYNCHRO_TRUE));
				DEBUG_CATCH("EmbedGem2")
			}
		}
		break;

	default:
		{
			::LogSave("invalid pos:%u in gem embed.", nPos);
			return;
		}
		break;
	}

	CMsgItemInfo msg;
	IF_OK (msg.Create(pItem, ITEMINFO_UPDATE))
		this->SendMsg(&msg);
}

void CUser::TakeOutGem (OBJID idItem, int nPos)
{
	CItem* pItem = this->GetItem(idItem);
	IF_NOT (pItem)
		return;

	nPos = __min(2, __max(1, nPos));

	ItemInfoStruct info;
	pItem->GetInfo(&info);

	switch(nPos)
	{
	case 1:
		{
			IF_OK (GEM_NONE != info.nGem1 && GEM_HOLE != info.nGem1)
			{
				pItem->SetInt(ITEMDATA_GEM1, GEM_HOLE);

				OBJID idGemType = 700000+info.nGem1;
				int nDurEffect = pItem->GetGemDurEffect(idGemType);
				if (nDurEffect != 0)
				{
					int nDur = pItem->GetInt(ITEMDATA_AMOUNTLIMIT);
					pItem->SetInt(ITEMDATA_AMOUNTLIMIT, __max(0, nDur*100/(100+nDurEffect)));

					if (pItem->GetInt(ITEMDATA_AMOUNT) > pItem->GetInt(ITEMDATA_AMOUNTLIMIT))
						pItem->SetInt(ITEMDATA_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
				}

				pItem->SaveInfo();
			}
		}
		break;

	case 2:
		{
			IF_OK (GEM_NONE != info.nGem2 && GEM_HOLE != info.nGem2)
			{
				pItem->SetInt(ITEMDATA_GEM2, GEM_HOLE);

				OBJID idGemType = 700000+info.nGem2;
				int nDurEffect = pItem->GetGemDurEffect(idGemType);
				if (nDurEffect != 0)
				{
					int nDur = pItem->GetInt(ITEMDATA_AMOUNTLIMIT);
					pItem->SetInt(ITEMDATA_AMOUNTLIMIT, __max(0, nDur*100/(100+nDurEffect)));

					if (pItem->GetInt(ITEMDATA_AMOUNT) > pItem->GetInt(ITEMDATA_AMOUNTLIMIT))
						pItem->SetInt(ITEMDATA_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
				}

				pItem->SaveInfo();
			}
		}
		break;

	default:
		{
			::LogSave("invalid pos:%u in gem take out.", nPos);
			return;
		}
		break;
	}

	CMsgItemInfo msg;
	IF_OK (msg.Create(pItem, ITEMINFO_UPDATE))
		this->SendMsg(&msg);
}

void CUser::UpdateWeight()
{
	m_bUpdateWeight	= true;
}

bool CUser::Court	(OBJID idTarget)
{
	if (this->IsMarried())
		return false;

	CUser* pTargetUser = this->FindAroundUser(idTarget);
	if (!pTargetUser)
		return false;
		
	if (this->GetSex() == pTargetUser->GetSex())
		return false;
	
	this->SetApply(CUser::APPLY_MARRY, idTarget);

	CMsgInteract msg;
	IF_OK (msg.Create(INTERACT_COURT, this->GetID(), idTarget, 0, 0))
		pTargetUser->SendMsg(&msg);

	return true;
}

bool CUser::Marry	(OBJID idTarget)
{
	if (this->IsMarried())
		return false;

	CUser* pTargetUser = this->FindAroundUser(idTarget);
	if (!pTargetUser)
		return false;
			
	if (pTargetUser->FetchApply(CUser::APPLY_MARRY) != this->GetID())
		return false;
	
	this->UpdateMate(pTargetUser->GetName(), true);
	pTargetUser->UpdateMate(this->GetName(), true);

	MSGBUF szMsg;
	sprintf(szMsg, STR_MARRY, this->GetName(), pTargetUser->GetName());

	CMsgTalk msg;
	IF_OK_ (msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xff0000, _TXTATR_GM))
		UserManager()->BroadcastMsg(&msg);

	return true;
}

bool CUser::Divorce	(void)
{
	if (!this->IsMarried())
		return false;
		
	CUser* pMate = UserManager()->GetUser(this->GetMate());

	IDatabase* pDb = Database();
	
	MSGBUF szMsg;
	sprintf(szMsg, STR_DIVORCE, this->GetName(), this->GetMate());
	this->BroadcastRoomMsg(szMsg, true);

	if (pMate)
		pMate->UpdateMate(NOMATE_NAME, true);
	else
	{
		char szSQL[1024] = "";
		sprintf(szSQL, "UPDATE %s SET mate='%s' WHERE name='%s' LIMIT 1", _TBL_USER, NOMATE_NAME, CDbText(this->GetMate()).Str());
		pDb->ExecuteSQL(szSQL);
	}

	this->UpdateMate(NOMATE_NAME, true);
	return true;
}

void CUser::UpdateMate	(const char* pszName, bool bUpdate)
{
	IF_NOT (pszName && strlen(pszName) < _MAX_NAMESIZE)
		return;

	m_data.SetMate(pszName, true);
	if (bUpdate)
	{
		CMsgName msg;
		IF_OK (msg.Create(NAMEACT_MATE, pszName, this->GetID()))
			this->SendMsg(&msg);
	}
}

bool CUser::IsMarried(void)
{
	const char* pszMate = this->GetMate();
	return (0 != strcmp(pszMate, NOMATE_NAME));
}

bool CUser::IsMate(CUser* pUser)
{
	IF_NOT (pUser)
		return false;

	return (0 == strcmp(this->GetMate(), pUser->GetName()));
}

void CUser::UpdateEquipmentDurability(void)
{
	for(int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		if (i == ITEMPOSITION_RINGR || 
				i == ITEMPOSITION_RINGL ||
					i == ITEMPOSITION_WEAPONR ||
						i == ITEMPOSITION_WEAPONL)
			continue;

		this->AddEquipmentDurability(i, -1);
	}
}

void CUser::AddEquipmentDurability(int nPosition, int nAddValue)
{
	ASSERT(nAddValue < 0);

	CItemPtr& refpEquip = this->GetEquipItemRef(nPosition);
	if (!refpEquip || refpEquip->IsExpend() || refpEquip->IsNeverWear())
		return;

	int nOldDur	= refpEquip->GetInt(ITEMDATA_AMOUNT);
	int nDurability = __max(0, refpEquip->GetInt(ITEMDATA_AMOUNT)+nAddValue);
	refpEquip->SetInt(ITEMDATA_AMOUNT, nDurability);

	if (nDurability < 100)
	{
		if ((nDurability%10) == 0)
			this->SendSysMsg(_TXTATR_GM, STR_DAMAGED_REPAIR, refpEquip->GetStr(ITEMDATA_NAME));
	}	
	else if (nDurability < 200)
	{
		if ((nDurability%20) == 0)
			this->SendSysMsg(_TXTATR_GM, STR_DURABILITY_REPAIR, refpEquip->GetStr(ITEMDATA_NAME));
	}
	
	if (nOldDur/100 != nDurability/100 
			|| nDurability <= 0)
	{
		CMsgItem msg;
		if (msg.Create(nPosition, ITEMACT_DURABILITY, nDurability))
			this->SendMsg(&msg);
		
		if (nDurability == 0 && !refpEquip->IsMount())
		{
			::MyLogSave("gmlog/wareout_item", "%s(%u) wear out item:[id=%u, type=%u], dur=%d, max_dur=%d", 
					this->GetName(),
					this->GetID(),
					refpEquip->GetID(), 
					refpEquip->GetInt(ITEMDATA_TYPE),
					refpEquip->GetInt(ITEMDATA_AMOUNT),
					refpEquip->GetInt(ITEMDATA_AMOUNTLIMIT));

			EraseEquip(nPosition, SYNCHRO_TRUE);
		}
		else
			refpEquip->SaveInfo();
	}
}

int CUser::GetWeight()
{
	if(m_bUpdateWeight)
	{
		m_nAllWeight = 0;
		if(m_pHelmet)
			m_nAllWeight	+= m_pHelmet->GetWeight();
		if(m_pNecklace)
			m_nAllWeight	+= m_pNecklace->GetWeight();
		if(m_pArmor)
			m_nAllWeight	+= m_pArmor->GetWeight();
		if(m_pWeaponR)
			m_nAllWeight	+= m_pWeaponR->GetWeight();
		if(m_pWeaponL)
			m_nAllWeight	+= m_pWeaponL->GetWeight();
		if(m_pRingR)
			m_nAllWeight	+= m_pRingR->GetWeight();
		if(m_pRingL)
			m_nAllWeight	+= m_pRingL->GetWeight();
		if(m_pShoes)
			m_nAllWeight	+= m_pShoes->GetWeight();
		if(m_pMount)
			m_nAllWeight	+= m_pMount->GetWeight();
		if(m_pSprite)
			m_nAllWeight	+= m_pSprite->GetWeight();
		if(m_pMantle)
			m_nAllWeight	+= m_pMantle->GetWeight();

		m_nAllWeight	+= m_pPackage->GetWeight();

		m_bUpdateWeight = false;
	}

	return m_nAllWeight;
}

bool CUser::PickMapItem(OBJID idItem)
{
	CMapItem* pMapItem = MapManager()->QueryMapItem(idItem);
	if (!pMapItem)
		return false;

	if (this->GetDistance(pMapItem->QueryMapThing()) > PICKMAPITEMDIST_LIMIT)
	{
		this->SendSysMsg(STR_FAR_CANNOT_PICK);
		return false;
	}

	if (!pMapItem->IsMoney() && 
		this->IsItemFull(pMapItem->GetWeight(), pMapItem->GetType(), pMapItem->GetInfo()->nAmountLimit))
	{
		this->SendSysMsg(STR_FULL_CANNOT_PICK);
		return false;
	}

	OBJID idOwner = pMapItem->GetPlayerID();
	if (pMapItem->IsPriv() && idOwner != GetID())
	{
		CUser* pOwner = UserManager()->GetUser(idOwner);
		if (!(pOwner && this->IsMate(pOwner)))
		{
			CTeam* pTeam = this->GetTeam();
			if (pTeam && pTeam->IsTeamMember(idOwner)
					&& (pMapItem->IsMoney() && !pTeam->IsCloseMoney() || !pMapItem->IsMoney() && !pTeam->IsCloseItem() || pMapItem->IsGem() && !pTeam->IsCloseGemAccess())
					&& !(pMapItem->GetType() == TYPE_DRAGONBALL || pMapItem->GetType() == TYPE_SHOOTINGSTAR) )
			{
				
			}
			else
			{
				SendSysMsg(STR_OTHERS_ITEM);
				return false;
			}
		}
	}

	if (pMapItem->IsMoney())
	{
		int	nMoney = pMapItem->GetAmount();
		if (this->GetMoney() + nMoney > _MAX_MONEYLIMIT)
		{
			SendSysMsg(STR_TOOMUCH_MONEY);
			return false;
		}
		MapManager()->QueryMapItemSet()->DelObj(pMapItem->GetID());
		GainMoney(nMoney, SYNCHRO_TRUE);

		if(nMoney >= PICK_MORE_MONEY)
		{
			CMsgAction	msg;
			IF_OK(msg.Create(GetID(), GetPosX(), GetPosY(), GetDir(), actionGetMoney, nMoney))
				SendMsg(&msg);
		}

		this->SendSysMsg(STR_PICK_MONEY, nMoney);
	}
	else
	{
		CItem* pItem=NULL;
		ItemInfoStruct info;
		memcpy(&info, pMapItem->GetInfo(), sizeof(info));
		info.idOwner	= GetID();
		info.idPlayer	= GetID();
		info.nPosition	= this->QueryPackage()->GetItemPositionByType(info.idType);

		DEBUG_TRY{
			MapManager()->QueryMapItemSet()->DelObj(pMapItem->GetID());
			pItem = this->AwardItem(&info, SYNCHRO_TRUE);
		}DEBUG_CATCH("CUser::PickMapItem")

		if(pItem)
		{
			if (pItem->IsNonsuchItem())
			{
				::MyLogSave("gmlog/pick_item", "%s(%u) pick item:[id=%u, type=%u], dur=%d, max_dur=%d", 
						this->GetName(),
						this->GetID(),
						pItem->GetID(), 
						pItem->GetInt(ITEMDATA_TYPE),
						info.nAmount,
						info.nAmountLimit);
			}

			if(pItem->IsNeedIdent())
				this->SendSysMsg(STR_GOT_IDENT_ITEM, pItem->GetStr(ITEMDATA_NAME));
			else
				this->SendSysMsg(STR_GOT_ITEM, pItem->GetStr(ITEMDATA_NAME));
		}
	}

	CMsgMapItem msg;
	IF_OK (msg.Create(this->GetID(), this->GetPosX(), this->GetPosY(), MSGMAPITEM_PICK))
		this->BroadcastRoomMsg(&msg, EXCLUDE_SELF);

	return true;
}

bool CUser::CreateSquareDeal(CUser* pTarget)
{
	ISquareDeal* pSquareDeal = CSquareDeal::CreateNew();
	CHECKF(pSquareDeal);

	if (pSquareDeal->Create(&m_ifaceSquareDeal, &pTarget->m_ifaceSquareDeal))
		return true;

	pSquareDeal->Release();
	return false;
}

void CUser::XUserSquareDeal::CheckDistance()
{
	if(!m_pSquareDeal)
		return ;

	if(m_pSquareDeal->GetTarget()->GetMapID() == This()->GetMapID() 
			&& m_pSquareDeal->GetTarget()->GetDistance(This()->GetPosX(), This()->GetPosY()) <= CELLS_PER_VIEW)
		return ;

	m_pSquareDeal->Release();
	return ;
}

bool CUser::XUserSquareDeal::Create(ISquareDeal* pSquareDeal)
{
	if(m_pSquareDeal)
		return false;

	m_pSquareDeal = pSquareDeal;

	CMsgTrade	msg;
	CHECKF(msg.Create(_TRADE_OPEN, m_pSquareDeal->GetTarget()->GetID()));
	This()->SendMsg(&msg);

	return true;
}

ULONG CUser::XUserSquareDeal::Release()
{
	CHECKF(m_pSquareDeal);

	m_pSquareDeal = NULL;
	return 1;
}

bool CUser::XUserSquareDeal::AddItem(CItem* pItem, int nAmount, int nAllWeight)
{
	CHECKF(m_pSquareDeal);
	CHECKF (pItem);

	IUserPackage* pPackage = This()->QueryPackage();
	if (!pPackage)
		return false;
	int nPosition = pPackage->GetItemPosition(pItem);
	if(!This()->IsBackPackSpare(nAmount, nAllWeight, ID_NONE, nPosition))
		return false;

	CMsgItemInfo	msg;
	CHECKF(msg.Create(pItem, ITEMINFO_TRADE));
	This()->SendMsg(&msg);

	return true;
}

bool CUser::XUserSquareDeal::AddMoney(int nMoney, int nHaving)
{
	CHECKF(m_pSquareDeal);

	if(This()->GetMoney() + nHaving + nMoney > _MAX_MONEYLIMIT)
		return false;

	CMsgTrade	msg;
	if (nMoney == nHaving)
	{
		CHECKF(msg.Create(_TRADE_MONEYALL, nMoney + 1));
		This()->SendMsg(&msg);
		CHECKF(msg.Create(_TRADE_MONEYALL, -1));
	}
	else
		CHECKF(msg.Create(_TRADE_MONEYALL, nMoney));
	This()->SendMsg(&msg);

	return true;
}

void CUser::XUserSquareDeal::ClickOK()
{
	CHECK(m_pSquareDeal);

	CMsgTrade	msg;
	CHECK(msg.Create(_TRADE_OK, 0));
	This()->SendMsg(&msg);

	return ;
}
bool CUser::SendStorageInfo(OBJID idNpc, int nPosition)
{
	if(!m_pStorage)
		m_pStorage	= CPackage::CreateNew();
	CHECKF(m_pStorage);
	idNpc	= STORAGE_NPC_ID;
	CHECKF(m_pStorage->Create(nPosition, idNpc, GetID(), Database()));
	return m_pStorage->SendInfo(this);
}

bool CUser::CheckIn(OBJID idNpc, CItem* pItem, bool bUpdate, int nPosition)
{
	if(!m_pStorage)
		m_pStorage	= CPackage::CreateNew();
	CHECKF(m_pStorage);	
	idNpc	= STORAGE_NPC_ID;
	CHECKF(m_pStorage->Create(nPosition, idNpc, GetID(), Database()));
	return m_pStorage->CheckIn(this, pItem, bUpdate);
}

CItem* CUser::CheckOut(OBJID idNpc, OBJID idItem, bool bUpdate, int nPosition)
{
	CHECKF(m_pStorage);
	idNpc   = STORAGE_NPC_ID;
	CHECKF(m_pStorage->Create(nPosition, idNpc, GetID(), Database()));
	return m_pStorage->CheckOut(this, idItem, bUpdate);
}

OBJID CUser::ChkUpEqQuality	(CItem* pItem, bool bSendHint)
{
	if (!(pItem && pItem->IsEquipment()))
		return ID_NONE;

	if (pItem->GetInt(ITEMDATA_AMOUNT) < pItem->GetInt(ITEMDATA_AMOUNTLIMIT))
	{
		if (bSendHint)
			this->SendSysMsg(STR_REPAIR_THEN_IMPROVE);
		
		return ID_NONE;
	}

	int nQuality = pItem->GetQuality();
	if (nQuality < 3 || nQuality >= 9)
	{
		if (bSendHint)
			this->SendSysMsg(STR_SUPERIOR_ALREADY);
		
		return ID_NONE;
	}

	OBJID idType = pItem->GetInt(ITEMDATA_TYPE);
	if (nQuality < 5)
		idType		= (idType/10)*10+5;
		
	OBJID idNewType = idType+1;
	if (!ItemType()->QueryItemType(idNewType))
	{
		if (bSendHint)
			this->SendSysMsg(STR_CONNOT_IMPROVE);

		return ID_NONE;
	}

	return idNewType;
}

OBJID CUser::ChkUpEqLevel	(CItem* pItem, bool bSendHint)
{
	if (!(pItem && pItem->IsEquipment()))
		return ID_NONE;

	switch(pItem->GetItemSubType())
	{
	case 112:
	case 135:
	case 136:
	case 137:
	case 138:
	case 139:
		{
			if (bSendHint)
				this->SendSysMsg(STR_UPGRADE_NOMORE);

			return ID_NONE;
		}
		break;
	}

	int nQuality = pItem->GetQuality();
	if (nQuality < 3)
		return ID_NONE;

	if (pItem->GetInt(ITEMDATA_AMOUNT)/100 < pItem->GetInt(ITEMDATA_AMOUNTLIMIT)/100)
	{
		if (bSendHint)
			this->SendSysMsg(STR_REPAIR_THEN_UPGRADE);

		return ID_NONE;
	}

	OBJID idType	= pItem->GetInt(ITEMDATA_TYPE);
	OBJID idNewType = idType;
	if (pItem->IsShield() || pItem->IsArmor() || pItem->IsHelmet())
	{
		if ((idType/10)%10 >= 9)
		{
			if (pItem->IsArmor())
			{
				idNewType += 5000;
			}
			else if (pItem->IsHelmet())
			{
				int nThousand = (idType/1000)%10;
				idNewType -= nThousand*1000;
				idNewType += 2000;

				int nTen = (idType/10)%10;
				idNewType -= nTen*10;
				idNewType += nThousand*10;
			}

			if (idType == idNewType)
			{
				if (bSendHint)
					this->SendSysMsg(STR_UPGRADE_NOMORE);

				return ID_NONE;
			}
			else
			{
				if (ItemType()->QueryItemType(idNewType))
				{
					return idNewType;
				}
				else
				{
					if (bSendHint)
						this->SendSysMsg(STR_UPGRADE_NOMORE);

					return ID_NONE;
				}
			}
		}

		while(true)
		{
			idNewType += 10;
			if (ItemType()->QueryItemType(idNewType))
				break;

			if ((idNewType/10)%10 >= 9)
			{
				if (bSendHint)
					this->SendSysMsg(STR_UPGRADE_NOMORE);

				return ID_NONE;
			}		
		}
	}
	else
	{
		if ((idType/10)%100 >= 22)
		{
			if (bSendHint)
				this->SendSysMsg(STR_UPGRADE_NOMORE);

			return ID_NONE;
		}

		while (true)
		{
			idNewType += 10;

			if (ItemType()->QueryItemType(idNewType))
				break;

			if ((idNewType%1000)/10 >= 22)
			{
				if (bSendHint)
					this->SendSysMsg(STR_UPGRADE_NOMORE);

				return ID_NONE;
			}
		}
	}

	return idNewType;
}

bool CUser::GetUpEpQualityInfo	(CItem* pItem, int& nChance, OBJID& idNewType, bool bSendHint)
{
	idNewType = this->ChkUpEqQuality(pItem, bSendHint);
	if (ID_NONE == idNewType)
		return false;

	nChance = 100;
	switch(pItem->GetQuality())
	{
	case 6:
		nChance = 50;
		break;

	case 7:
		nChance = 33;
		break;

	case 8:
		nChance = 20;
		break;

	default:
		nChance = 100;
		break;
	}

	int nFactor = pItem->GetInt(ITEMDATA_REQ_LEVEL);
	if (nFactor > 70 )
		nChance = nChance*(100-(nFactor-70)*1.0)/100;

	nChance = __max(1, nChance);
	return true;
}

bool CUser::GetUpEpLevelInfo	(CItem* pItem, int& nChance, OBJID& idNewType, bool bSendHint)
{
	idNewType = this->ChkUpEqLevel(pItem, bSendHint);
	if (ID_NONE == idNewType)
		return false;

	OBJID idType = pItem->GetInt(ITEMDATA_TYPE);

	nChance = 100;
	if (pItem->IsShield() || pItem->IsArmor() || pItem->IsHelmet())
	{
		int nLev = (idType%100)/10;
		switch(nLev)
		{
		case 5:
			nChance = 50;
			break;

		case 6:
			nChance = 40;
			break;

		case 7:
			nChance = 30;
			break;

		case 8:
		case 9:
			nChance = 20;
			break;

		default:
			nChance = 500;
			break;
		}

		int nQuality = idType%10;
		switch(nQuality)
		{
		case 6:
			nChance = nChance*90/100;
			break;

		case 7:
			nChance = nChance*70/100;
			break;
			
		case 8:
			nChance = nChance*30/100;
			break;
			
		case 9:
			nChance = nChance*10/100;
			break;
			
		default:
			break;
		}
	}
	else
	{		
		int nLev = (idType%1000)/10;
		switch(nLev)
		{
		case 11:
			nChance = 95;
			break;
			
		case 12:
			nChance = 90;
			break;
			
		case 13:
			nChance = 85;
			break;
			
		case 14:
			nChance = 80;
			break;
			
		case 15:
			nChance = 75;
			break;
			
		case 16:
			nChance = 70;
			break;
			
		case 17:
			nChance = 65;
			break;
			
		case 18:
			nChance = 60;
			break;
			
		case 19:
			nChance = 55;
			break;
			
		case 20:
			nChance = 50;
			break;
			
		case 21:
			nChance = 45;
			break;
			
		case 22:
			nChance = 40;
			break;
			
		default:
			nChance = 500;
			break;
		}
		
		int nQuality = idType%10;
		switch(nQuality)
		{
		case 6:
			nChance = nChance*90/100;
			break;

		case 7:
			nChance = nChance*70/100;
			break;
			
		case 8:
			nChance = nChance*30/100;
			break;
			
		case 9:
			nChance = nChance*10/100;
			break;
			
		default:
			break;
		}
	}

	nChance = __min(100, __max(1, nChance));
	return true;
}

int	CUser::GetChanceUpEpQuality	(int nPosition, bool bSendHint)
{
	CItem* pItem = GetEquipItemByPos(nPosition);
	if (!pItem)
		return -1;

	OBJID idNewType = ID_NONE;
	int nChance = 0;

	if (this->GetUpEpQualityInfo(pItem, nChance, idNewType, bSendHint))
		return nChance;
	else
		return -1;
}

int CUser::GetChanceUpEpLevel	(int nPosition, bool bSendHint)
{
	CItem* pItem = GetEquipItemByPos(nPosition);
	if (!pItem)
		return -1;

	OBJID idNewType = ID_NONE;
	int nChance = 0;

	if (this->GetUpEpLevelInfo(pItem, nChance, idNewType, bSendHint))
		return nChance;
	else
		return -1;
}

bool CUser::UpEquipmentQuality		(int nPosition)
{
	CItem* pItem = GetEquipItemByPos(nPosition);
	if (!pItem)
		return false;

	OBJID idNewType = ID_NONE;
	int nChance = 0;

	if (!this->GetUpEpQualityInfo(pItem, nChance, idNewType, true))
		return false;

	int nGemCost = 100/nChance + 1;
	if (!this->MultiCheckItem(TYPE_DRAGONBALL, TYPE_DRAGONBALL, nGemCost))
		return false;

	{
		IF_NOT (pItem->ChangeType(idNewType))
			return false;

		this->MultiDelItem(TYPE_DRAGONBALL, TYPE_DRAGONBALL, nGemCost);

		int nAmountLimit = pItem->GetInt(ITEMDATA_AMOUNTLIMIT_ORIGINAL);
		if (::RandGet(100) < 2)
			nAmountLimit += (::RandGet(3)+1)*100;

		nAmountLimit = nAmountLimit*(100+pItem->GetGemDurEffect())/100;

		pItem->SetInt(ITEMDATA_AMOUNTLIMIT, nAmountLimit, UPDATE_FALSE);
		pItem->SetInt(ITEMDATA_AMOUNT, nAmountLimit, UPDATE_FALSE);

		if (::RandGet(100) < 1)
		{
			if (GEM_NONE == pItem->GetInt(ITEMDATA_GEM1))
				pItem->SetInt(ITEMDATA_GEM1, GEM_HOLE);
			else if (GEM_NONE == pItem->GetInt(ITEMDATA_GEM2))
				pItem->SetInt(ITEMDATA_GEM2, GEM_HOLE);
		}

		pItem->SaveInfo();

		CMsgItemInfoEx msg;
		IF_OK (msg.Create(pItem, this->GetID(), 0, ITEMINFOEX_EQUIPMENT))
			this->BroadcastRoomMsg(&msg, true);
	}
	
	return true;
}

void CUser::UpEquipmentQuality	(OBJID idEquipment, OBJID idTreasure)
{
	CItem* pTreasure = this->GetItem(idTreasure);
	IF_NOT (pTreasure)
		return;

	if (pTreasure->GetInt(ITEMDATA_TYPE) != TYPE_DRAGONBALL)
	{
		this->SendSysMsg(STR_DRAGONBALL);
		return;
	}

	CItem* pItem = this->GetItem(idEquipment);
	IF_NOT (pItem)
		return;

	int nQuality = pItem->GetQuality();

	OBJID idNewType = ID_NONE;
	int nChance = 0;

	if (!this->GetUpEpQualityInfo(pItem, nChance, idNewType, true))
		return;

	this->EraseItem(idTreasure, SYNCHRO_TRUE);

	ItemInfoStruct infoItem;
	pItem->GetInfo(&infoItem);

	if (::RandGet(100) < nChance)
	{
		this->EraseItem(idEquipment, SYNCHRO_TRUE);

		CItem* pItem = this->AwardItem(idNewType, SYNCHRO_FALSE, IDENT_OK, NO_COMBINE);
		IF_NOT (pItem)
			return;

		pItem->SetInt(ITEMDATA_GEM1, infoItem.nGem1, UPDATE_FALSE);
		pItem->SetInt(ITEMDATA_GEM2, infoItem.nGem2, UPDATE_FALSE);

		pItem->SetInt(ITEMDATA_MAGIC1, infoItem.nMagic1, UPDATE_FALSE);
		pItem->SetInt(ITEMDATA_MAGIC2, infoItem.nMagic2, UPDATE_FALSE);
		pItem->SetInt(ITEMDATA_MAGIC3, infoItem.nMagic3, UPDATE_FALSE);

		pItem->SetInt(ITEMDATA_DATA, infoItem.nData, UPDATE_FALSE);

		int nAmountLimit = pItem->GetInt(ITEMDATA_AMOUNTLIMIT);
		if (::RandGet(100) < 2)
		{
			nAmountLimit += (::RandGet(3)+1)*100;
			pItem->SetInt(ITEMDATA_AMOUNTLIMIT, nAmountLimit, UPDATE_FALSE);
		}

		int nDurEffect = pItem->GetGemDurEffect(700000+pItem->GetInt(ITEMDATA_GEM1));
		nDurEffect += pItem->GetGemDurEffect(700000+pItem->GetInt(ITEMDATA_GEM2));

		if (nDurEffect > 0)
		{
			nAmountLimit = nAmountLimit*(100+nDurEffect)/100;

			pItem->SetInt(ITEMDATA_AMOUNTLIMIT, nAmountLimit, UPDATE_FALSE);
			pItem->SetInt(ITEMDATA_AMOUNT, nAmountLimit, UPDATE_FALSE);
		}

		if (::RandGet(100) < 1)
		{
			if (GEM_NONE == pItem->GetInt(ITEMDATA_GEM1))
				pItem->SetInt(ITEMDATA_GEM1, GEM_HOLE);
			else if (GEM_NONE == pItem->GetInt(ITEMDATA_GEM2))
				pItem->SetInt(ITEMDATA_GEM2, GEM_HOLE);
		}

		pItem->SaveInfo();

		CMsgItemInfo msg;
		IF_OK (msg.Create(pItem))
			this->SendMsg(&msg);
	}	
	else
	{
		if (8 == nQuality)
		{
			{
				int nAmountLimit = pItem->GetInt(ITEMDATA_AMOUNTLIMIT);
				if (::RandGet(100) < PERCENT_DECDUR)
				{
					if (nAmountLimit/100 > 1)
					{				
						nAmountLimit -= 100;
						pItem->SetInt(ITEMDATA_AMOUNTLIMIT, nAmountLimit);
					}
				}

				int nAmountNew = nAmountLimit;
				int nOrgAmountLimit = pItem->GetInt(ITEMDATA_AMOUNTLIMIT_ORIGINAL);
				nAmountNew -= nOrgAmountLimit/2;

				if (nAmountNew > pItem->GetInt(ITEMDATA_AMOUNTLIMIT))
					nAmountNew = pItem->GetInt(ITEMDATA_AMOUNTLIMIT)/2;

				pItem->SetInt(ITEMDATA_AMOUNT, nAmountNew);

				pItem->SaveInfo();
				
				CMsgItemInfo msg;
				IF_OK (msg.Create(pItem, ITEMINFO_UPDATE))
					this->SendMsg(&msg);
			}
		}
		else
		{
			
			int nAmountLimit = pItem->GetInt(ITEMDATA_AMOUNTLIMIT);
			if (::RandGet(100) < PERCENT_DECDUR)
			{
				if (nAmountLimit/100 > 1)
				{				
					nAmountLimit -= 100;
					pItem->SetInt(ITEMDATA_AMOUNTLIMIT, nAmountLimit);
				}
			}
			
			int nAmountNew = nAmountLimit;
			int nOrgAmountLimit = pItem->GetInt(ITEMDATA_AMOUNTLIMIT_ORIGINAL);
			nAmountNew -= nOrgAmountLimit/2;

			if (nAmountNew > pItem->GetInt(ITEMDATA_AMOUNTLIMIT))
				nAmountNew = pItem->GetInt(ITEMDATA_AMOUNTLIMIT)/2;

			pItem->SetInt(ITEMDATA_AMOUNT, nAmountNew);
			
			pItem->SaveInfo();
			
			CMsgItemInfo msg;
			IF_OK (msg.Create(pItem, ITEMINFO_UPDATE))
				this->SendMsg(&msg);
		}
	}
}

bool CUser::UpEquipmentLevel		(int nPosition)
{
	CItem* pItem = GetEquipItemByPos(nPosition);
	if (!pItem)
		return false;

	OBJID idNewType = ID_NONE;
	int nChance = 0;

	if (!this->GetUpEpLevelInfo(pItem, nChance, idNewType, true))
		return false;

	CItemTypeData* pType = ItemType()->QueryItemType(idNewType);
	if (!pType)
		return false;

	if (pType->GetInt(ITEMTYPEDATA_REQ_LEVEL) > this->GetLev())
	{
		this->SendSysMsg(_TXTATR_NORMAL, STR_NEXTEQP_OVERLEV);
		return false;
	}

	int nGemCost = (100/nChance + 1)*12/10;

	if (!this->MultiCheckItem(TYPE_SHOOTINGSTAR, TYPE_DIVOICEITEM, nGemCost))
		return false;

	{
		IF_NOT (pItem->ChangeType(idNewType))
			return false;

		this->MultiDelItem(TYPE_SHOOTINGSTAR, TYPE_DIVOICEITEM, nGemCost);

		int nAmountLimit = pItem->GetInt(ITEMDATA_AMOUNTLIMIT_ORIGINAL);
		if (::RandGet(100) < 2)
			nAmountLimit += (::RandGet(3)+1)*100;

		nAmountLimit = nAmountLimit*(100+pItem->GetGemDurEffect())/100;

		pItem->SetInt(ITEMDATA_AMOUNTLIMIT, nAmountLimit, UPDATE_FALSE);
		pItem->SetInt(ITEMDATA_AMOUNT, nAmountLimit, UPDATE_FALSE);

		if (::RandGet(CHANCE_MAKEHOLE) < 1)
		{
			if (GEM_NONE == pItem->GetInt(ITEMDATA_GEM1))
				pItem->SetInt(ITEMDATA_GEM1, GEM_HOLE);
			else if (GEM_NONE == pItem->GetInt(ITEMDATA_GEM2))
				pItem->SetInt(ITEMDATA_GEM2, GEM_HOLE);
		}

		pItem->SaveInfo();

		CMsgItemInfoEx msg;
		IF_OK (msg.Create(pItem, this->GetID(), 0, ITEMINFOEX_EQUIPMENT))
			this->BroadcastRoomMsg(&msg, true);
	}	

	return true;
}

bool CUser::DownEquipmentLevel		(int nPosition, int nUserLevel)
{
	CItem* pEquip = this->GetEquipItemByPos(nPosition);
	CHECKF(pEquip);
	int nOldLevel = pEquip->GetInt(ITEMDATA_REQ_LEVEL);
	int nNewLevel = 0;

	::MyLogSave("sys\\rebirth.log", "User[%s][%d], equip[%d], level[%d] down to Level[%d]", 
		this->GetName(), this->GetID(), pEquip->GetID(), nOldLevel, nNewLevel);
	return true;
}

void CUser::UpEquipmentLevel (OBJID idEquipment, OBJID idTreasure)
{
	CItem* pTreasure = this->GetItem(idTreasure);
	IF_NOT (pTreasure)
		return;

	if (pTreasure->GetInt(ITEMDATA_TYPE) != TYPE_SHOOTINGSTAR
			&& pTreasure->GetInt(ITEMDATA_TYPE) != TYPE_DIVOICEITEM)
	{
		this->SendSysMsg(STR_METEOR);
		return;
	}

	CItem* pItem = this->GetItem(idEquipment);
	IF_NOT(pItem && pItem->IsEquipment())
		return;

	OBJID idNewType = ID_NONE;
	int nChance = 0;

	if (!this->GetUpEpLevelInfo(pItem, nChance, idNewType, true))
		return;

	if (pTreasure->GetInt(ITEMDATA_TYPE) == TYPE_DIVOICEITEM)
		nChance = nChance*130/100;

	this->EraseItem(idTreasure, SYNCHRO_TRUE);

	ItemInfoStruct infoItem;
	pItem->GetInfo(&infoItem);

	if (::RandGet(100) < nChance)
	{
		this->EraseItem(idEquipment, SYNCHRO_TRUE);

		CItem* pItem = this->AwardItem(idNewType, SYNCHRO_FALSE, IDENT_OK, NO_COMBINE);
		IF_NOT (pItem)
			return;

		pItem->SetInt(ITEMDATA_GEM1, infoItem.nGem1, UPDATE_FALSE);
		pItem->SetInt(ITEMDATA_GEM2, infoItem.nGem2, UPDATE_FALSE);

		pItem->SetInt(ITEMDATA_MAGIC1, infoItem.nMagic1, UPDATE_FALSE);
		pItem->SetInt(ITEMDATA_MAGIC2, infoItem.nMagic2, UPDATE_FALSE);
		pItem->SetInt(ITEMDATA_MAGIC3, infoItem.nMagic3, UPDATE_FALSE);

		pItem->SetInt(ITEMDATA_DATA, infoItem.nData, UPDATE_FALSE);

		int nAmountLimit = pItem->GetInt(ITEMDATA_AMOUNTLIMIT);
		if (::RandGet(100) < 2)
		{
			nAmountLimit += (::RandGet(3)+1)*100;
			pItem->SetInt(ITEMDATA_AMOUNTLIMIT, nAmountLimit, UPDATE_FALSE);
		}

		int nDurEffect = pItem->GetGemDurEffect(700000+pItem->GetInt(ITEMDATA_GEM1));
		nDurEffect += pItem->GetGemDurEffect(700000+pItem->GetInt(ITEMDATA_GEM2));

		if (nDurEffect > 0)
		{
			nAmountLimit = nAmountLimit*(100+nDurEffect)/100;
			pItem->SetInt(ITEMDATA_AMOUNTLIMIT, nAmountLimit, UPDATE_FALSE);
			pItem->SetInt(ITEMDATA_AMOUNT, nAmountLimit, UPDATE_FALSE);
		}

		if (::RandGet(CHANCE_MAKEHOLE) < 1)
		{
			if (GEM_NONE == pItem->GetInt(ITEMDATA_GEM1))
				pItem->SetInt(ITEMDATA_GEM1, GEM_HOLE);
			else if (GEM_NONE == pItem->GetInt(ITEMDATA_GEM2))
				pItem->SetInt(ITEMDATA_GEM2, GEM_HOLE);
		}

		pItem->SaveInfo();

		CMsgItemInfo msg;
		IF_OK (msg.Create(pItem, ITEMINFO_ADDITEM))
			this->SendMsg(&msg);
	}	
	else
	{

		int nAmountLimit = pItem->GetInt(ITEMDATA_AMOUNTLIMIT);
		if (::RandGet(100) < PERCENT_DECDUR)
		{			
			if (nAmountLimit/100 > 1)
			{		
				nAmountLimit -= 100;
				pItem->SetInt(ITEMDATA_AMOUNTLIMIT, nAmountLimit);
			}
		}

		int nOrgAmountLimit = pItem->GetInt(ITEMDATA_AMOUNTLIMIT_ORIGINAL);
		nAmountLimit -= nOrgAmountLimit/2;
		pItem->SetInt(ITEMDATA_AMOUNT, nAmountLimit);
		
		pItem->SaveInfo();
		
		CMsgItemInfo msg;
		IF_OK (msg.Create(pItem, ITEMINFO_UPDATE))
			this->SendMsg(&msg);
	}
}

static int RateSuccForStoneQuality(OBJID idType, int nQuality)
{
	if (idType == STONE_QUALITY_LOW)
	{
		if (nQuality == 1)
			return 60;
		else if (nQuality == 2)
			return 50;
		else if (nQuality == 3)
			return 40;
	}
	else if (idType == STONE_QUALITY_MID)
	{
		if (nQuality == 4)
			return 30;
		else if (nQuality == 5)
			return 25;
		else if (nQuality == 6)
			return 20;
	}
	else if (idType == STONE_QUALITY_HGT)
	{
		if (nQuality == 7)
			return 15;
		else if (nQuality == 8)
			return 10;
	}

	return 0;
}

static int RateSuccForStoneBonus(OBJID idType, int nBonus)
{
	if (idType == STONE_BONUS_LOW && nBonus < MAX_IMPROVE_BONUS_LOW)
		return 50;
	else if (idType == STONE_BONUS_HGT && nBonus >= MAX_IMPROVE_BONUS_LOW)
		return 25;

	return 0;
}

static int RateSuccForStoneLuck(int nLuck)
{
	if (nLuck == 0)
		return 40;
	else if (nLuck == 1)
		return 35;
	else if (nLuck == 2)
		return 30;
	else if (nLuck == 3)
		return 25;

	return 20;
}

static bool IsImproveSucc(CItem* pItem, int nRate, int nStones)
{
	int nChance = __min(nRate*nStones + pItem->GetInt(ITEMDATA_LUCK)*2, MAX_IMPROVE_CHANCE);
	return ::RandGet(100) < nChance;
}

bool CUser::ImproveItem(OBJID idItem, const OBJID* setStone, int nStones)
{
	CHECKF(setStone && nStones >= 1 && nStones <= 4);

	CItem* pItem = GetItem(idItem);
	if (!pItem || !pItem->IsEquipment() || pItem->IsNeedIdent())
		return false;
	if (pItem->GetInt(ITEMDATA_AMOUNT) < pItem->GetInt(ITEMDATA_AMOUNTLIMIT))
	{
		this->SendSysMsg(STR_IMPROVE_DURABILITY);
		return false;
	}

	OBJID idType = ID_NONE;
	for (int i = 0; i < nStones; i++)
	{
		CItem* pStone = GetItem(setStone[i]);
		if (!pStone || setStone[i] == idItem)
			return false;
		for (int j = 0; j < i; j++)
		{
			if (setStone[j] == setStone[i])
				return false;
		}
		if (i == 0)
			idType = pStone->GetInt(ITEMDATA_TYPE);
		else if (idType != (OBJID)pStone->GetInt(ITEMDATA_TYPE))
		{
			this->SendSysMsg(STR_IMPROVE_ONE_KIND);
			return false;
		}
	}

	switch (idType)
	{
	case STONE_QUALITY_LOW:
	case STONE_QUALITY_MID:
	case STONE_QUALITY_HGT:
		return UpItemQuality(pItem, idType, setStone, nStones);
	case STONE_BONUS_LOW:
	case STONE_BONUS_HGT:
		return UpItemBonus(pItem, idType, setStone, nStones);
	case STONE_LUCK:
		return UpItemLuck(pItem, setStone, nStones);
	}

	this->SendSysMsg(STR_IMPROVE_STONES);
	return false;
}

bool CUser::UpItemQuality(CItem* pItem, OBJID idType, const OBJID* setStone, int nStones)
{
	int nQuality = pItem->GetInt(ITEMDATA_TYPE) % 10;
	if (nQuality >= MAX_IMPROVE_QUALITY || !ItemType()->QueryItemType(pItem->GetInt(ITEMDATA_TYPE) + 1))
	{
		this->SendSysMsg(STR_IMPROVE_MAXLEVEL);
		return false;
	}

	int nRate = RateSuccForStoneQuality(idType, nQuality);
	if (nRate == 0)
	{
		this->SendSysMsg(STR_IMPROVE_STONES);
		return false;
	}
	if (!SpendStones(setStone, nStones))
		return false;

	bool bSuccess = IsImproveSucc(pItem, nRate, nStones);
	if (bSuccess)
		pItem->UpQuality();
	EndImprove(pItem, bSuccess);
	return bSuccess;
}

bool CUser::UpItemBonus(CItem* pItem, OBJID idType, const OBJID* setStone, int nStones)
{
	int nBonus = pItem->GetInt(ITEMDATA_ADDITION);
	if (nBonus >= MAX_IMPROVE_BONUS)
	{
		this->SendSysMsg(STR_IMPROVE_MAXLEVEL);
		return false;
	}

	int nRate = RateSuccForStoneBonus(idType, nBonus);
	if (nRate == 0)
	{
		this->SendSysMsg(STR_IMPROVE_STONES);
		return false;
	}
	if (!SpendStones(setStone, nStones))
		return false;

	bool bSuccess = IsImproveSucc(pItem, nRate, nStones);
	if (bSuccess)
		pItem->ChangeAddition(__min(nBonus + IMPROVE_BONUS_STEP, MAX_IMPROVE_BONUS));
	EndImprove(pItem, bSuccess);
	return bSuccess;
}

bool CUser::UpItemLuck(CItem* pItem, const OBJID* setStone, int nStones)
{
	int nLuck = pItem->GetInt(ITEMDATA_LUCK);
	if (nLuck >= MAX_IMPROVE_LUCK)
	{
		this->SendSysMsg(STR_IMPROVE_MAXLEVEL);
		return false;
	}
	if (!SpendStones(setStone, nStones))
		return false;

	bool bSuccess = IsImproveSucc(pItem, RateSuccForStoneLuck(nLuck), nStones);
	if (bSuccess)
		pItem->SetInt(ITEMDATA_LUCK, nLuck + 1, UPDATE_TRUE);
	EndImprove(pItem, bSuccess);
	return bSuccess;
}

bool CUser::SpendStones(const OBJID* setStone, int nStones)
{
	for (int i = 0; i < nStones; i++)
	{
		if (!EraseItem(setStone[i], SYNCHRO_TRUE))
			return false;
	}
	return true;
}

void CUser::EndImprove(CItem* pItem, bool bSuccess)
{
	CHECK(pItem);

	if (!bSuccess)
		pItem->SetInt(ITEMDATA_AMOUNT, __max(1, pItem->GetInt(ITEMDATA_AMOUNTLIMIT)/2), UPDATE_TRUE);

	CMsgItemInfo msg;
	IF_OK (msg.Create(pItem, ITEMINFO_UPDATE))
		this->SendMsg(&msg);

	if (bSuccess)
		this->SendSysMsg(STR_IMPROVE_SUCCESS);
	else
		this->SendSysMsg(STR_IMPROVE_FAILED);
}

bool CUser::RecoverEquipmentDur(int nPos)
{
	CItem* pItem = this->GetEquipItemByPos(nPos);
	if (!pItem)
		return false;

	int nRecoverCost = pItem->GetRecoverDurCost();
	IF_NOT (nRecoverCost > 0)
		return false;

	if (!this->SpendMoney(nRecoverCost, SYNCHRO_TRUE))
		return false;

	if (!pItem->RecoverDur())
		return false;

	pItem->SaveInfo();
		
	CMsgItemInfo msg;
	IF_OK (msg.Create(pItem, ITEMINFO_UPDATE))
		this->SendMsg(&msg);

	return true;
}

bool CUser::MultiDelItem(OBJID idTypeFirst, OBJID idTypeLast, int nNum)
{
	int nItems	= m_pPackage->GetAmount();
	if (nItems > 0)
	{
		int nCount = 0;
		OBJID* id = new OBJID[nItems];

		nCount = m_pPackage->MultiGetItem(idTypeFirst, idTypeLast, nNum, id, nItems);

		if (nCount >= nNum)
		{
			for (int i=0; i<nCount; i++)
				this->EraseItem(id[i], SYNCHRO_TRUE);

			delete [] id;
			return true;
		}
		else
			delete [] id;
	}
	return false;
}

bool CUser::MultiCheckItem(OBJID idTypeFirst, OBJID idTypeLast, int nNum)
{
	return m_pPackage->MultiCheckItem(idTypeFirst, idTypeLast, nNum);
}
