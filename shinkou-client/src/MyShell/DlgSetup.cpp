#include "stdafx.h"
#include "MyShell.h"
#include "DlgSetup.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
#ifdef _SOUND_DISABLE
	#define DXPlaySound
#endif

CDlgSetup::CDlgSetup(CWnd* pParent )
	: CDialog(CDlgSetup::IDD, pParent)
{
	m_bShow = false ;
	m_Pnt = CPoint ( 0, 0 ) ;
	m_nScreenMode = 0 ;
	m_nInterface = 0 ;
}


void CDlgSetup::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SETUP_BTN_RELOGIN, m_SetupBtnRelogin);
	DDX_Control(pDX, IDC_SETUP_BTN_HELP, m_SetupBtnHelp);
	DDX_Control(pDX, IDC_SETUP_BTN_OTHER, m_SetupBtnChat);
	DDX_Control(pDX, IDC_SETUP_BTN_MUSIC, m_SetupBtnMusic);
	DDX_Control(pDX, IDC_SETUP_BTN_GRAPH, m_SetupBtnGraph);
	DDX_Control(pDX, IDC_SETUP_BTN_HOTKEY, m_SetupBtnHotkey);
	DDX_Control(pDX, IDC_SETUP_BTN_EXIT, m_SetupBtnExit);
	DDX_Control(pDX, IDC_SETUP_BTN_DELETE, m_SetupBtnDelete);
	DDX_Control(pDX, IDC_SETUP_BTN_RETURN, m_SetupBtnReturn);
}


BEGIN_MESSAGE_MAP(CDlgSetup, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_SETUP_BTN_RETURN, OnSetupBtnReturn)
	ON_BN_CLICKED(IDC_SETUP_BTN_EXIT, OnSetupBtnExit)
	ON_BN_CLICKED(IDC_SETUP_BTN_DELETE, OnSetupBtnDelete)
	ON_BN_CLICKED(IDC_BTN_HELP, OnBtnHelp)
	ON_BN_CLICKED(IDC_SETUP_BTN_HOTKEY, OnSetupBtnHotkey)
	ON_BN_CLICKED(IDC_SETUP_BTN_CLOSES, OnSetupBtnCloses)
	ON_BN_CLICKED(IDC_SETUP_BTN_OTHER, OnSetupBtnOther)
	ON_BN_CLICKED(IDC_SETUP_CHK_NAMEOPEN, OnSetupChkNameopen)
	ON_BN_CLICKED(IDC_SETUP_BTN_GRAPH, OnSetupBtnGraph)
	ON_BN_CLICKED(IDC_SETUP_BTN_MUSIC, OnSetupBtnMusic)
	ON_BN_CLICKED(IDC_SETUP_BTN_HELP, OnSetupBtnHelp)
	ON_BN_CLICKED(IDC_SETUP_BTN_RELOGIN, OnSetupBtnRelogin)
END_MESSAGE_MAP()

LRESULT CDlgSetup::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam == false )
		{
			DXPlaySound ( "Sound/close.wav" ) ;
			m_bShow = false ;
		}
		else
		{
			DXPlaySound ( "Sound/open.wav" ) ;
			m_bShow = true ;
		}
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
		{
			CDlgSetup::OnSetupBtnReturn () ;
			return true ;
		}
		else if ( wParam == 2 )
		{
			CDlgSetup::OnSetupBtnExit () ;
			return true ;
		}
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgSetup::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush ;
}

BOOL CDlgSetup::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgSetup::GetWindowRect ( rect ) ;

	m_SetupBtnExit.Init ( rect.left, rect.top, "Button103" ) ;
	m_SetupBtnDelete.Init ( rect.left, rect.top, "Button102" ) ;
	m_SetupBtnReturn.Init ( rect.left, rect.top, "Button1013" ) ;
	m_SetupBtnRelogin.Init ( rect.left, rect.top, "Button1017" ) ;

	m_SetupBtnGraph.Init ( rect.left, rect.top, "Button1014", 2 ) ;
	m_SetupBtnMusic.Init ( rect.left, rect.top, "Button1015", 2 ) ;
	m_SetupBtnHotkey.Init ( rect.left, rect.top, "Button107", 2 ) ;
	m_SetupBtnChat.Init ( rect.left, rect.top, "Button108", 2 ) ;
	m_SetupBtnHelp.Init ( rect.left, rect.top, "Button1016", 2 ) ;

	m_DlgGraph.Create ( IDD_DIALOG_PROSS, this ) ;
	m_DlgGraph.GetWindowRect ( rect ) ;
	m_DlgGraph.MoveWindow ( 0, 22, rect.Width (), rect.Height (), true ) ;
	m_DlgGraph.ShowWindow ( SW_SHOW ) ;
	m_DlgGraph.EnableWindow ( false ) ;

	m_DlgMusic.Create ( IDD_DIALOG_HP, this ) ;
	m_DlgMusic.GetWindowRect ( rect ) ;
	m_DlgMusic.MoveWindow ( 0, 22, rect.Width (), rect.Height (), true ) ;
	m_DlgMusic.ShowWindow ( SW_SHOW ) ;
	m_DlgMusic.EnableWindow ( false ) ;

	m_DlgHotkey.Create ( IDD_DIALOG_HOTKEY, this ) ;
	m_DlgHotkey.GetWindowRect ( rect ) ;
	m_DlgHotkey.MoveWindow ( 0, 22, rect.Width (), rect.Height (), true ) ;
	m_DlgHotkey.ShowWindow ( SW_SHOW ) ;
	m_DlgHotkey.EnableWindow ( false ) ;

	m_DlgChat.Create ( IDD_DIALOG_CHAT, this ) ;
	m_DlgChat.GetWindowRect ( rect ) ;
	m_DlgChat.MoveWindow ( 0, 22, rect.Width (), rect.Height (), true ) ;
	m_DlgChat.ShowWindow ( SW_SHOW ) ;
	m_DlgChat.EnableWindow ( false ) ;

	m_DlgHelp.Create ( IDD_DIALOG_HELP, this ) ;
	m_DlgHelp.GetWindowRect ( rect ) ;
	m_DlgHelp.MoveWindow ( 0, 22, rect.Width (), rect.Height (), true ) ;
	m_DlgHelp.ShowWindow ( SW_SHOW ) ;
	m_DlgHelp.EnableWindow ( false ) ;

	CDlgSetup::OnSetupBtnGraph () ;

	return TRUE;
}

void CDlgSetup::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgSetup::Show()
{
	if ( m_bShow )
	{
		CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
													  "Dialog10",
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->Show ( m_nScreenMode, m_Pnt.x, m_Pnt.y + 2 ) ;
		else
			return ;

		switch ( m_nScreenMode )
		{
		case 0:
			m_DlgGraph.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		case 1:
			m_DlgMusic.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		case 2:
			m_DlgHotkey.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		case 3:
			m_DlgChat.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		case 4:
			m_DlgHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		}

		m_SetupBtnExit.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_SetupBtnDelete.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_SetupBtnReturn.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_SetupBtnRelogin.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_SetupBtnGraph.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_SetupBtnMusic.Show ( m_Pnt.x - 4, m_Pnt.y ) ;
		m_SetupBtnHotkey.Show ( m_Pnt.x - 4, m_Pnt.y ) ;
		m_SetupBtnChat.Show ( m_Pnt.x - 4, m_Pnt.y ) ;
		m_SetupBtnHelp.Show ( m_Pnt.x - 4, m_Pnt.y ) ;
	}
}

void CDlgSetup::OnSetupBtnReturn()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	CDlgSetup::EnableWindow ( false ) ;
}

void CDlgSetup::OnSetupBtnExit()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	CDlgSetup::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_EXIT, 0 ) ;
}

void CDlgSetup::OnSetupBtnRelogin()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	CDlgSetup::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_EXIT_LOGIN, 0 ) ;
}

void CDlgSetup::OnSetupBtnDelete()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	CDlgSetup::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_63, 0 ) ;
}

void CDlgSetup::OnBtnHelp()
{
	CDlgSetup::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_HELPDLG_SHOW, DLG_SETUP ) ;
}

void CDlgSetup::OnSetupBtnCloses()
{
	CDlgSetup::OnSetupBtnReturn () ;
}

void CDlgSetup::OnSetupChkNameopen()
{
}

void CDlgSetup::OnSetupBtnGraph()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
	CDlgSetup::ProcessCheck ( 0 ) ;
	m_SetupBtnGraph.SetCheckValue ( 1 ) ;
	m_DlgGraph.EnableWindow ( true ) ;
}

void CDlgSetup::OnSetupBtnMusic()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
	CDlgSetup::ProcessCheck ( 1 ) ;
	m_SetupBtnMusic.SetCheckValue ( 1 ) ;
	m_DlgMusic.EnableWindow ( true ) ;
}

void CDlgSetup::OnSetupBtnHotkey()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
	CDlgSetup::ProcessCheck ( 2 ) ;
	m_SetupBtnHotkey.SetCheckValue ( 1 ) ;
	m_DlgHotkey.EnableWindow ( true ) ;
}

void CDlgSetup::OnSetupBtnOther()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
	CDlgSetup::ProcessCheck ( 3 ) ;
	m_SetupBtnChat.SetCheckValue ( 1 ) ;
	m_DlgChat.EnableWindow ( true ) ;
}

void CDlgSetup::OnSetupBtnHelp()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
	CDlgSetup::ProcessCheck ( 4 ) ;
	m_SetupBtnHelp.SetCheckValue ( 1 ) ;
	m_DlgHelp.EnableWindow ( true ) ;
}

void CDlgSetup::ProcessCheck(int nCurMode)
{
	if ( nCurMode != m_nScreenMode )
	{
		switch ( m_nScreenMode )
		{
		case 0:
			m_SetupBtnGraph.SetCheckValue ( 0 ) ;
			m_DlgGraph.EnableWindow ( false ) ;
			break ;
		case 1:
			m_SetupBtnMusic.SetCheckValue ( 0 ) ;
			m_DlgMusic.EnableWindow ( false ) ;
			break ;
		case 2:
			m_SetupBtnHotkey.SetCheckValue ( 0 ) ;
			m_DlgHotkey.EnableWindow ( false ) ;
			break ;
		case 3:
			m_SetupBtnChat.SetCheckValue ( 0 ) ;
			m_DlgChat.EnableWindow ( false ) ;
			break ;
		case 4:
			m_SetupBtnHelp.SetCheckValue ( 0 ) ;
			m_DlgHelp.EnableWindow ( false ) ;
			break ;
		}
	}

	m_nScreenMode = nCurMode ;
}

void CDlgSetup::OnResourceLose()
{
}
