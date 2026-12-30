#if !defined(AFX_DLGSETUP_H__EF87810C_42E8_4B00_981A_0646A6D9AFDB__INCLUDED_)
#define AFX_DLGSETUP_H__EF87810C_42E8_4B00_981A_0646A6D9AFDB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyCheck.h"
#include "DlgSetup_Graph.h"
#include "DlgSetup_Music.h"
#include "DlgHotkey.h"
#include "DlgChat.h"
#include "DlgHelp.h"

class CDlgSetup : public CDialog
{
public:
	void Show ();
	CDlgSetup(CWnd* pParent = NULL);
	BOOL				m_bShow ;
	int					m_nInterface ;
	CDlgSetup_Graph		m_DlgGraph ;
	CDlgSetup_Music		m_DlgMusic ;
	CDlgHotkey			m_DlgHotkey ;
	CDlgChat			m_DlgChat ;
	CDlgHelp			m_DlgHelp ;
private:
	CPoint				m_Pnt ;
	int					m_nScreenMode ;
public:
	enum { IDD = IDD_DIALOG_SETUP };
	CMyButton	m_SetupBtnRelogin;
	CMyCheck	m_SetupBtnHelp;
	CMyCheck	m_SetupBtnChat;
	CMyCheck	m_SetupBtnMusic;
	CMyCheck	m_SetupBtnGraph;
	CMyCheck	m_SetupBtnHotkey;
	CMyButton	m_SetupBtnExit;
	CMyButton	m_SetupBtnDelete;
	CMyButton	m_SetupBtnReturn;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

public:
	void OnResourceLose();
	void ProcessCheck ( int nCurMode );
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnSetupBtnReturn();
	afx_msg void OnSetupBtnExit();
	afx_msg void OnSetupBtnRelogin();
	afx_msg void OnSetupBtnDelete();
	afx_msg void OnBtnHelp();
	afx_msg void OnSetupBtnCloses();
	afx_msg void OnSetupChkNameopen();
	afx_msg void OnSetupBtnGraph();
	afx_msg void OnSetupBtnMusic();
	afx_msg void OnSetupBtnHotkey();
	afx_msg void OnSetupBtnOther();
	afx_msg void OnSetupBtnHelp();
	DECLARE_MESSAGE_MAP()
};

#endif
