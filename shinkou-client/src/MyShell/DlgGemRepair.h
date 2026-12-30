#if !defined(AFX_DLGGEMREPAIR_H__INCLUDED_)
#define AFX_DLGGEMREPAIR_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyImage.h"

class CDlgGemRepair : public CDialog
{
public:
	void SetPickUpItemID( int nID ) { m_nPickUpItemID = nID ; }
	void ResetPickUpItem();
	void Show();
	CDlgGemRepair(CWnd* pParent = NULL);
	BOOL				m_bShow ;
private:
	CPoint				m_Pnt ;
	int					m_nPickUpItemID ;
	enum { IDD = IDD_DIALOG_KNIGHTAGE };
	CMyImage	m_ImgItem;
	CMyImage	m_ImgGem;
	CMyButton	m_BtnRepair;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnRepair();
	afx_msg void OnBtnClose();
	DECLARE_MESSAGE_MAP()
};

#endif
