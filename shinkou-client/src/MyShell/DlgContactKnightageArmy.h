#if !defined(AFX_DLGCONTACTKNIGHTAGEARMY_H__INCLUDED_)
#define AFX_DLGCONTACTKNIGHTAGEARMY_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyEdit.h"

class CDlgContactKnightageArmy : public CDialog
{
public:
	void Show(int x, int y);
	void FlashWord();
	CDlgContactKnightageArmy(CWnd* pParent = NULL);
private:
	CPoint	m_Pnt ;
public:
	enum { IDD = IDD_DIALOG_CONTACT_KNIGHTAGE_ARMY };
	CMyEdit		m_Edt2 ;
	CMyEdit		m_Edt1 ;
	CMyButton	m_BtnChange1 ;
	CMyButton	m_BtnChange2 ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnChange2();
	afx_msg void OnBtnChange1();
	DECLARE_MESSAGE_MAP()
};

#endif
