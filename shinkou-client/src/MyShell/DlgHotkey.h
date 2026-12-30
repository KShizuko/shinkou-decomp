#if !defined(AFX_DLGHOTKEY_H__INCLUDED_)
#define AFX_DLGHOTKEY_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyList.h"
#include "MyButton.h"

const int	HOTKEY_PARENT_AMOUNT = 6 ;
const int	HOTKEY_CHILD_AMOUNT = 10 ;
extern int	g_nHotkeyValue[HOTKEY_PARENT_AMOUNT * HOTKEY_CHILD_AMOUNT] ;

class CDlgHotkey : public CDialog
{
public:
	void Show ( int x, int y );
	void SetChildList ( int nParent ) ;
	void GetHotkeyText ( int nValue, char* pszText ) ;
	CDlgHotkey(CWnd* pParent = NULL);
private:
	CPoint				m_Pnt ;
	WORD				m_wVirtualKey ;
	WORD				m_wModifiers ;
	char				m_szHotKey[32] ;
	char				m_szKeyDefault[8] ;
	enum { IDD = IDD_DIALOG_HOTKEY };
	CHotKeyCtrl	m_HotKey;
	CMyList		m_LstParent;
	CMyList		m_LstChild;
	CMyButton	m_BtnRevert;
	CMyButton	m_BtnChange;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnHotkeyBtnChange();
	afx_msg void OnHotkeyBtnSet();
	afx_msg void OnHotkeyBtnRevert();
	DECLARE_MESSAGE_MAP()
};

#endif
