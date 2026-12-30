#if !defined(AFX_DLGMSG_H__2F09F147_268E_41EC_9B1C_B91079669EEF__INCLUDED_)
#define AFX_DLGMSG_H__2F09F147_268E_41EC_9B1C_B91079669EEF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyCheck.h"
#include "MyScrollButton.h"

class CDlgMsg : public CDialog
{
public:
	void PopupCurCheck( BYTE btCurChannel );
	void Show();
	void CloseAllChannel();
	CDlgMsg(CWnd* pParent = NULL);
	BOOL				m_bShow ;
	BOOL				m_bLBtnDown ;
private:
	CPoint				m_Pnt ;
	BYTE				m_btCurChannel ;
	int					m_nHeight ;
	int					m_nWidth ;
	BYTE				m_btCurShowLine ;
	CPoint				m_MousePnt ;
	enum { IDD = IDD_DIALOG_MSG };
	CMyButton	m_BtnSize;
	CMyButton	m_BtnResume;
	CMyScrollButton	m_BtnUp;
	CMyScrollButton	m_BtnDown;
	CMyButton	m_BtnClear;
	CMyCheck	m_BtnUpTeam;
	CMyCheck	m_BtnUpPrivate;
	CMyCheck	m_BtnUpKnight;
	CMyCheck	m_BtnUpFriend;
	CMyCheck	m_BtnUpCur;
	CMyCheck	m_BtnUpAll;
	CMyCheck	m_BtnTeam;
	CMyCheck	m_BtnPrivate;
	CMyCheck	m_BtnKnight;
	CMyCheck	m_BtnFriend;
	CMyCheck	m_BtnCur;
	CMyCheck	m_BtnAll;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnAll();
	afx_msg void OnBtnCur();
	afx_msg void OnBtnFriend();
	afx_msg void OnBtnTeam();
	afx_msg void OnBtnPrivate();
	afx_msg void OnBtnKnight();
	afx_msg void OnBtnClear();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
public:
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
protected:
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnBtnUpall();
	afx_msg void OnBtnUpcur();
	afx_msg void OnBtnUpfriend();
	afx_msg void OnBtnUpteam();
	afx_msg void OnBtnUpprivate();
	afx_msg void OnBtnUpknight();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
};

#endif
