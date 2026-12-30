#if !defined(AFX_DLGROLECREATE_H__D27F8954_E6C4_407D_9E3D_A4ADF0879630__INCLUDED_)
#define AFX_DLGROLECREATE_H__D27F8954_E6C4_407D_9E3D_A4ADF0879630__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyImage.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyCheck.h"
#include "MyEdit.h"
#include "DlgProIntro.h"
#include "3DSimpleRole.h"
#include "Game3DEffectEx.h"

class CDlgRoleCreate : public CDialog
{
public:
	void SetAcnAndPsw( const char* strAccount, const char* strPassword );
	void Show();
	void CreateRole();
	CDlgRoleCreate(CWnd* pParent = NULL);
	BOOL				m_bShow ;
	CDlgProIntro		m_DlgProIntro ;
private:
	BYTE				m_btSex ;
	BYTE				m_btRace ;
	BYTE				m_btPro ;
	BYTE				m_ucStat[4] ;
	BYTE				m_ucRefuse ;
	BYTE				m_ucStatBase[3][4] ;
	BYTE				m_ucStatScheme[2][3][4] ;
	char				m_strRoleType[64] ;
	char				m_strRoleName[16] ;
	char				m_strAccount[16] ;
	char				m_strPassword[16] ;
	C3DSimpleRole		m_ShowRoleA ;
	C3DSimpleRole		m_ShowRoleB ;
	DWORD				m_dwReserved ;
	BYTE				m_ucSlide ;
	int					m_nSlideOffset ;
	BYTE				m_ucSlideRace ;
	BYTE				m_ucScheme ;
	CGame3DEffectEx		m_objWeather ;
	C3DSimpleRole		m_ShowRoleC ;
public:
	void ShowStat();
	void SetScheme(BYTE ucScheme);
	void SetRaceImage();
	enum { IDD = IDD_DIALOG_ROLECREATE };
	CMyImage			m_ImgRace ;
	CMyStatic			m_StaEndurance ;
	CMyStatic			m_StaStrength ;
	CMyStatic			m_StaSpirit ;
	CMyStatic			m_StaAgility ;
	CMyImage			m_ImgPro ;
	CMyButton			m_BtnRight ;
	CMyCheck			m_ChkMale ;
	CMyButton			m_BtnLeft ;
	CMyCheck			m_ChkFemale ;
	CMyImage			m_ImgBk ;
	CMyButton			m_Btn1540 ;
	CMyImage			m_Img2 ;
	CMyImage			m_Img1 ;
	CMyButton			m_RoleCreateExitBtn;
	CMyStatic			m_RoleCreateDataSta ;
	CMyEdit				m_RoleCreateNameEdt ;
	CMyButton			m_RoleCreateOkBtn ;
	CMyButton			m_BtnScheme2 ;
	CMyButton			m_BtnScheme1 ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnRolecreateBtnOk();
	afx_msg void OnRolecreateBtnExit();
	afx_msg void OnBtnScheme1();
	afx_msg void OnBtnScheme2();
	afx_msg void OnRolechooseMimg1();
	afx_msg void OnBtnMale();
	afx_msg void OnBtnFemale();
	afx_msg void OnBtnLeft();
	afx_msg void OnBtnRight();
	DECLARE_MESSAGE_MAP()
};

#endif
