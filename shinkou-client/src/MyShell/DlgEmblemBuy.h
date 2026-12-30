#if !defined(AFX_DLGEMBLEMBUY_H__650FD231_DD23_4D2C_9454_BC4F78B526E1__INCLUDED_)
#define AFX_DLGEMBLEMBUY_H__650FD231_DD23_4D2C_9454_BC4F78B526E1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyImage.h"
#include "MyButton.h"

class CDlgEmblemBuy : public CDialog
{
public:
	void InsertEmblem();
	void SetEmblemBuy();
	void Show();
	CDlgEmblemBuy(CWnd* pParent = NULL);
	BOOL				m_bShow ;
	int					m_nCurPage ;
private:
	CPoint				m_Pnt ;
	int					m_nCurIndex ;
	enum { IDD = IDD_DIALOG_EMBLEMBUY };
	CMyButton	m_BtnOk;
	CMyImage	m_Img6;
	CMyImage	m_Img5;
	CMyImage	m_Img4;
	CMyImage	m_Img3;
	CMyImage	m_Img2;
	CMyImage	m_Img1;
	CMyButton	m_BtnUp;
	CMyButton	m_BtnDown;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnUp();
	afx_msg void OnBtnDown();
	afx_msg void OnBtnClose();
	afx_msg void OnImgEmblem1();
	afx_msg void OnImgEmblem2();
	afx_msg void OnImgEmblem3();
	afx_msg void OnImgEmblem4();
	afx_msg void OnImgEmblem5();
	afx_msg void OnImgEmblem6();
	afx_msg void OnBtnOk();
	DECLARE_MESSAGE_MAP()
};

#endif
