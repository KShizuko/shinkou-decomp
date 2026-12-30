#include "ItemData.h"
#include "I_mydb.h"
#include "MapGroup.h"
#include "UserTable.h"
#include "ItemAddition.h"

char	szItemTable[] = _TBL_ITEM;
CItemData::CItemData()
{
	m_pData		= NULL;
	m_pType		= NULL;
}

CItemData::~CItemData()
{
	if(m_pData)
		m_pData->Release();
}

bool CItemData::Create(IRecord* pDefault, const ItemInfoStruct* pInfo, bool bInsert, OBJID idNew)
{
	CHECKF(!m_pData);
	CHECKF(!m_pType);
	CHECKF(pInfo);
	CHECKF(pDefault);

	OBJID idItem = pInfo->id;
	if(idNew)
		idItem = idNew;

	m_pData = CGameItemData::CreateNew();
	CHECKF(m_pData);
	IF_NOT(m_pData->Create(pDefault, idItem))
		return false;

	if(idNew)
		SetInt(ITEMDATA_ID_,		idNew);
	m_pData->SetInt(ITEMDATA_TYPE,			pInfo->idType);
	m_pData->SetInt(ITEMDATA_OWNERID,		pInfo->idOwner);
	m_pData->SetInt(ITEMDATA_PLAYERID,		pInfo->idPlayer);
	m_pData->SetInt(ITEMDATA_AMOUNT,		pInfo->nAmount);
	m_pData->SetInt(ITEMDATA_AMOUNTLIMIT,	pInfo->nAmountLimit);
	m_pData->SetInt(ITEMDATA_IDENT,			pInfo->nIdent);
	m_pData->SetInt(ITEMDATA_POSITION,		pInfo->nPosition);
	m_pData->SetInt(ITEMDATA_DATA,			pInfo->nData);
	m_pData->SetInt(ITEMDATA_GEM1,			pInfo->nGem1);
	m_pData->SetInt(ITEMDATA_GEM2,			pInfo->nGem2);
	m_pData->SetInt(ITEMDATA_MAGIC1,		pInfo->nMagic1);
	m_pData->SetInt(ITEMDATA_MAGIC2,		pInfo->nMagic2);
	m_pData->SetInt(ITEMDATA_MAGIC3,		pInfo->nMagic3);
	m_pData->SetInt(ITEMDATA_DATA,			pInfo->nData);
	
	m_pData->SetInt(ITEMDATA_WARGHOSTEXP, pInfo->dwWarGhostExp);
	m_pData->SetInt(ITEMDATA_GEMTYPE, pInfo->dwGemAtkType);
	m_pData->SetInt(ITEMDATA_AVAILABLETIME, pInfo->dwAvailabeTime);

	if(bInsert)
	{
		IF_NOT(m_pData->InsertRecord())
			return false;
	}
	else
	{
		m_pData->ClearUpdateFlags();
	}

	m_pType	= ItemType()->QueryItemType(GetInt(ITEMDATA_TYPE));
	IF_NOT(m_pType)
		return false;

	return true;
}

bool CItemData::Create (IRecord* pDefault, OBJID idType, OBJID idUser, int nPosition)
{
	CHECKF(!m_pData);
	CHECKF(!m_pType);
	CHECKF(idType != ID_NONE);
	CHECKF(pDefault);

	m_pType	= ItemType()->QueryItemType(idType);
	IF_NOT(m_pType)
		return false;

	m_pData = CGameItemData::CreateNew();
	CHECKF(m_pData);
	IF_NOT(m_pData->Create(pDefault, ID_NONE))
		return false;

	m_pData->SetInt(ITEMDATA_TYPE,			idType);
	m_pData->SetInt(ITEMDATA_OWNERID,		idUser);
	m_pData->SetInt(ITEMDATA_PLAYERID,		idUser);
	m_pData->SetInt(ITEMDATA_AMOUNT,		GetInt(ITEMDATA_AMOUNT_ORIGINAL));
	m_pData->SetInt(ITEMDATA_AMOUNTLIMIT,	GetInt(ITEMDATA_AMOUNTLIMIT_ORIGINAL));
	m_pData->SetInt(ITEMDATA_IDENT,			GetInt(ITEMDATA_IDENT_ORIGINAL));
	m_pData->SetInt(ITEMDATA_POSITION,		nPosition);
	m_pData->SetInt(ITEMDATA_GEM1,			GetInt(ITEMDATA_GEM1_ORIGINAL));
	m_pData->SetInt(ITEMDATA_GEM2,			GetInt(ITEMDATA_GEM2_ORIGINAL));
	m_pData->SetInt(ITEMDATA_MAGIC1,		GetInt(ITEMDATA_MAGIC1_ORIGINAL));
	m_pData->SetInt(ITEMDATA_MAGIC2,		GetInt(ITEMDATA_MAGIC2_ORIGINAL));
	m_pData->SetInt(ITEMDATA_MAGIC3,		GetInt(ITEMDATA_MAGIC3_ORIGINAL));

	m_pData->SetInt(ITEMDATA_WARGHOSTEXP,		GetInt(ITEMDATA_WARGHOSTEXP));
	m_pData->SetInt(ITEMDATA_GEMTYPE,		GetInt(ITEMDATA_GEMTYPE));
	m_pData->SetInt(ITEMDATA_AVAILABLETIME,		GetInt(ITEMDATA_AVAILABLETIME));

	IF_NOT(m_pData->InsertRecord())
		return false;

	return true;
}

bool CItemData::Create(OBJID idItem, IDatabase* pDb)
{
	CHECKF(!m_pData);
	CHECKF(!m_pType);
	CHECKF(pDb);

	m_pData = CGameItemData::CreateNew();
	IF_NOT(m_pData)
		return false;
	IF_NOT(m_pData->Create(idItem, pDb))
		return false;

	m_pType	= ItemType()->QueryItemType(GetInt(ITEMDATA_TYPE));
	IF_NOT(m_pType)
		return false;

	return true;
}

bool CItemData::Create(IRecordset* pRes, IDatabase* pDb)
{
	CHECKF(!m_pData);
	CHECKF(!m_pType);
	CHECKF(pRes);
	CHECKF(pDb);

	m_pData = CGameItemData::CreateNew();
	IF_NOT(m_pData)
		return false;
	IF_NOT(m_pData->Create(pRes))
		return false;

	m_pType	= ItemType()->QueryItemType(GetInt(ITEMDATA_TYPE));
	if(!m_pType)
	{
		LOGERROR("数据库发现未知物品类型[%d]", GetInt(ITEMDATA_TYPE));
		return false;
	}

	return true;
}

bool CItemData::GetInfo	(ItemInfoStruct* pInfo)
{
	CHECKF(pInfo);
	CHECKF(GetID() != ID_NONE);

	pInfo->id			= GetID();
	pInfo->idType		= m_pData->GetInt(ITEMDATA_TYPE);
	pInfo->idOwner		= m_pData->GetInt(ITEMDATA_OWNERID);
	pInfo->idPlayer		= m_pData->GetInt(ITEMDATA_PLAYERID);
	pInfo->nAmount		= m_pData->GetInt(ITEMDATA_AMOUNT);
	pInfo->nAmountLimit	= m_pData->GetInt(ITEMDATA_AMOUNTLIMIT);
	pInfo->nIdent		= m_pData->GetInt(ITEMDATA_IDENT);
	pInfo->nPosition	= m_pData->GetInt(ITEMDATA_POSITION);
	pInfo->nData		= m_pData->GetInt(ITEMDATA_DATA);
	pInfo->nGem1		= m_pData->GetInt(ITEMDATA_GEM1);
	pInfo->nGem2		= m_pData->GetInt(ITEMDATA_GEM2);
	pInfo->nMagic1		= m_pData->GetInt(ITEMDATA_MAGIC1);
	pInfo->nMagic2		= m_pData->GetInt(ITEMDATA_MAGIC2);
	pInfo->nMagic3		= m_pData->GetInt(ITEMDATA_MAGIC3);
	pInfo->nData		= m_pData->GetInt(ITEMDATA_DATA);

	pInfo->dwWarGhostExp = m_pData->GetInt(ITEMDATA_WARGHOSTEXP);
	pInfo->dwGemAtkType = m_pData->GetInt(ITEMDATA_GEMTYPE);
	pInfo->dwAvailabeTime = m_pData->GetInt(ITEMDATA_AVAILABLETIME);

	pInfo->szName[0] = 0;
	
	return true;
}

bool CItemData::SaveInfo(void)
{
	CHECKF(m_pData);
	CHECKF(m_pType);

	m_pData->Update();

	return true;
}

bool CItemData::DeleteRecord()
{
	return m_pData->DeleteRecord();
}

bool CItemData::DeleteItemRecord(OBJID id, IDatabase* pDb)
{
	if (id == ID_NONE || !pDb)
		return false;

	SQLBUF	szSQL;
	sprintf(szSQL, "DELETE FROM %s WHERE id=%u LIMIT 1", _TBL_ITEM, id);
	return pDb->ExecuteSQL(szSQL);
}

int CItemData::GetInt(ITEMDATA idx)
{
	if (IsSprite())
	{
		switch (idx)
		{
		case ITEMDATA_AMOUNT:
		case ITEMDATA_AMOUNTLIMIT:
			return 1;
			break;
		case ITEMDATA_DATA:
			return 0;
			break;
		case ITEMDATA_EXP:
			idx = ITEMDATA_AMOUNT;
			break;
		case ITEMDATA_ATTRIB:
			idx = ITEMDATA_AMOUNTLIMIT;
			break;
		case ITEMDATA_GROWTH:
			idx = ITEMDATA_DATA;
			break;
		case ITEMDATA_ATTACK_MAX_:
		case ITEMDATA_ATTACK_MIN_:
		case ITEMDATA_MAGICATK_MAX_:
		case ITEMDATA_MAGICATK_MIN_:
		case ITEMDATA_DEFENSE_:
		case ITEMDATA_MAGICDEF_:
		case ITEMDATA_MANA:
			{
				int nSpriteType = (m_pData->GetInt(ITEMDATA_TYPE)/1000)%10;
				if (((idx == ITEMDATA_ATTACK_MAX_ || idx == ITEMDATA_ATTACK_MIN_) && nSpriteType == _SPRITE_ADDITION_PATK)
					|| ((idx == ITEMDATA_MAGICATK_MAX_ || idx == ITEMDATA_MAGICATK_MIN_) && (nSpriteType == _SPRITE_ADDITION_MATK))
					|| (idx == ITEMDATA_DEFENSE_ && nSpriteType == _SPRITE_ADDITION_PDEF)
					|| (idx == ITEMDATA_MAGICDEF_ && nSpriteType == _SPRITE_ADDITION_MDEF)
					|| (idx == ITEMDATA_MANA && nSpriteType == _SPRITE_ADDITION_SOUL))
				{
					idx = ITEMDATA_AMOUNTLIMIT;
				} else
					return 0;
			}
			break;
		case ITEMDATA_REQ_LEVEL:
			{
				return 2*m_pType->GetInt((ITEMTYPEDATA)(ITEMDATA_REQ_LEVEL-ITEMTYPEDATA_OFFSET));
			}
			break;
		case ITEMDATA_SPRITE_LEVEL:
			idx = ITEMDATA_REQ_LEVEL;
			break;
		case ITEMDATA_GROWTH_ORIGINAL:
			idx = ITEMDATA_ATTACK_MAX_;
			break;
		case ITEMDATA_LEVEXP:
			idx = ITEMDATA_ATTACK_MIN_;
			break;
		};
	}
	else if(IsMount())
	{
		if(idx == ITEMDATA_GEM1)
			return GEM_NONE;
		else if(idx == ITEMDATA_INTIMACY)
			idx = ITEMDATA_GEM1;
	}

	if(idx < ITEMTYPEDATA_OFFSET)
		return m_pData->GetInt(idx);
	
	return m_pType->GetInt((ITEMTYPEDATA)(idx-ITEMTYPEDATA_OFFSET));
}

void CItemData::SetInt(ITEMDATA idx, int nData, bool bUpdate)
{
	if (IsSprite())
	{
		switch (idx)
		{
		case ITEMDATA_AMOUNT:
		case ITEMDATA_AMOUNTLIMIT:
		case ITEMDATA_DATA:
			ASSERT(!"CItemData::SetInt");
			return ;
			break;
		case ITEMDATA_EXP:
			idx = ITEMDATA_AMOUNT;
			break;
		case ITEMDATA_ATTRIB:
			idx = ITEMDATA_AMOUNTLIMIT;
			break;
		case ITEMDATA_GROWTH:
			idx = ITEMDATA_DATA;
			break;
		};
	}
	else if(IsMount())
	{
		CHECK(idx != ITEMDATA_GEM1);
		if(idx == ITEMDATA_INTIMACY)
			idx = ITEMDATA_GEM1;
	}

	CHECK(idx < ITEMTYPEDATA_OFFSET);
	m_pData->SetInt(idx, nData);
	if(bUpdate)
		m_pData->Update();
}

LPCTSTR CItemData::GetStr(ITEMDATA idx)
{

	if(idx < ITEMTYPEDATA_OFFSET)
		return m_pData->GetStr(idx);
	
	return m_pType->GetStr((ITEMTYPEDATA)(idx-ITEMTYPEDATA_OFFSET));
}

void CItemData::SetStr(ITEMDATA idx, LPCTSTR szData, int nSize, bool bUpdate)
{

	CHECK(idx < ITEMTYPEDATA_OFFSET);
	m_pData->SetStr(idx, szData, nSize);
	if(bUpdate)
		m_pData->Update();
}
