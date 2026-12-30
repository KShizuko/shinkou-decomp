#if !defined(AFX_TUTOR_H__B3DCB235_513A_4B49_A461_1B604024B0E2__INCLUDED_)
#define AFX_TUTOR_H__B3DCB235_513A_4B49_A461_1B604024B0E2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "TutorData.h"
#include "Myheap.h"

class CTutor : public CTutorData  
{
public:
	CTutor();
	virtual ~CTutor();

	ULONG	ReleaseByOwner()		{ delete this; return 0; }

public:
	static CTutor*	CreateNewTutor(const TutorInfoStruct* pInfo);
	static CTutor*	CreateNew()		{ return new CTutor; }

public:
	MYHEAP_DECLARATION(s_heap)
};

#endif
