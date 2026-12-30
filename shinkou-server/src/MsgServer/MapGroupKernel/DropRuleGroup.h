#if !defined(AFX_DROPRULEGROUP_H__13989434_F1AB_4C95_B04C_41389C1A3698__INCLUDED_)
#define AFX_DROPRULEGROUP_H__13989434_F1AB_4C95_B04C_41389C1A3698__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)

#include "define.h"
#include "I_mydb.h"
#include "DropRule.h"
#include <vector>
using namespace std;

class IDatabase;
class CDropRuleGroup  
{
public:
	CDropRuleGroup();
	virtual ~CDropRuleGroup();

public:
	static	CDropRuleGroup*	CreateNew()	{ return new CDropRuleGroup; }
	ULONG	Release()	{ delete this; return 0; }

public:
	bool	Create(OBJID	idRuleGroup, IDatabase*	pDb);
	void	Destroy();

	bool	LoadInfo(IRecordset*	pRes);
	OBJID	GetDropItem();

	bool	IsValid()	{ for (int i=0; i<m_setRule.size(); i++) if (!m_setRule[i] || !m_setRule[i]->IsValid()) return false; return true; }
protected:
	typedef std::vector<CDropRule*> RULE_SET;

	OBJID		m_idRuleGroup;
	RULE_SET	m_setRule;

	MYHEAP_DECLARATION(s_heap)
};

#endif
