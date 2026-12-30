#if !defined(AFX_DLGCONTACTKNIGHTAGECONNECT_H__INCLUDED_)
#define AFX_DLGCONTACTKNIGHTAGECONNECT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyList.h"

class CDlgContactKnightageConnect : public CDialog
{
public:
	void Show(int x, int y);
	void FlashList();
	CDlgContactKnightageConnect(CWnd* pParent = NULL);
private:
	CPoint	m_Pnt ;
	int		m_nCurFriend ;
	int		m_nCurEnemy ;
public:
	enum { IDD = IDD_DIALOG_CONTACT_KNIGHTAGE_CONNECT };
	CMyList		m_LstFriend ;
	CMyList		m_LstEnemy ;
	CMyButton	m_BtnDelFrd ;
	CMyButton	m_BtnDelEnm ;
	CMyButton	m_BtnAddFrd ;
	CMyButton	m_BtnAddEnm ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnAddFrd();
	afx_msg void OnBtnDelFrd();
	afx_msg void OnBtnDelEnm();
	afx_msg void OnBtnAddEnm();
	DECLARE_MESSAGE_MAP()
};

#endif
