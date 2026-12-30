#if !defined(AFX_MAGICDATA_H__59045F42_8A10_44CB_A75B_78C3779ACEBC__INCLUDED_)
#define AFX_MAGICDATA_H__59045F42_8A10_44CB_A75B_78C3779ACEBC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "define.h"
#include "MagicType.h"
#include "MyHeap.h"
#include "TimeOut.h"

enum MAGICDATA{
	MAGICDATA_ID_=0,

	MAGICDATA_OWNERID=1,
	MAGICDATA_TYPE,
	MAGICDATA_LEVEL,
	MAGICDATA_EXP,
	MAGICDATA_UNLEARN,
	MAGICDATA_OLD_LEVEL,

	MAGICTYPEDATA_OFFSET=100,
	MAGICDATA_TYPE_X=101,
	MAGICDATA_SORT,
	MAGICDATA_NAME,
	MAGICDATA_CRIME,
	MAGICDATA_GROUND,
	MAGICDATA_MULTI,
	MAGICDATA_TARGET,
	MAGICDATA_LEVEL_X,
	MAGICDATA_USE_MP,
	MAGICDATA_USE_POTENTIAL,
	MAGICDATA_POWER,
	MAGICDATA_INTONE,
	MAGICDATA_PERCENT,
	MAGICDATA_STEP,
	MAGICDATA_RANGE,
	MAGICDATA_DISTANCE,
	MAGICDATA_STATUS_CHANCE,
	MAGICDATA_STATUS,
	MAGICDATA_NEED_PROFMASK,
	MAGICDATA_NEED_EXP,
	MAGICDATA_NEED_LEVEL,
	MAGICDATA_NEED_GEMTYPE,
	MAGICDATA_USE_XP,
	MAGICDATA_WEAPON_SUBTYPE,
	MAGICDATA_TIMES,
	MAGICDATA_AUTO_ACTIVE,
	MAGICDATA_FLOOR_ATTR,
	MAGICDATA_AUTO_LEARN,
	MAGICDATA_LEARN_LEVEL,
	MAGICDATA_DROPWEAPON,
	MAGICDATA_USE_EP,
	MAGICDATA_WEAPON_HIT,
	MAGICDATA_USE_ITEM,
	MAGICDATA_NEXT_MAGIC,
	MAGICDATA_DELAY,
	MAGICDATA_ITEM_NUM,
	MAGICDATA_WIDTH,
	MAGICDATA_DURABILITY,

	MAGICDATA_APPLY_MS,
	MAGICDATA_TRACK_ID,
	MAGICDATA_TRACK_ID2,

	MAGICDATA_AUTO_LEARN_PROB,
};

struct ST_MAGIC_DATA {
	OBJID	idMagic;
	OBJID	idOwner;
	USHORT	usType;
	USHORT	usLevel;
	DWORD	dwExp;
	UCHAR	ucUnlearn;
	USHORT	usOldLevel;
};

class IMagicData
{
protected:
	IMagicData()			{ m_pType = NULL; }
	virtual ~IMagicData()	{}
public:
	static IMagicData*	CreateNew();
	virtual void	ReleaseByOwner()											PURE_VIRTUAL_FUNCTION
	virtual bool	Create(IRecordset* pRecordset)								PURE_VIRTUAL_FUNCTION_0
	virtual bool	Create(IRecordset* pDefaultRecord, OBJID idNewKey)			PURE_VIRTUAL_FUNCTION_0
	virtual bool	Create(ST_MAGIC_DATA* pMagicData)							PURE_VIRTUAL_FUNCTION_0
	virtual int		GetInt(MAGICDATA nDataName)									PURE_VIRTUAL_FUNCTION_0
	virtual void	SetInt(MAGICDATA idx, int nData)							PURE_VIRTUAL_FUNCTION
	virtual bool	FindType()													PURE_VIRTUAL_FUNCTION_0

	virtual OBJID	GetID()														PURE_VIRTUAL_FUNCTION_0
	virtual bool	Update()													PURE_VIRTUAL_FUNCTION_0
	virtual void	ClearUpdateFlags()											PURE_VIRTUAL_FUNCTION
	virtual OBJID	InsertRecord()												PURE_VIRTUAL_FUNCTION_0
	virtual bool	DeleteRecord()												PURE_VIRTUAL_FUNCTION_0

public:
	virtual const char*		GetName()		{ CHECKF(m_pType); return m_pType->GetStr(MAGICTYPEDATA_NAME); }

	virtual int				GetSTrackAmount()			{ CHECKF(m_pType); return m_pType->GetSTrackAmount(); }
	virtual const ST_TRACK&	GetSTrackByIndex(int idx)	{ ASSERT(m_pType); return m_pType->GetSTrackByIndex(idx); }

	virtual int				GetTTrackAmount()			{ CHECKF(m_pType); return m_pType->GetTTrackAmount(); }
	virtual const ST_TRACK&	GetTTrackByIndex(int idx)	{ ASSERT(m_pType); return m_pType->GetTTrackByIndex(idx); }

	virtual int				GetApplyMS();
	virtual int				GetLockSecs();

	virtual bool	IsReady()							{ return m_tDelay.IsTimeOut(); }
	virtual void	StartDelay()						{ m_tDelay.Update(); }
	virtual void	SetDelay();
		
protected:
	CMagicTypeData*	m_pType;
	CTimeOutMS		m_tDelay;
};

class CMagicTempData  : public IMagicData
{
protected:
	CMagicTempData();
	virtual ~CMagicTempData()	{}

public:
	static IMagicData*	CreateNew()			{ return new CMagicTempData; }
	virtual void	ReleaseByOwner()		{ delete this; }

	virtual bool	Create(IRecordset* pRecordset);
	virtual bool	Create(IRecordset* pDefaultRecord, OBJID idNewKey);
	virtual bool	Create(ST_MAGIC_DATA* pMagicData);
	virtual int		GetInt(MAGICDATA nDataName);
	virtual void	SetInt(MAGICDATA idx, int nData);
	virtual bool	FindType();

	virtual OBJID	GetID()					{ return m_data.idMagic; }
	virtual bool	Update()				{ return false; }
	virtual void	ClearUpdateFlags()		{}
	virtual OBJID	InsertRecord()			{ return m_data.idMagic; }
	virtual bool	DeleteRecord()			{ return false; }

protected:
	ST_MAGIC_DATA	m_data;
	MYHEAP_DECLARATION(s_heap)
};

#endif
