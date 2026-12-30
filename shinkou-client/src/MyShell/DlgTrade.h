#if !defined(AFX_DLGTRADE_H__FDF39A2D_36C3_48F1_85CD_854601D04581__INCLUDED_)
#define AFX_DLGTRADE_H__FDF39A2D_36C3_48F1_85CD_854601D04581__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyGrid.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyEdit.h"
#include "MyImage.h"

class CDlgTrade : public CDialog
{
public:
	CDlgTrade(CWnd* pParent = NULL);
	BOOL		m_bShow ;
	int			m_nNpcPage ;
	int			m_nMpcPage ;
private:
	int			m_nReserved ;
	CPoint		m_Pnt ;
	BOOL		m_bMoneyAdd ;
public:
	void ResetTrade();
	void SetNpcMoney ();
	void SetMpcMoney ();
	void SetNpcGridContain();
	void SetMpcGridContain();
	void Show();
	enum { IDD = IDD_DIALOG_TRADE };
	CMyImage	m_TradeImgNpcFace ;
	CMyImage	m_TradeImgMpcFace ;
	CMyStatic	m_TradeStaMpcName ;
	CMyButton	m_TradeBtnMoneyNpcOk ;
	CMyButton	m_TradeCloseB;
	CMyGrid	m_TradeGriNpc ;
	CMyGrid m_TradeGriMpc ;
	CMyStatic m_TradeStaNpcName ;
	CMyStatic m_TradeStaNpcMoney ;
	CMyEdit	  m_TradeEdtMpcMoney ;
	CMyStatic m_TradeStaNpcAgree ;
	CMyButton m_TradeBtnMpcAgree ;
	CMyButton m_TradeBtnMoneyMpcOk ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnTradeBtnClose();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnMove(int x, int y);
	afx_msg void OnTradeBtnMoneympcok();
	afx_msg void OnTradeBtnMpcagree();
	afx_msg void OnBtnHelp();
	afx_msg void OnTradeCloseb();
	DECLARE_MESSAGE_MAP()

	friend class CMyShellDlg ;
};

#endif
