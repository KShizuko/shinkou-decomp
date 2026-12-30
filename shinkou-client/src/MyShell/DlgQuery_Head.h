#if !defined(AFX_DLGQUERY_HEAD_H__INCLUDED_)
#define AFX_DLGQUERY_HEAD_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyImage.h"

class CDlgQuery_Head : public CDialog
{
public:
	void Show(int x, int y);
	CDlgQuery_Head(CWnd* pParent = NULL);
private:
	CPoint		m_Pnt ;
	enum { IDD = IDD_DIALOG_QUERY_SKILL };
	CMyButton	m_BtnUp ;
	CMyButton	m_BtnDown ;
	CMyImage	m_ImgHeadB ;
	CMyButton	m_BtnChoose ;
	CMyImage	m_ImgHead1 ;
	CMyImage	m_ImgHead2 ;
	CMyImage	m_ImgHead3 ;
	CMyImage	m_ImgHead4 ;
	CMyImage	m_ImgHead5 ;
	CMyImage	m_ImgHead6 ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnChoose();
	afx_msg void OnBtnDown();
	afx_msg void OnBtnUp();
	DECLARE_MESSAGE_MAP()
};

#endif
