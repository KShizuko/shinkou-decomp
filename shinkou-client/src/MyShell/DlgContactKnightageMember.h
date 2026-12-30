#if !defined(AFX_DLGCONTACTKNIGHTAGEMEMBER_H__INCLUDED_)
#define AFX_DLGCONTACTKNIGHTAGEMEMBER_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyImage.h"
#include "MyList.h"
#include "MyStatic.h"

#define		KNIGHTAGE_MEMBER_MAX	400
#define		KNIGHTAGE_MEMBER_PAGE	5

class CDlgContactKnightageMember : public CDialog
{
public:
	void Show(int x, int y);
	void SetMemberList();
	void SetMemberInfo();
	void SetMode(BYTE btMode);
	CDlgContactKnightageMember(CWnd* pParent = NULL);
	int		m_nCurPage ;
	char	m_strCurName[32] ;
	BYTE	m_btMode ;
private:
	void ClearMemberInfo();
	CPoint	m_Pnt ;
	int		m_nCurIndex ;
	BYTE	m_btAppoint ;
	char	m_strMember[KNIGHTAGE_MEMBER_MAX][32] ;
	int		m_nMemberState[KNIGHTAGE_MEMBER_MAX] ;
	int		m_nMemberAmount ;
public:
	enum { IDD = IDD_DIALOG_CONTACT_KNIGHTAGE_MEMBER };
	CMyButton	m_BtnRemoveFun ;
	CMyButton	m_BtnFunMove ;
	CMyButton	m_BtnAppSub ;
	CMyButton	m_BtnAppNear ;
	CMyButton	m_BtnUp ;
	CMyButton	m_BtnDown ;
	CMyList		m_LstMember ;
	CMyStatic	m_StaWork ;
	CMyStatic	m_StaStirps ;
	CMyStatic	m_StaMedal ;
	CMyStatic	m_StaLev ;
	CMyStatic	m_StaJob ;
	CMyStatic	m_StaExploit ;
	CMyImage	m_ImgHead ;
	CMyButton	m_BtnMedal ;
	CMyButton	m_BtnDelMem ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnDelMem();
	afx_msg void OnBtnMedal();
	afx_msg void OnBtnDown();
	afx_msg void OnBtnUp();
	afx_msg void OnBtnAppNear();
	afx_msg void OnBtnAppSub();
	afx_msg void OnBtnFunMove();
	afx_msg void OnBtnRemoveFun();
	DECLARE_MESSAGE_MAP()
};

#endif
