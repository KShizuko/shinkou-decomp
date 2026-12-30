#if !defined(AFX_DLGCONTACTKNIGHTAGESUB_H__INCLUDED_)
#define AFX_DLGCONTACTKNIGHTAGESUB_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyEdit.h"
#include "MyImage.h"
#include "MyStatic.h"

class CDlgContactKnightageSub : public CDialog
{
public:
	void Show(int x, int y);
	void FlashInfo();
	CDlgContactKnightageSub(CWnd* pParent = NULL);
private:
	CPoint	m_Pnt ;
public:
	enum { IDD = IDD_DIALOG_CONTACT_KNIGHTAGE_SUB };
	CMyStatic	m_StaJob ;
	CMyStatic	m_StaMoney ;
	CMyImage	m_ImgHead ;
	CMyEdit		m_EdtMoney ;
	CMyButton	m_BtnSub ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnSub();
	DECLARE_MESSAGE_MAP()
};

#endif
