#if !defined(AFX_DLGCONTACT_H__INCLUDED_)
#define AFX_DLGCONTACT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyCheck.h"
#include "DlgContactKnightage.h"
#include "DlgContactTeacher.h"
#include "DlgContactFriend.h"
#include "DlgQGood.h"

class CDlgContact : public CDialog
{
public:
	void Show();
	void OnChkKnightage();
	void OnChkTeacher();
	void OnChkFriend();
	CDlgContact(CWnd* pParent = NULL);
	BOOL	m_bShow ;
private:
	void HidePage(BYTE btPage);
	void ShowPage(BYTE btPage);
	CPoint	m_Pnt ;
	int		m_nPntX ;
	BYTE	m_btCurPage ;
	DWORD	m_dwLastShowTime ;
	float	m_fFrameStep ;
	int		m_nFrameMode ;
public:
	enum { IDD = IDD_DIALOG_CONTACT };
	CDlgContactKnightage	m_DlgKnightage ;
	CDlgContactTeacher		m_DlgTeacher ;
	CDlgContactFriend		m_DlgFriend ;
	CDlgQGood				m_DlgEnemy ;
	CMyCheck	m_ChkEnemy ;
	CMyButton	m_BtnClose ;
	CMyCheck	m_ChkTeacher ;
	CMyCheck	m_ChkKnightage ;
	CMyCheck	m_ChkFriend ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnClose();
	afx_msg void OnChkEnemy();
	DECLARE_MESSAGE_MAP()
};

#endif
