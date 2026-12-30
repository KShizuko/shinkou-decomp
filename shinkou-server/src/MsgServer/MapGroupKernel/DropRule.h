#if !defined(AFX_DROPRULE_H__1A26CA92_A4A3_42C6_81F9_C24DC69B95DD__INCLUDED_)
#define AFX_DROPRULE_H__1A26CA92_A4A3_42C6_81F9_C24DC69B95DD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)

#include "define.h"
#include "Myheap.h"
#include "I_mydb.h"
#include <vector>
using namespace std;

enum DROPRULEDATA
{
	DROPRULEDATA_ID_	= 0,
	DROPRULEDATA_RULEID	= 1,
	DROPRULEDATA_CHANCE,
	DROPRULEDATA_ITEM0,
	DROPRULEDATA_ITEM1,
	DROPRULEDATA_ITEM2,
	DROPRULEDATA_ITEM3,
	DROPRULEDATA_ITEM4,
	DROPRULEDATA_ITEM5,
	DROPRULEDATA_ITEM6,
	DROPRULEDATA_ITEM7,
	DROPRULEDATA_ITEM8,
	DROPRULEDATA_ITEM9,
	DROPRULEDATA_ITEM10,
	DROPRULEDATA_ITEM11,
	DROPRULEDATA_ITEM12,
	DROPRULEDATA_ITEM13,
	DROPRULEDATA_ITEM14,
};

class CDropRule  
{
public:
	CDropRule();
	virtual ~CDropRule();

protected:
	typedef	std::vector<OBJID> ITEMTYPE_SET;

	OBJID			m_idRule;
	int				m_nChance;
	ITEMTYPE_SET	m_setItemType;

public:
	static	CDropRule*	CreateNew()	{ return new CDropRule; }
	ULONG	Release()	{ delete this; return 0; }

	bool	Create(IRecordset*	pRes);
	bool	LoadInfo(IRecord*	pRes);

	OBJID	GetDropItem(int nTotalChance, int nRand);

	bool	IsValid()	{ return (m_nChance > 0) && (m_setItemType.size() > 0); }
	int		GetChance()	{ return m_nChance; }

protected:
	MYHEAP_DECLARATION(s_heap)
};

#endif
