#ifndef CONTAINERS_TESTS_H
#define CONTAINERS_TESTS_H

#include "Define.h"
#include "AutoLink.h"

struct TestObj
{
	TestObj(OBJID id = 0) : m_id(id), m_nReleased(0), m_nReleasedByOwner(0)	{ m_link.Init(this); }
	OBJID	GetID()					{ return m_id; }
	void	Release()				{ m_nReleased++; }
	void	ReleaseByOwner()		{ m_nReleasedByOwner++; }
	unsigned long	GetObjType()	{ return 7; }
	CAutoLink<TestObj>&	QueryLink(const CAutoLink<TestObj>&)	{ return m_link; }

	OBJID	m_id;
	int		m_nReleased;
	int		m_nReleasedByOwner;
	CAutoLink<TestObj>	m_link;
};

#endif
