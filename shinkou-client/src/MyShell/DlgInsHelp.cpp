#include "stdafx.h"
#include "myshell.h"
#include "DlgInsHelp.h"

#include "Hero.h"
#include "3DRoleData.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgInsHelp::CDlgInsHelp(CWnd* pParent )
	: CDialog(CDlgInsHelp::IDD, pParent)
{
	m_bShow = false ;
	m_Pnt = CPoint (0, 0 ) ;
	m_bFlash = false ;
	m_bTipShow = false ;
	m_nCurTipIndex = 0 ;
}


void CDlgInsHelp::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_INSHELP_BTN_CLOSEB, m_InsHelpBtnCloseB);
	DDX_Control(pDX, IDC_INSHELP_BTN_TIP, m_InsHelpBtnTip);
	DDX_Control(pDX, IDC_INSHELP_BTN_PAGEUP, m_InsHelpBtnPageUp);
	DDX_Control(pDX, IDC_INSHELP_BTN_PAGEDOWN, m_InsHelpBtnPageDown);
	DDX_Control(pDX, IDC_INSHELP_BTN_HELP, m_InsHelpBtnHelp);
	DDX_Control(pDX, IDC_INSHELP_BTN_MORE, m_InsHelpBtnMore);
	DDX_Control(pDX, IDC_INSHELP_BTN_CLOSES, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgInsHelp, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_INSHELP_BTN_CLOSES, OnInshelpBtnCloses)
	ON_BN_CLICKED(IDC_INSHELP_BTN_MORE, OnInshelpBtnMore)
	ON_BN_CLICKED(IDC_INSHELP_BTN_HELP, OnInshelpBtnHelp)
	ON_BN_CLICKED(IDC_INSHELP_BTN_CLOSEB, OnInshelpBtnCloseb)
	ON_BN_CLICKED(IDC_INSHELP_BTN_TIP, OnInshelpBtnTip)
	ON_BN_CLICKED(IDC_INSHELP_BTN_PAGEUP, OnInshelpBtnPageup)
	ON_BN_CLICKED(IDC_INSHELP_BTN_PAGEDOWN, OnInshelpBtnPagedown)
END_MESSAGE_MAP()

HBRUSH CDlgInsHelp::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush ;
}

BOOL CDlgInsHelp::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgInsHelp::GetWindowRect ( rect ) ;

	m_BtnClose.Init ( rect.left, rect.top, "Button5" ) ;
	m_InsHelpBtnCloseB.Init ( rect.left, rect.top, "Button3" ) ;
	m_InsHelpBtnMore.Init ( rect.left, rect.top, "Button491" ) ;
	m_InsHelpBtnHelp.Init ( rect.left, rect.top, "Button490", 32 ) ;
	m_InsHelpBtnTip.Init ( rect.left, rect.top, "Button492" ) ;
	m_InsHelpBtnPageUp.Init ( rect.left, rect.top, "Button271" ) ;
	m_InsHelpBtnPageDown.Init ( rect.left, rect.top, "Button272" ) ;
	m_InsHelpBtnHelp.EnableWindow ( false ) ;

	return TRUE;
}

void CDlgInsHelp::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

LRESULT CDlgInsHelp::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_SHOWWINDOW:
		m_bShow = wParam ;
		break ;
	case WM_COMMAND:
		if ( wParam == 1 )
		{
			return true ;
		}
		else if ( wParam == 2 )
		{
			return true ;
		}
		break ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

void CDlgInsHelp::OnInshelpBtnCloses()
{
}

void CDlgInsHelp::OnInshelpBtnMore()
{
	::ShellExecute(m_hWnd, NULL, g_objGameDataSet.GetStr ( 10367 ), NULL, NULL, SW_SHOW );
}

void CDlgInsHelp::OnInshelpBtnHelp()
{
	m_InsHelpBtnHelp.EnableWindow ( false ) ;
	m_InsHelpBtnHelp.SetCurFrame ( 0 ) ;
	CDlgInsHelp::MoveWindow ( ( _SCR_WIDTH - 494 ) / 2, ( _SCR_HEIGHT - 288 ) / 2, 494, 288, true ) ;
	CDlgInsHelp::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_INSHELP_SHOW ) ;
}

void CDlgInsHelp::OnInshelpBtnTip()
{
	m_bTipShow = true ;
}

void CDlgInsHelp::OnInshelpBtnPageup()
{
	if ( m_nCurTipIndex > 0 )
		m_nCurTipIndex-- ;
}

void CDlgInsHelp::OnInshelpBtnPagedown()
{
	if ( m_nCurTipIndex < g_obj3DRoleData.GetTipsAmount () - 1 )
		m_nCurTipIndex++ ;
}

void CDlgInsHelp::OnInshelpBtnCloseb()
{
	OnInshelpBtnCloses();
}