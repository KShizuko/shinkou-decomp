#if !defined(AFX_DLGCONTACTKNIGHTAGEFUNCTION_H__INCLUDED_)
#define AFX_DLGCONTACTKNIGHTAGEFUNCTION_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyList.h"
#include "MyStatic.h"

class CDlgContactKnightageFunction : public CDialog
{
public:
	void Show(int x, int y);
	void FlashSubList();
	CDlgContactKnightageFunction(CWnd* pParent = NULL);
	char	m_strCurName[32] ;
private:
	CPoint	m_Pnt ;
	BYTE	m_btReserved ;
	int		m_nCurIndex ;
	enum { IDD = IDD_DIALOG_CONTACT_KNIGHTAGE_FUNCTION };
	CMyStatic	m_StaMemNum ;
	CMyStatic	m_StaLeader ;
	CMyList		m_LstSub ;
	CMyButton	m_BtnAppSub ;
	CMyButton	m_BtnAppNear ;
	CMyButton	m_BtnRemove ;
	CMyButton	m_BtnBuild ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnAppSub();
	afx_msg void OnBtnBuild();
	afx_msg void OnBtnRemove();
	afx_msg void OnBtnAppNear();
	DECLARE_MESSAGE_MAP()
};

#endif
