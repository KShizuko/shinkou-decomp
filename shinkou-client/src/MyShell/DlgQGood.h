#if !defined(AFX_DLGQGOOD_H__F0D52391_A424_4576_9D82_0187632812BE__INCLUDED_)
#define AFX_DLGQGOOD_H__F0D52391_A424_4576_9D82_0187632812BE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyImage.h"
#include "MyList.h"
#include "MyStatic.h"

class CDlgQGood : public CDialog
{
public:
	void Show(int x, int y);
	void SetEnemyList();
	void SetEnemyInfo();
	CDlgQGood(CWnd* pParent = NULL);
	int		m_nCurIndex ;
private:
	void ClearEnemyInfo();
	CPoint	m_Pnt ;
	enum { IDD = IDD_DIALOG_QGOOD };
	CMyButton	m_BtnHelp ;
	CMyStatic	m_StaWork ;
	CMyStatic	m_StaStirps ;
	CMyStatic	m_StaMerLev ;
	CMyStatic	m_StaMerExp ;
	CMyStatic	m_StaLev ;
	CMyStatic	m_StaKnight ;
	CMyStatic	m_StaFere ;
	CMyStatic	m_StaDuke ;
	CMyList		m_LstEnemy ;
	CMyImage	m_ImgHead ;
	CMyButton	m_BtnDel ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnDel();
	afx_msg void OnBtnHelp();
	DECLARE_MESSAGE_MAP()
};

#endif
