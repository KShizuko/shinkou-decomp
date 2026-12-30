#if !defined(AFX_DLGPROGRESS_H__7BA0DA9E_A767_4C93_A658_0538136563C4__INCLUDED_)
#define AFX_DLGPROGRESS_H__7BA0DA9E_A767_4C93_A658_0538136563C4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyImage.h"
#include "MyProgress.h"
#include "MyStatic.h"

class CDlgProgress : public CDialog
{
public:
	void Show();
	CDlgProgress(CWnd* pParent = NULL);
	BOOL				m_bShow ;
private:
	CPoint				m_Pnt ;
	CRect				m_PrgRect[7] ;
	BYTE				m_btCurMovePrg ;
	DWORD				m_dwHeroLev ;
public:
	enum { IDD = IDD_DIALOG_PROGRESS };
	CMyStatic	m_StaLev;
	CMyProgress	m_PrgPetMp;
	CMyProgress	m_PrgPetHp;
	CMyProgress	m_PrgPetExp;
	CMyProgress	m_PrgHeroMp;
	CMyProgress	m_PrgHeroHp;
	CMyProgress	m_PrgHeroHeavy;
	CMyProgress	m_PrgHeroForce;
	CMyImage	m_ImgHead;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnImgHeads();
	DECLARE_MESSAGE_MAP()
};

#endif
