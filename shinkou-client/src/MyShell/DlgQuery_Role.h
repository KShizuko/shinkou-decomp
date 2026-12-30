#if !defined(AFX_DLGQUERY_ROLE_H__7F2EE870_574F_4B36_890C_111149EC92EF__INCLUDED_)
#define AFX_DLGQUERY_ROLE_H__7F2EE870_574F_4B36_890C_111149EC92EF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyStatic.h"
#include "MyImage.h"

class CDlgQuery_Role : public CDialog
{
public:
	void Show ( int xPos, int yPos );
	CDlgQuery_Role(CWnd* pParent = NULL);
	void SetRoleInfo () ;

private:
	CPoint	m_DlgPnt ;
	int		m_nShowType ;
public:
	enum { IDD = IDD_DIALOG_QUERY_ROLE };
	CMyStatic	m_StaFamor;
	CMyStatic	m_StaStirps;
	CMyStatic	m_StaMValue;
	CMyStatic	m_StaName;
	CMyStatic	m_StaMerLev;
	CMyStatic	m_StaMerExp;
	CMyStatic	m_StaLev;
	CMyStatic	m_StaKnight;
	CMyStatic	m_StaFere;
	CMyStatic	m_StaTitle;
	CMyImage	m_ImgHead;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnMove(int x, int y);
	DECLARE_MESSAGE_MAP()
};

#endif