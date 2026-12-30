#if !defined(AFX_DLGQUERY_H__F2781CE1_7667_4C8A_A2A8_55B1A147C7B5__INCLUDED_)
#define AFX_DLGQUERY_H__F2781CE1_7667_4C8A_A2A8_55B1A147C7B5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyCheck.h"
#include "MyButton.h"
#include "DlgQuery_Role.h"
#include "DlgQuery_Medal.h"
#include "DlgQuery_Attr.h"
#include "DlgQuery_Head.h"
#include "DlgQuery_Title.h"

class CDlgQuery : public CDialog
{
public:
	void PopupCurChk ( BYTE btCurDlgID );
	void ShowChildDlg ( );
	void HideCurDlg ( BYTE btCurDlgID );
	void ShowCurDlg ( BYTE btCurDlgID );
	void SetAddPoint ( );
	void Show();
	CDlgQuery(CWnd* pParent = NULL);
	BOOL		m_bShow ;
	BOOL				m_bLoad ;
	int 				m_nPntX ;
	CPoint				m_Pnt ;
	int					m_Height ;
	int					m_Width ;
	CDlgQuery_Role		m_DlgRole;
	CDlgQuery_Medal		m_DlgMedal;
	CDlgQuery_Attr		m_DlgAttr;
	CDlgQuery_Head		m_DlgHead;
	CDlgQuery_Title		m_DlgTitle;
	BYTE				m_btCurChildDlgID ;
	DWORD				m_dwLastShowTime ;
	float				m_fFrameStep ;
	int					m_nFrameMode ;
	enum { IDD = IDD_DIALOG_QUERY };
	CMyButton	m_BtnHelp ;
	CMyCheck	m_ChkTitle;
	CMyCheck	m_ChkHead;
	CMyButton	m_QueryCloseBtn ;
	CMyCheck	m_ChkRole;
	CMyCheck	m_ChkMedal;
	CMyCheck	m_ChkAttr;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

public:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnQueryClose();
	afx_msg void OnChkAttr();
	afx_msg void OnChkMedal();
	afx_msg void OnChkRole();
	afx_msg void OnChkHead();
	afx_msg void OnChkTitle();
	afx_msg void OnBtnHelp();
	DECLARE_MESSAGE_MAP()
};

#endif
