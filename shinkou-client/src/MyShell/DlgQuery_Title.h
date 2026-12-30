#if !defined(AFX_DLGQUERY_TITLE_H__INCLUDED_)
#define AFX_DLGQUERY_TITLE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyStatic.h"
#include "MyList.h"

class CDlgQuery_Title : public CDialog
{
public:
	void Show(int x, int y);
	CDlgQuery_Title(CWnd* pParent = NULL);
private:
	CPoint		m_Pnt ;
	int			m_nCurTitle ;
	enum { IDD = IDD_DIALOG_QUERY_TITLE };
	CMyStatic	m_StaTitle ;
	CMyList		m_LstTitle ;
	CMyButton	m_BtnShow ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnShow();
	DECLARE_MESSAGE_MAP()
};

#endif
