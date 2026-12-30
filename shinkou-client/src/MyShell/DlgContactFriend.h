#if !defined(AFX_DLGCONTACTFRIEND_H__INCLUDED_)
#define AFX_DLGCONTACTFRIEND_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyImage.h"
#include "MyList.h"
#include "MyStatic.h"

class CDlgContactFriend : public CDialog
{
public:
	void Show(int x, int y);
	void SetFriendList();
	void SetFriendInfo();
	void DelSelectFriend();
	CDlgContactFriend(CWnd* pParent = NULL);
	int		m_nCurIndex ;
private:
	void ClearFriendInfo();
	CPoint	m_Pnt ;
public:
	enum { IDD = IDD_DIALOG_CONTACT_FRIEND };
	CMyButton	m_BtnHelp ;
	CMyImage	m_ImgHead ;
	CMyList		m_LstFriend ;
	CMyButton	m_BtnOnline ;
	CMyButton	m_BtnLevWord ;
	CMyButton	m_BtnLev ;
	CMyButton	m_BtnBreak ;
	CMyButton	m_BtnBlood ;
	CMyStatic	m_StaWork ;
	CMyStatic	m_StaStirps ;
	CMyStatic	m_StaMerLev ;
	CMyStatic	m_StaMerExp ;
	CMyStatic	m_StaLev ;
	CMyStatic	m_StaKnight ;
	CMyStatic	m_StaFere ;
	CMyStatic	m_StaDuke ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnLevword();
	afx_msg void OnBtnBlood();
	afx_msg void OnBtnBreak();
	afx_msg void OnBtnHelp();
	DECLARE_MESSAGE_MAP()
};

#endif
