#if !defined(AFX_DLGSETUP_GRAPH_H__INCLUDED_)
#define AFX_DLGSETUP_GRAPH_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyCheck.h"

class CDlgSetup_Graph : public CDialog
{
public:
	void Show ( int x, int y );
	CDlgSetup_Graph(CWnd* pParent = NULL);
private:
	CPoint			m_Pnt ;
public:
	enum { IDD = IDD_DIALOG_PROSS };
	CMyCheck	m_ChkItemOn;
	CMyCheck	m_ChkItemOff;
	CMyCheck	m_ChkOn;
	CMyCheck	m_ChkOff;
	CMyCheck	m_ChkShadowReal;
	CMyCheck	m_ChkShadowSimple;
	CMyCheck	m_ChkPlayerOn;
	CMyCheck	m_ChkHpBarOn;
	CMyCheck	m_ChkPlayerOff;
	CMyCheck	m_ChkHpBarOff;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

public:
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnChkShadowReal();
	afx_msg void OnChkShadowSimple();
	afx_msg void OnChkPlayerOn();
	afx_msg void OnChkPlayerOff();
	afx_msg void OnChkHpBarOn();
	afx_msg void OnChkHpBarOff();
	afx_msg void OnChkOn();
	afx_msg void OnChkOff();
	afx_msg void OnChkItemOn();
	afx_msg void OnChkItemOff();
	DECLARE_MESSAGE_MAP()
};

#endif
