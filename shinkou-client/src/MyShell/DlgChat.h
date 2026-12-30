#if !defined(AFX_DLGCHAT_H__852F2B8C_AAA9_40F5_8720_688D087302AA__INCLUDED_)
#define AFX_DLGACT_H__852F2B8C_AAA9_40F5_8720_688D087302AA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyImage.h"

class CDlgChat : public CDialog
{
public:
	void ChangeColor ( int nColorIndex );
	void Show ( int x, int y );
	CDlgChat(CWnd* pParent = NULL);
	int			m_nColorLog[6] ;
	DWORD		m_dwColor[10] ;
private:
	CPoint		m_Pnt ;
	USHORT		m_usCurChannel ;
	DWORD		m_dwCurColor ;
	BOOL		m_bColorList ;
public:
	enum { IDD = IDD_DIALOG_CHAT };
	CMyImage	m_ChatImgCc9;
	CMyImage	m_ChatImgCc10;
	CMyImage	m_ChatImgCc1;
	CMyImage	m_ChatImgCc2;
	CMyImage	m_ChatImgCc3;
	CMyImage	m_ChatImgCc4;
	CMyImage	m_ChatImgCc5;
	CMyImage	m_ChatImgCc6;
	CMyImage	m_ChatImgCc7;
	CMyImage	m_ChatImgCc8;
	CMyImage	m_ChatImgBc;
	CMyImage	m_ChatImgDc;
	CMyImage	m_ChatImgGc;
	CMyImage	m_ChatImgSc;
	CMyImage	m_ChatImgHc;
	CMyButton	m_ChatBtnS;
	CMyButton	m_ChatBtnH;
	CMyButton	m_ChatBtnG;
	CMyButton	m_ChatBtnD;
	CMyButton	m_ChatBtnB;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnChatBtnCloses();
	afx_msg void OnBtnHelp();
	afx_msg void OnChatCloseb();
	afx_msg void OnChatBtnRecord();
	afx_msg void OnChatBtnSift();
	afx_msg void OnChatImgGc();
	afx_msg void OnChatChkG();
	afx_msg void OnChatChkB();
	afx_msg void OnChatChkD();
	afx_msg void OnChatChkH();
	afx_msg void OnChatChkS();
	afx_msg void OnChatImgDc();
	afx_msg void OnChatImgSc();
	afx_msg void OnChatImgBc();
	afx_msg void OnChatImgHc();
	afx_msg void OnChatImgCc1();
	afx_msg void OnChatImgCc2();
	afx_msg void OnChatImgCc3();
	afx_msg void OnChatImgCc4();
	afx_msg void OnChatImgCc5();
	afx_msg void OnChatImgCc6();
	afx_msg void OnChatImgCc7();
	afx_msg void OnChatImgCc8();
	afx_msg void OnChatImgCc9();
	afx_msg void OnChatImgCc10();
	DECLARE_MESSAGE_MAP()
};

#endif