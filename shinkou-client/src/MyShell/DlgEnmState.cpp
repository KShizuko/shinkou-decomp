#include "stdafx.h"
#include "myshell.h"
#include "DlgEnmState.h"

#include "Hero.h"
#include "Enemy.h"
#include "3dRoleData.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgEnmState::CDlgEnmState(CWnd* pParent )
	: CDialog(CDlgEnmState::IDD, pParent)
{
	m_bShow = false ;
}


void CDlgEnmState::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ENMSTATE_IMAFACE, m_EnmStateImaface);
	DDX_Control(pDX, IDC_STA6, m_Sta6);
	DDX_Control(pDX, IDC_STA5, m_Sta5);
	DDX_Control(pDX, IDC_STA1, m_Sta1);
	DDX_Control(pDX, IDC_STA2, m_Sta2);
	DDX_Control(pDX, IDC_STA3, m_Sta3);
	DDX_Control(pDX, IDC_STA4, m_Sta4);
	DDX_Control(pDX, IDC_STA7, m_Sta7);
	DDX_Control(pDX, IDC_ENMSTATE_BTN_DEL, m_EnmStateBtnDel);
	DDX_Control(pDX, IDC_ENMSTATE_BTN_CLOSE, m_EnmStateBtnClose);
}


BEGIN_MESSAGE_MAP(CDlgEnmState, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_ENMSTATE_BTN_CLOSE, OnEnmstateBtnClose)
	ON_BN_CLICKED(IDC_ENMSTATE_BTN_DEL, OnEnmstateBtnDel)
END_MESSAGE_MAP()

LRESULT CDlgEnmState::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_SHOWWINDOW )
	{
		m_bShow = wParam ;
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
		{
			return true ;
		}
		else if ( wParam == 2 )
		{
			return true ;
		}
	}

	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgEnmState::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush ;
}

BOOL CDlgEnmState::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgEnmState::GetWindowRect ( rect ) ;

	m_EnmStateImaface.Init ( rect.left, rect.top, NULL, BG_IMAGE ) ;

	m_Sta1.Init ( rect.left, rect.top ) ;
	m_Sta2.Init ( rect.left, rect.top ) ;
	m_Sta3.Init ( rect.left, rect.top ) ;
	m_Sta4.Init ( rect.left, rect.top ) ;
	m_Sta5.Init ( rect.left, rect.top ) ;
	m_Sta6.Init ( rect.left, rect.top ) ;
	m_Sta7.Init ( rect.left, rect.top ) ;
	m_EnmStateBtnDel.Init ( rect.left, rect.top, "Button250" ) ;
	m_EnmStateBtnClose.Init ( rect.left, rect.top, "Button5" ) ;

	return TRUE;
}

void CDlgEnmState::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgEnmState::OnEnmstateBtnClose()
{
	CDlgEnmState::ShowWindow ( SW_HIDE ) ;
}

void CDlgEnmState::OnEnmstateBtnDel()
{
	CDlgEnmState::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_ENMSTATE_DEL ) ;
}

void CDlgEnmState::DelEnemy()
{
	char strName[16] ;
	m_Sta1.GetWindowText ( strName, 16 ) ;
	if ( strName )
	{
		CEnemy* pEnemy = g_objHero.GetEnemyByName ( strName ) ;
		if ( pEnemy != NULL )
			g_objHero.DelEnemy ( pEnemy->GetID (), true ) ;
	}
	CDlgEnmState::ShowWindow ( SW_HIDE ) ;
}

void CDlgEnmState::SetEnemyNull(char *strName)
{
	m_EnmStateImaface.RemoveImage () ;
	m_Sta1.SetWindowText ( strName ) ;
	m_Sta2.SetWindowText ( NULL ) ;
	m_Sta3.SetWindowText ( NULL ) ;
	m_Sta4.SetWindowText ( NULL ) ;
	m_Sta5.SetWindowText ( NULL ) ;
	m_Sta6.SetWindowText ( NULL ) ;
	m_Sta7.SetWindowText ( NULL ) ;	
}
