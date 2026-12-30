#if !defined(AFX_DLGIMPROVE_H__4370C54E_32A0_46F7_88CC_0E4A60256C90__INCLUDED_)
#define AFX_DLGIMPROVE_H__4370C54E_32A0_46F7_88CC_0E4A60256C90__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyImage.h"
#include "MyButton.h"

class CDlgImprove : public CDialog
{
public:
	CDlgImprove(CWnd* pParent = NULL);
	BOOL				m_bShow ;
private:
	CPoint				m_Pnt ;
	int					m_nIconRealID ;
	OBJID				m_GoodID ;
	OBJID				m_GemID[4] ;

public:
	void ResetImproveDlg();
	BOOL TestGem( OBJID idType, OBJID idItem );
	DWORD GetMouseMoveId();
	void SetPickUpState( OBJID nIconRealID );
	void Show();
	enum { IDD = IDD_DIALOG_IMPROVE };
	CMyImage	m_ImproveImaGem4;
	CMyImage	m_ImproveImaGem3;
	CMyImage	m_ImproveImaGem2;
	CMyImage	m_ImproveImaGem;
	CMyButton	m_ImproveBtnCloseB;
	CMyImage	m_ImproveImaGood;
	CMyButton	m_ImproveBtnImp;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnImproveBtnImp();
	afx_msg void OnImproveBtnCloseb();
	DECLARE_MESSAGE_MAP()
};

#endif
