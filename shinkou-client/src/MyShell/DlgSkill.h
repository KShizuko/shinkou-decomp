#if !defined(AFX_DLGSKILL_H__B52B4C15_0E55_4C25_9D5A_2A32AD1D90D0__INCLUDED_)
#define AFX_DLGSKILL_H__B52B4C15_0E55_4C25_9D5A_2A32AD1D90D0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyCheck.h"
#include "MyImage.h"
#include "MyStatic.h"

const int	AMOUNT_SKILL_PAGE = 7 ;
const int	AMOUNT_SKILL_ID = 50 ;

class CDlgSkill : public CDialog
{
public:
	void ClearMagicSkill();
	void SetMagicSkill();
	void SetMagicExp();
	void Show ();
	CDlgSkill(CWnd* pParent = NULL);
	BOOL				m_bShow ;
	int					m_nAppTime ;
private:
	CPoint				m_Pnt ;
	int 				m_nPntX ;

	DWORD				m_dwLastShowTime ;
	float				m_fFrameStep ;
	int					m_nFrameMode ;
	int					m_nCurIndex ;
	int					m_nMagicIDType[AMOUNT_SKILL_ID] ;
	BYTE				m_btLifeMode ;
	enum { IDD = IDD_DIALOG_SKILL };
	CMyCheck	m_ChkOther;
	CMyStatic	m_StaName7;
	CMyStatic	m_StaName6;
	CMyStatic	m_StaName5;
	CMyStatic	m_StaName4;
	CMyStatic	m_StaName3;
	CMyStatic	m_StaName2;
	CMyStatic	m_StaName1;
	CMyStatic	m_StaExp7;
	CMyStatic	m_StaExp6;
	CMyStatic	m_StaExp5;
	CMyStatic	m_StaExp4;
	CMyStatic	m_StaExp3;
	CMyStatic	m_StaExp2;
	CMyStatic	m_StaExp1;
	CMyStatic	m_StaDesc7;
	CMyStatic	m_StaDesc6;
	CMyStatic	m_StaDesc5;
	CMyStatic	m_StaDesc4;
	CMyStatic	m_StaDesc3;
	CMyStatic	m_StaDesc2;
	CMyStatic	m_StaDesc1;
	CMyImage	m_Img7;
	CMyImage	m_Img6;
	CMyButton	m_BtnHelp;
	CMyImage	m_Img1;
	CMyImage	m_Img2;
	CMyImage	m_Img3;
	CMyImage	m_Img4;
	CMyImage	m_Img5;
	CMyCheck	m_ChkPro;
	CMyCheck	m_ChkLife;
	CMyButton	m_BtnUp;
	CMyButton	m_BtnDown;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnSkillBtnClose();
	afx_msg void OnSkillChkPro();
	afx_msg void OnSkillChkLife();
	afx_msg void OnSkillChkOther();
	afx_msg void OnSkillBtnDown();
	afx_msg void OnSkillBtnUp();
	afx_msg void OnSkillImg1();
	afx_msg void OnSkillImg2();
	afx_msg void OnSkillImg3();
	afx_msg void OnSkillImg4();
	afx_msg void OnSkillImg5();
	afx_msg void OnSkillImg6();
	afx_msg void OnSkillImg7();
	afx_msg void OnSkillBtnHelp();
	DECLARE_MESSAGE_MAP()
};

#endif
