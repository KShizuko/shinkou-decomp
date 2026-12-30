#if !defined(AFX_DLGHELP_H__87DF2D19_8209_4C10_BFFB_AF6ACACDE440__INCLUDED_)
#define AFX_DLGHELP_H__87DF2D19_8209_4C10_BFFB_AF6ACACDE440__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyList.h"

class CDlgHelp : public CDialog
{
public:
	void SetHelpText ( int nIndex );
	void Show ( int x, int y );
	CDlgHelp(CWnd* pParent = NULL);
private:
	CPoint			m_Pnt ;
public:
	enum { IDD = IDD_DIALOG_HELP };
	CMyList	m_LstTopic;
	CMyList	m_LstText;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnMove(int x, int y);
	DECLARE_MESSAGE_MAP()
};

#endif
