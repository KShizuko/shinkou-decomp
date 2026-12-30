#if !defined(AFX_IMGNUMCOUNTER_H__82CC27B5_6D53_4F12_9107_176944BCD986__INCLUDED_)
#define AFX_IMGNUMCOUNTER_H__82CC27B5_6D53_4F12_9107_176944BCD986__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "ImageString.h"

class CImgNumCounter
{
public:
	CImgNumCounter();
	virtual ~CImgNumCounter();

	void	Scale		(int nPercent)		{ m_objImgString.SetScalePercent(nPercent); }
	void	SetShowPos	(CMyPos posShow)	{ m_objImgString.SetShowPos(posShow); }
	void	End			(void);
private:
	int		m_nNumber, m_nStep;
	DWORD	m_dwBeginTime;
	DWORD	m_dwInterval;

	CImageString	m_objImgString;
};

extern CImgNumCounter g_objImgNumCounter;

#endif
