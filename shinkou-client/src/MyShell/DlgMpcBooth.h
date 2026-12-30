#if !defined(AFX_DLGMPCBOOTH_H__A803F2DE_2B13_431F_B74D_491D80E2CD71__INCLUDED_)
#define AFX_DLGMPCBOOTH_H__A803F2DE_2B13_431F_B74D_491D80E2CD71__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyImage.h"
#include "MyStatic.h"

class CDlgMpcBooth : public CDialog
{
public:
	int GetMouseMoveIndex();
	void ClearMpcBooteh();
	void SetMpcBooth();
	void SetPickUpState ( OBJID nIconRealID );
	void Show();
	CDlgMpcBooth(CWnd* pParent = NULL);
	BOOL				m_bShow ;
	OBJID				m_nCurRealID ;
private:
	void FillMpcBooth ( int nEnd );
	void GetBackItem ( int nIndex );
	BYTE				m_btMode ;
	CPoint				m_Pnt ;
	OBJID				m_nIconRealID ;
	int					m_nCurBase ;
	enum { IDD = IDD_DIALOG_MPCBOOTH };
	CMyButton	m_MpcBoothBtnRecall;
	CMyStatic	m_StaPrice1;
	CMyStatic	m_StaPrice2;
	CMyStatic	m_StaPrice3;
	CMyStatic	m_StaPrice4;
	CMyStatic	m_StaPrice5;
	CMyStatic	m_StaPrice6;
	CMyImage	m_MpcBoothImaGood1;
	CMyImage	m_MpcBoothImaGood2;
	CMyImage	m_MpcBoothImaGood3;
	CMyImage	m_MpcBoothImaGood4;
	CMyImage	m_MpcBoothImaGood5;
	CMyImage	m_MpcBoothImaGood6;
	CMyButton	m_BtnGetBack1;
	CMyButton	m_BtnGetBack2;
	CMyButton	m_BtnGetBack3;
	CMyButton	m_BtnGetBack4;
	CMyButton	m_BtnGetBack5;
	CMyButton	m_BtnGetBack6;
	CMyButton	m_MpcBoothBtnUp;
	CMyButton	m_MpcBoothBtnDown;
	CMyButton	m_MpcBoothBtnCloseS;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnMpcboothBtnCloses();
	afx_msg void OnMpcboothBtnUp();
	afx_msg void OnMpcboothBtnDown();
	afx_msg void OnMpcboothBtnGetback1();
	afx_msg void OnMpcboothBtnGetback2();
	afx_msg void OnMpcboothBtnGetback3();
	afx_msg void OnMpcboothBtnGetback4();
	afx_msg void OnMpcboothBtnGetback5();
	afx_msg void OnMpcboothBtnGetback6();
	afx_msg void OnMpcboothImaGood1();
	afx_msg void OnMpcboothImaGood2();
	afx_msg void OnMpcboothImaGood3();
	afx_msg void OnMpcboothImaGood4();
	afx_msg void OnMpcboothImaGood5();
	afx_msg void OnMpcboothImaGood6();
	afx_msg void OnMpcboothBtnRecall();
	DECLARE_MESSAGE_MAP()
};

#endif
