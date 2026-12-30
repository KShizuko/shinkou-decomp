#if !defined(AFX_DLGQUERY_MEDAL_H__INCLUDED_)
#define AFX_DLGQUERY_MEDAL_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyImage.h"

class CDlgQuery_Medal : public CDialog
{
public:
	void ShowMedal();
	void Show(int x, int y);
	CDlgQuery_Medal(CWnd* pParent = NULL);
private:
	void SetMedal(int nPos, DWORD dwMedal);
	void ClearMedal();
	CPoint		m_Pnt ;
	BYTE		m_btCurPage ;
	int			m_nCurMedal ;
	enum { IDD = IDD_DIALOG_QUERY_WEAPON };
	CMyButton	m_BtnUp ;
	CMyButton	m_BtnDown ;
	CMyButton	m_BtnChoose ;
	CMyImage	m_ImgHonor1 ;
	CMyImage	m_ImgHonor2 ;
	CMyImage	m_ImgHonor3 ;
	CMyImage	m_ImgHonor4 ;
	CMyImage	m_ImgHonor5 ;
	CMyImage	m_ImgHonor6 ;
	CMyImage	m_ImgHonorB ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnChoose();
	afx_msg void OnBtnDown();
	afx_msg void OnBtnUp();
	DECLARE_MESSAGE_MAP()
};

#endif
