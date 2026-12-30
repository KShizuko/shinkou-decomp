#if !defined(AFX_DLGCONTACTKNIGHTAGEBASIC_H__INCLUDED_)
#define AFX_DLGCONTACTKNIGHTAGEBASIC_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyImage.h"
#include "MyStatic.h"

class CDlgContactKnightageBasic : public CDialog
{
public:
	void Show(int x, int y);
	void FlashInfo();
	CDlgContactKnightageBasic(CWnd* pParent = NULL);
private:
	CPoint	m_Pnt ;
	enum { IDD = IDD_DIALOG_CONTACT_KNIGHTAGE_BASIC };
	CMyStatic	m_StaKnightage ;
	CMyStatic	m_StaMoney ;
	CMyStatic	m_StaMemNum ;
	CMyStatic	m_StaJob ;
	CMyStatic	m_StaExploit ;
	CMyStatic	m_StaColonel ;
	CMyImage	m_ImgHead ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	DECLARE_MESSAGE_MAP()
};

#endif
