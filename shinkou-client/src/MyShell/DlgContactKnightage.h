#if !defined(AFX_DLGCONTACTKNIGHTAGE_H__INCLUDED_)
#define AFX_DLGCONTACTKNIGHTAGE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "DlgContactKnightageBasic.h"
#include "DlgContactKnightageSub.h"
#include "DlgContactKnightageConnect.h"
#include "DlgContactKnightageMember.h"
#include "DlgContactKnightageArmy.h"
#include "DlgContactKnightageFunction.h"

class CDlgContactKnightage : public CDialog
{
public:
	void Show(int x, int y);
	void FlashKnightage();
	CDlgContactKnightage(CWnd* pParent = NULL);
private:
	void HidePage(BYTE btPage);
	void ShowPage(BYTE btPage);
	CPoint	m_Pnt ;
	BYTE	m_btCurPage ;
public:
	enum { IDD = IDD_DIALOG_CONTACT_KNIGHTAGE };
	CDlgContactKnightageBasic		m_DlgBasic ;
	CDlgContactKnightageSub			m_DlgSub ;
	CDlgContactKnightageConnect		m_DlgConnect ;
	CDlgContactKnightageMember		m_DlgMember ;
	CDlgContactKnightageArmy		m_DlgArmy ;
	CDlgContactKnightageFunction	m_DlgFunction ;
	CMyButton	m_BtnHelp ;
	CMyButton	m_BtnSub ;
	CMyButton	m_BtnRandom ;
	CMyButton	m_BtnMember ;
	CMyButton	m_BtnConnect ;
	CMyButton	m_BtnBasic ;
	CMyButton	m_BtnArmy ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnBasic();
	afx_msg void OnBtnSub();
	afx_msg void OnBtnConnect();
	afx_msg void OnBtnMember();
	afx_msg void OnBtnArmy();
	afx_msg void OnBtnRandom();
	afx_msg void OnBtnHelp();
	DECLARE_MESSAGE_MAP()
};

#endif
