#if !defined(AFX_DLGQUEST_H__INCLUDED_)
#define AFX_DLGQUEST_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyCheck.h"
#include "MyList.h"
#include "MyStatic.h"

class CDlgQuest : public CDialog
{
public:
	void ResetQuestList();
	void Show();
	CDlgQuest(CWnd* pParent = NULL);
	BOOL				m_bShow ;
private:
	enum { IDD = IDD_DIALOG_QUEST };
	CMyStatic	m_StaRemainTime;
	CMyButton	m_BtnRemainTime;
	CMyList		m_LstQuest;
	CMyCheck	m_ChkQuest;
	CMyCheck	m_ChkCard;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnAbandon;
	CMyButton	m_BtnDoubleExp;
	CMyButton	m_BtnClose;
	CPoint				m_Pnt ;
	int					m_nPntX ;
	DWORD				m_dwLastShowTime ;
	float				m_fFrameStep ;
	int					m_nFrameMode ;
	BYTE				m_btCurPage ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnChkQuest();
	afx_msg void OnChkCard();
	afx_msg void OnBtnAbandon();
	afx_msg void OnBtnDoubleExp();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnRemainTime();
	DECLARE_MESSAGE_MAP()
};

#endif
