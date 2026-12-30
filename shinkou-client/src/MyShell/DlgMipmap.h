#if !defined(AFX_DLGMIPMAP_H__89EA4D28_B9C6_41BA_911C_F2B753893F6B__INCLUDED_)
#define AFX_DLGMIPMAP_H__89EA4D28_B9C6_41BA_911C_F2B753893F6B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyStatic.h"

class CDlgMipmap : public CDialog
{
public:
	void Show();
	CDlgMipmap(CWnd* pParent = NULL);
	BOOL				m_bShow ;
	BOOL				m_bMapHide ;
private:
	CPoint				m_Pnt ;
	BYTE				m_btMipmapMode ;
	OBJID				m_MapID ;
	enum { IDD = IDD_DIALOG_MIPMAP };
	CMyStatic	m_StaName;
	CMyButton	m_BtnZoomOut;
	CMyButton	m_BtnZoomIn;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnClose();
	afx_msg void OnBtnZoomIn();
	afx_msg void OnBtnZoomOut();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
};

#endif
