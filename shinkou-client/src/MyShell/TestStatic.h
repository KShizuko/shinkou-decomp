#if !defined(AFX_TESTSTATIC_H__13AB40C2_A84B_4208_9DFF_7E5E6B76FD45__INCLUDED_)
#define AFX_TESTSTATIC_H__13AB40C2_A84B_4208_9DFF_7E5E6B76FD45__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class CTestStatic : public CStatic
{
public:
	CTestStatic();

public:

public:

	protected:
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

public:
	virtual ~CTestStatic();

protected:
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnSysKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);

	DECLARE_MESSAGE_MAP()
};

#endif
