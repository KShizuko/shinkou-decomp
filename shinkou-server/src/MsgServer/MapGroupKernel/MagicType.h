#if !defined(AFX_MAGICTYPE_H__344C2000_C8EA_4C2E_BDE7_7C5C9F90C625__INCLUDED_)
#define AFX_MAGICTYPE_H__344C2000_C8EA_4C2E_BDE7_7C5C9F90C625__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "ConstGameData.h"
#include "GameData.h"
#include "GameObj.h"
#include "Myheap.h"
#include "T_SingleObjSet2.h"
#include <vector>
using namespace std;

enum MAGICTYPEDATA{
		MAGICTYPEDATA_ID_=0,
		MAGICTYPEDATA_TYPE,
		MAGICTYPEDATA_SORT,
		MAGICTYPEDATA_NAME,
		MAGICTYPEDATA_CRIME,
		MAGICTYPEDATA_GROUND,
		MAGICTYPEDATA_MULTI,
		MAGICTYPEDATA_TARGET,
		MAGICTYPEDATA_LEVEL,
		MAGICTYPEDATA_USE_MP,
		MAGICTYPEDATA_USE_POTENTIAL,
		MAGICTYPEDATA_POWER,
		MAGICTYPEDATA_INTONE,
		MAGICTYPEDATA_PERCENT,
		MAGICTYPEDATA_STEP,
		MAGICTYPEDATA_RANGE,
		MAGICTYPEDATA_DISTANCE,
		MAGICTYPEDATA_STATUS_CHANCE,
		MAGICTYPEDATA_STATUS,
		MAGICTYPEDATA_NEED_PROFMASK,
		MAGICTYPEDATA_NEED_EXP,
		MAGICTYPEDATA_NEED_LEVEL,
		MAGICTYPEDATA_NEED_GEMTYPE,
		MAGICTYPEDATA_USE_XP,
		MAGICTYPEDATA_WEAPON_SUBTYPE,
		MAGICTYPEDATA_TIMES,
		MAGICTYPEDATA_AUTO_ACTIVE,
		MAGICTYPEDATA_FLOOR_ATTR,
		MAGICTYPEDATA_AUTO_LEARN,
		MAGICTYPEDATA_LEARN_LEVEL,
		MAGICTYPEDATA_DROPWEAPON,
		MAGICTYPEDATA_USE_EP,
		MAGICTYPEDATA_WEAPON_HIT,
		MAGICTYPEDATA_USE_ITEM,
		MAGICTYPEDATA_NEXT_MAGIC,
		MAGICTYPEDATA_DELAY,
		MAGICTYPEDATA_ITEM_NUM,
		MAGICTYPEDATA_WIDTH,
		MAGICTYPEDATA_DURABILITY,
		MAGICTYPEDATA_APPLY_MS,
		MAGICTYPEDATA_TRACK_ID,
		MAGICTYPEDATA_TRACK_ID2,
		MAGICTYPEDATA_AUTO_LEARN_PROB,
};
char	szMagicTypeTable[];
typedef	CGameData<MAGICTYPEDATA, szMagicTypeTable, szID>	CGameMagicTypeData;

typedef struct {
	UCHAR	ucDir;
	UCHAR	ucStep;
	UCHAR	ucAlt;
	OBJID	idAction;
	int		nPower;
	int		nApplyMS;
} ST_TRACK;

class CMagicTypeData
{
public:
	CMagicTypeData()			{ m_pData = NULL; }
	virtual ~CMagicTypeData()	{ if (m_pData) SAFE_RELEASE (m_pData); }

public:
	static CMagicTypeData*	CreateNew	()	{ return new CMagicTypeData; }
	ULONG	Release			()				{ delete this; return 0; }
	ULONG	ReleaseByOwner	()				{ delete this; return 0; }
	bool	Create			(IRecordset* pRes);

public:
	OBJID		GetID()					{ CHECKF(m_pData); return m_pData->GetKey(); }

	int		GetInt(MAGICTYPEDATA idx)	{ CHECKF(m_pData); return idx == MAGICTYPEDATA_STATUS ? StatusFromClient(m_pData->GetInt(idx)) : m_pData->GetInt(idx); }
	static int	StatusFromClient(DWORD dwStatus);
	LPCTSTR	GetStr(MAGICTYPEDATA idx)	{ CHECKF(m_pData); return m_pData->GetStr(idx); } 

public:
	int				GetSTrackAmount	()				{ return m_setTrackS.size(); }
	const ST_TRACK&	GetSTrackByIndex(int idx)		{ ASSERT(idx < m_setTrackS.size()); return m_setTrackS[idx]; }

	int				GetTTrackAmount	()				{ return m_setTrackT.size(); }
	const ST_TRACK&	GetTTrackByIndex(int idx)		{ ASSERT(idx < m_setTrackT.size()); return m_setTrackT[idx]; }

protected:
	CGameMagicTypeData*		m_pData;
	typedef vector<ST_TRACK>	TRACK_SET;
	TRACK_SET				m_setTrackS;
	TRACK_SET				m_setTrackT;
public:
	MYHEAP_DECLARATION(s_heap)
};

typedef	ISingleObjSet2<CMagicTypeData>		IMagicTypeSet;
typedef	CSingleObjSet2<CMagicTypeData>		CMagicTypeSet;

#endif
