#if !defined(AFX_DLGLOGIN_H__CFBF876A_07F8_4B55_AF0F_F3ABB3ABDD4A__INCLUDED_)
#define AFX_DLGLOGIN_H__CFBF876A_07F8_4B55_AF0F_F3ABB3ABDD4A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyCheck.h"
#include "MyEdit.h"
#include "MyList.h"
#include "3DRole.h"

#include "GameInput.h"
#include <vector>

typedef struct
{
	int		nTrack;
	float	fScale;
	float	fPosX;
	float	fPosY;
	float	fStepX;
	float	fStepY;
	int		nEndX;
	DWORD	dwBeginTime;
}LoginWalkerInfo;

struct LoginObjSet
{
	virtual ~LoginObjSet()
	{
		for ( size_t i = 0; i < m_set.size (); i++ )
			if ( m_set[i] )
				::operator delete ( m_set[i] ) ;
		m_set.clear () ;
	}
	std::vector<void*> m_set;
};

class CDlgLogin : public CDialog
{
public:
	void Show();
	CDlgLogin(CWnd* pParent = NULL);
	BOOL		m_bShow ;
private:
	LoginWalkerInfo	m_infoTrack[6] ;
	LoginWalkerInfo	m_infoWalker[6] ;
	HBRUSH		m_Hbr ;
	CPoint		m_Pnt ;
	CGameInputStr m_GameInputStr ;
	BOOL		m_bLoad ;
	UINT		m_uCurrentEdt ;
	char		m_szServerName[10][32] ;
	char		m_strGroup[16] ;
	char		m_szServerIp[10][32] ;
	BOOL		m_bReserved0 ;
	BOOL		m_bReserved1 ;
	LoginObjSet	m_setObj ;
	BYTE		m_ucMode ;
	C3DRole		m_objRole ;
	int			m_nCurServer ;
	int			m_nCurGroup ;

public:
	void SetMode();
	void LoadServer(int nGroup);
	void EnableServerCheck(int nServer);
	void ClearServerCheck(int nServer);
	enum { IDD = IDD_DIALOG_LOGIN };
	CMyButton	m_BtnLogin ;
	CMyButton	m_BtnBack ;
	CMyButton	m_LoginExitBtn ;
	CMyButton	m_LoginRecordBtn ;
	CMyCheck	m_ChkServer9 ;
	CMyCheck	m_ChkServer8 ;
	CMyCheck	m_ChkServer7 ;
	CMyCheck	m_ChkServer6 ;
	CMyCheck	m_ChkServer5 ;
	CMyCheck	m_ChkServer4 ;
	CMyCheck	m_ChkServer3 ;
	CMyCheck	m_ChkServer2 ;
	CMyCheck	m_ChkServer10 ;
	CMyCheck	m_ChkServer1 ;
	CMyList		m_LstGroup ;
	CMyEdit		m_LoginAccountEdt;
	CMyEdit		m_LoginPasswordEdt;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnLoginBtnOk();
	afx_msg void OnLoginBtnExit();
	afx_msg void OnLoginBtnNew();
	afx_msg void OnBtnHelp();
	afx_msg void OnLoginBtnRecord();
	afx_msg void OnSetfocusLoginEdtAccount();
	afx_msg void OnSetfocusLoginEdtPassword();
	afx_msg void OnLoginServer1();
	afx_msg void OnLoginServer2();
	afx_msg void OnLoginServer3();
	afx_msg void OnLoginServer4();
	afx_msg void OnLoginServer5();
	afx_msg void OnLoginServer6();
	afx_msg void OnLoginServer7();
	afx_msg void OnLoginServer8();
	afx_msg void OnLoginServer9();
	afx_msg void OnLoginServer10();
	afx_msg void OnServerBtnOk();
	afx_msg void OnServerBtnExit();
	DECLARE_MESSAGE_MAP()
};

#endif
