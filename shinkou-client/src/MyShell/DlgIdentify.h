#if !defined(AFX_DLGIDENTIFY_H__276DF337_1146_4A29_8B97_397D47C2BEF2__INCLUDED_)
#define AFX_DLGIDENTIFY_H__276DF337_1146_4A29_8B97_397D47C2BEF2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyImage.h"
#include "MyStatic.h"

class CDlgIdentify : public CDialog
{
public:
	void SetPickUpItemID( int nID );
	void Show();
	CDlgIdentify(CWnd* pParent = NULL);
	BOOL				m_bShow ;
private:
	CPoint				m_Pnt ;
	int					m_nPickUpItemID ;
	enum { IDD = IDD_DIALOG_IDENTIFY };
	CMyImage	m_ImgGood;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnCancel;
	CMyStatic	m_StaIdentMoney;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnOk();
	DECLARE_MESSAGE_MAP()
};

#endif
