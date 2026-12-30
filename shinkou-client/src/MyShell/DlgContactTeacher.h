#if !defined(AFX_DLGCONTACTTEACHER_H__INCLUDED_)
#define AFX_DLGCONTACTTEACHER_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyImage.h"
#include "MyStatic.h"

class CDlgContactTeacher : public CDialog
{
public:
	void Show(int x, int y);
	void FlashHeads();
	void FlashPerson();
	CDlgContactTeacher(CWnd* pParent = NULL);
private:
	CPoint	m_Pnt ;
	int		m_nCurHead ;
	enum { IDD = IDD_DIALOG_CONTACT_TEACHER };
	CMyButton	m_BtnTeacher ;
	CMyButton	m_BtnRemoveCon ;
	CMyStatic	m_StaWork ;
	CMyStatic	m_StaStirps ;
	CMyStatic	m_StaMerLev ;
	CMyStatic	m_StaMerExp ;
	CMyStatic	m_StaLev ;
	CMyStatic	m_StaKnight ;
	CMyStatic	m_StaFere ;
	CMyStatic	m_StaDuke ;
	CMyImage	m_ImgHead ;
	CMyImage	m_ImgTeacher ;
	CMyImage	m_ImgSelf ;
	CMyImage	m_ImgFellow ;
	CMyImage	m_ImgStudent1 ;
	CMyImage	m_ImgStudent2 ;
	CMyImage	m_ImgStudent3 ;
	CMyImage	m_ImgStudent4 ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnRemoveCon();
	afx_msg void OnBtnTeacher();
	afx_msg void OnImgTeacher();
	afx_msg void OnImgSelf();
	afx_msg void OnImgFellow();
	afx_msg void OnImgStudent1();
	afx_msg void OnImgStudent2();
	afx_msg void OnImgStudent3();
	afx_msg void OnImgStudent4();
	DECLARE_MESSAGE_MAP()
};

#endif
