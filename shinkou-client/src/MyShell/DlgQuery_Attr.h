#if !defined(AFX_DLGQUERY_ATTR_H__INCLUDED_)
#define AFX_DLGQUERY_ATTR_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyStatic.h"

class CDlgQuery_Attr : public CDialog
{
public:
	void FlashAttr();
	void FlashPoint();
	void Show(int x, int y);
	CDlgQuery_Attr(CWnd* pParent = NULL);
private:
	CPoint		m_Pnt ;
	int			m_nForce ;
	int			m_nAddForce ;
	int			m_nSpeed ;
	int			m_nAddSpeed ;
	int			m_nHealth ;
	int			m_nAddHealth ;
	int			m_nSoul ;
	int			m_nAddSoul ;
	int			m_nAddPoint ;
	BYTE		m_btProfession ;
	enum { IDD = IDD_DIALOG_QUERY_MISSION };
	CMyButton	m_BtnUp1 ;
	CMyButton	m_BtnDown1 ;
	CMyButton	m_BtnUp2 ;
	CMyButton	m_BtnDown2 ;
	CMyButton	m_BtnUp3 ;
	CMyButton	m_BtnDown3 ;
	CMyButton	m_BtnUp4 ;
	CMyButton	m_BtnDown4 ;
	CMyButton	m_BtnOk ;
	CMyStatic	m_StaRes ;
	CMyStatic	m_StaPower ;
	CMyStatic	m_StaMain ;
	CMyStatic	m_StaMagic ;
	CMyStatic	m_StaMagDef ;
	CMyStatic	m_StaMagAtk ;
	CMyStatic	m_StaLeftPnt ;
	CMyStatic	m_StaHp ;
	CMyStatic	m_StaEne ;
	CMyStatic	m_StaDef ;
	CMyStatic	m_StaCel ;
	CMyStatic	m_StaBurden ;
	CMyStatic	m_StaAtk ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnRandom();
	afx_msg void OnBtnOk();
	afx_msg void OnBtnUp1();
	afx_msg void OnBtnDown1();
	afx_msg void OnBtnUp2();
	afx_msg void OnBtnDown2();
	afx_msg void OnBtnUp3();
	afx_msg void OnBtnDown3();
	afx_msg void OnBtnUp4();
	afx_msg void OnBtnDown4();
	DECLARE_MESSAGE_MAP()
};

#endif
