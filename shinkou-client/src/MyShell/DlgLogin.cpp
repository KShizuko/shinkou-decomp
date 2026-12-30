#include "stdafx.h"
#include "MyShell.h"
#include "DlgLogin.h"

#include "NetMsg.h"
#include "../ndsound/ndsound.h"
#include "BaseFunc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifdef _SOUND_DISABLE
	#define DXPlaySound
#endif

extern int GameLoginServer(const char* pszAccount, const char* pszPsw, const char* pszServerIP, const char* pszServerName);

static BOOL s_bKeyReady = false ;
static int s_nBkPos = 1024 ;

CDlgLogin::CDlgLogin(CWnd* pParent )
	: CDialog(CDlgLogin::IDD, pParent)
{
	m_uCurrentEdt = 0 ;
	m_bReserved0 = true ;
	m_bReserved1 = true ;
	m_ucMode = 1 ;
	m_Hbr = CreateSolidBrush ( 0 ) ;
	m_nCurServer = 1 ;
	m_nCurGroup = 1 ;
	m_bShow = false ;
	static const LoginWalkerInfo infoTrack[6] =
	{
		{ 0, 0.13f, 800.0f, 400.0f, 3.0f, 1.0f, 1024, 0 },
		{ 1, 0.17f, 750.0f, 310.0f, 3.5f, 1.0f, 1024, 0 },
		{ 2, 0.2f,  0.0f,   150.0f, 4.5f, 0.84f, 800, 0 },
		{ 3, 0.3f,  256.0f, 200.0f, 6.0f, 1.3f, 1024, 0 },
		{ 4, 0.4f,  0.0f,   200.0f, 7.0f, 1.1f, 1024, 0 },
		{ 5, 0.5f,  512.0f, 300.0f, 8.0f, 2.0f, 1024, 0 },
	} ;
	for ( int i = 0; i < 6; i++ )
	{
		m_infoTrack[i] = infoTrack[i] ;
		m_infoWalker[i].nTrack = -1 ;
	}
}


void CDlgLogin::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SERVER_BTN_OK, m_BtnLogin);
	DDX_Control(pDX, IDC_SERVER_BTN_EXIT, m_BtnBack);
	DDX_Control(pDX, IDC_LOGIN_BTN_EXIT, m_LoginExitBtn);
	DDX_Control(pDX, IDC_LOGIN_BTN_RECORD, m_LoginRecordBtn);
	DDX_Control(pDX, IDC_LOGIN_SERVER9, m_ChkServer9);
	DDX_Control(pDX, IDC_LOGIN_SERVER8, m_ChkServer8);
	DDX_Control(pDX, IDC_LOGIN_SERVER7, m_ChkServer7);
	DDX_Control(pDX, IDC_LOGIN_SERVER6, m_ChkServer6);
	DDX_Control(pDX, IDC_LOGIN_SERVER5, m_ChkServer5);
	DDX_Control(pDX, IDC_LOGIN_SERVER4, m_ChkServer4);
	DDX_Control(pDX, IDC_LOGIN_SERVER3, m_ChkServer3);
	DDX_Control(pDX, IDC_LOGIN_SERVER2, m_ChkServer2);
	DDX_Control(pDX, IDC_LOGIN_SERVER10, m_ChkServer10);
	DDX_Control(pDX, IDC_LOGIN_SERVER1, m_ChkServer1);
	DDX_Control(pDX, IDC_LOGIN_LST_GROUP, m_LstGroup);
	DDX_Control(pDX, IDC_LOGIN_EDT_ACCOUNT, m_LoginAccountEdt);
	DDX_Control(pDX, IDC_LOGIN_EDT_PASSWORD, m_LoginPasswordEdt);
}


BEGIN_MESSAGE_MAP(CDlgLogin, CDialog)
	ON_BN_CLICKED(IDC_LOGIN_BTN_OK, OnLoginBtnOk)
	ON_BN_CLICKED(IDC_LOGIN_BTN_NEW, OnLoginBtnNew)
	ON_BN_CLICKED(IDC_BTN_HELP, OnBtnHelp)
	ON_BN_CLICKED(IDC_LOGIN_BTN_RECORD, OnLoginBtnRecord)
	ON_BN_CLICKED(IDC_LOGIN_BTN_NET, OnLoginBtnNew)
	ON_EN_SETFOCUS(IDC_LOGIN_EDT_ACCOUNT, OnSetfocusLoginEdtAccount)
	ON_EN_SETFOCUS(IDC_LOGIN_EDT_PASSWORD, OnSetfocusLoginEdtPassword)
	ON_BN_CLICKED(IDC_LOGIN_SERVER1, OnLoginServer1)
	ON_BN_CLICKED(IDC_LOGIN_SERVER2, OnLoginServer2)
	ON_BN_CLICKED(IDC_LOGIN_SERVER3, OnLoginServer3)
	ON_BN_CLICKED(IDC_LOGIN_BTN_ADD, OnLoginBtnNew)
	ON_BN_CLICKED(IDC_LOGIN_SERVER4, OnLoginServer4)
	ON_BN_CLICKED(IDC_LOGIN_SERVER5, OnLoginServer5)
	ON_BN_CLICKED(IDC_LOGIN_SERVER6, OnLoginServer6)
	ON_BN_CLICKED(IDC_LOGIN_SERVER7, OnLoginServer7)
	ON_BN_CLICKED(IDC_LOGIN_SERVER8, OnLoginServer8)
	ON_BN_CLICKED(IDC_LOGIN_SERVER9, OnLoginServer9)
	ON_BN_CLICKED(IDC_LOGIN_SERVER10, OnLoginServer10)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_SERVER_BTN_EXIT, OnServerBtnExit)
	ON_BN_CLICKED(IDC_SERVER_BTN_OK, OnServerBtnOk)
	ON_BN_CLICKED(IDC_LOGIN_BTN_EXIT, OnLoginBtnExit)
END_MESSAGE_MAP()

BOOL CDlgLogin::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgLogin::GetWindowRect ( rect ) ;
	m_BtnLogin.Init ( 0, 0, "Button13" ) ;
	m_BtnBack.Init ( 0, 0, "Button14" ) ;
	m_LoginExitBtn.Init ( 0, 0, "Button1" ) ;
	m_LoginRecordBtn.Init ( 0, 0, "Button12" ) ;
	m_ChkServer9.Init ( 0, 0, "Button1i", 2 ) ;
	m_ChkServer8.Init ( 0, 0, "Button1h", 2 ) ;
	m_ChkServer7.Init ( 0, 0, "Button1g", 2 ) ;
	m_ChkServer6.Init ( 0, 0, "Button1f", 2 ) ;
	m_ChkServer5.Init ( 0, 0, "Button1e", 2 ) ;
	m_ChkServer4.Init ( 0, 0, "Button1d", 2 ) ;
	m_ChkServer3.Init ( 0, 0, "Button1c", 2 ) ;
	m_ChkServer2.Init ( 0, 0, "Button1b", 2 ) ;
	m_ChkServer10.Init ( 0, 0, "Button1j", 2 ) ;
	m_ChkServer1.Init ( 0, 0, "Button1a", 2 ) ;
	m_LstGroup.Init ( 0, 0, NULL, 1 ) ;
	m_LstGroup.SetFontColor ( 0xffff00 ) ;
	m_LstGroup.SetParentCob ( this ) ;
	m_LoginAccountEdt.Init ( 0, 0, NULL, 0x000000, 0xffffff ) ;
	m_LoginAccountEdt.SetLimitText ( 15 ) ;
	m_LoginPasswordEdt.Init ( 0, 0, NULL, 0x000000, 0xffffff ) ;
	m_LoginPasswordEdt.SetLimitText ( 15 ) ;
	m_LoginPasswordEdt.SetPasswordType () ;
	m_objRole.SetLook ( 300 ) ;

	char strText[32] ;
	if ( GetPrivateProfileString ( "Account", "AccountRecord", "", strText, 16, g_strSetupIni ) )
		m_LoginAccountEdt.SetWindowText ( strText ) ;

	int nGroupAmount = GetPrivateProfileInt ( "Header", "GroupAmount", 0, ".\\Server.dat" ) ;
	if ( nGroupAmount == 0 )
	{
		CDlgLogin::MessageBox ( g_objGameDataSet.GetStr ( 10012 ) ) ;
		return false ;
	}
	for ( int i = 1; i <= nGroupAmount; i++ )
	{
		char szKey[32] ;
		sprintf ( szKey, "Group%d", i ) ;
		char szGroup[32] ;
		GetPrivateProfileString ( "Header", szKey, "", szGroup, 32, ".\\Server.dat" ) ;
		if ( strlen ( szGroup ) )
			m_LstGroup.AddString ( szGroup ) ;
	}
	return TRUE;
}

HBRUSH CDlgLogin::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return m_Hbr ;
}

void CDlgLogin::Show()
{
	int nSelectBegin, nSelectEnd ;
	if ( CWnd::FromHandle ( ::GetFocus () ) == NULL )
	{
		m_GameInputStr.Process ( nSelectBegin, nSelectEnd ) ;
		s_bKeyReady = false ;
	}
	if ( CWnd::FromHandle ( ::GetFocus () ) != NULL )
	{
		if ( CWnd::FromHandle ( ::GetFocus () )->m_hWnd == m_LoginAccountEdt.m_hWnd )
		{
			m_LoginAccountEdt.GetSel ( nSelectBegin, nSelectEnd ) ;
			if ( m_GameInputStr.Process ( nSelectBegin, nSelectEnd ) )
			{
				char strText[32] ;
				strcpy ( strText, m_GameInputStr.GetStr () ) ;
				m_LoginAccountEdt.SetWindowText ( strText ) ;
				m_LoginAccountEdt.SetSel ( nSelectBegin, nSelectEnd ) ;
			}
			if ( m_GameInputStr.m_objGameInput.TestKey ( GI_ENTER ) && s_bKeyReady )
			{
				CDlgLogin::OnServerBtnOk () ;
				return ;
			}
			if ( m_GameInputStr.m_objGameInput.TestKey ( GI_TABLE ) && s_bKeyReady )
				m_LoginPasswordEdt.SetFocus () ;
			else if ( m_GameInputStr.m_objGameInput.TestKey ( GI_ESCAPE ) && s_bKeyReady )
				CDlgLogin::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_EXIT ) ;
		}
		else if ( CWnd::FromHandle ( ::GetFocus () )->m_hWnd == m_LoginPasswordEdt.m_hWnd )
		{
			m_LoginPasswordEdt.GetSel ( nSelectBegin, nSelectEnd ) ;
			if ( m_GameInputStr.Process ( nSelectBegin, nSelectEnd ) )
			{
				char strText[32] ;
				strcpy ( strText, m_GameInputStr.GetStr () ) ;
				m_LoginPasswordEdt.SetWindowText ( strText ) ;
				m_LoginPasswordEdt.SetSel ( nSelectBegin, nSelectEnd ) ;
			}
			if ( m_GameInputStr.m_objGameInput.TestKey ( GI_ENTER ) && s_bKeyReady )
			{
				CDlgLogin::OnLoginBtnOk () ;
				return ;
			}
			if ( m_GameInputStr.m_objGameInput.TestKey ( GI_TABLE ) && s_bKeyReady )
				m_LoginAccountEdt.SetFocus () ;
			else if ( m_GameInputStr.m_objGameInput.TestKey ( GI_ESCAPE ) && s_bKeyReady )
				CDlgLogin::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_EXIT ) ;
		}
		else
			m_GameInputStr.Process ( nSelectBegin, nSelectEnd ) ;
		s_bKeyReady = true ;
	}

	if ( m_bShow )
	{
		CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
												      "Dialog1",
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni == NULL )
			return ;

		if ( s_nBkPos <= 0 )
			s_nBkPos = 1024 ;
		int nPos = s_nBkPos ;
		int nRow, nCol ;
		for ( nRow = 0; nRow < 3; nRow++ )
			for ( nCol = 0; nCol < 4; nCol++ )
				ShowAni->Show ( 0x0E + nRow * 4 + nCol, nPos + nCol * 0x100, nRow * 0x100 ) ;
		for ( nRow = 0; nRow < 3; nRow++ )
			for ( nCol = 0; nCol < 4; nCol++ )
				ShowAni->Show ( 0x0E + nRow * 4 + nCol, nPos - 0x400 + nCol * 0x100, nRow * 0x100 ) ;
		s_nBkPos = (int)( nPos - 1.0f ) ;

		CMySize sizeScr = { _SCR_WIDTH, _SCR_HEIGHT } ;
		CMyBitmap::GameCameraBuild ( sizeScr ) ;
		CMyBitmap::GameCameraSet ( (float)( _SCR_WIDTH / 2 ), (float)( _SCR_HEIGHT / 2 ) ) ;
		DWORD dwFrameAmount = m_objRole.SetAction ( 100, true ) ;
		m_objRole.m_nRotateX = 30 ;
		m_objRole.SetLightOffset ( 0, 300.0f, -300.0f, -1000.0f, 0.8f, 0.1f, 0.1f, 0.1f ) ;
		for ( int i = 0; i < 6; i++ )
		{
			LoginWalkerInfo& info = m_infoWalker[i] ;
			if ( info.nTrack == -1 )
			{
				if ( ::RandGet ( 100 ) <= 60 )
					continue ;
				int nTrack ;
				int k ;
				do
				{
					nTrack = ::RandGet ( 6 ) ;
					for ( k = 0; k < 6; k++ )
						if ( m_infoTrack[nTrack].nTrack == m_infoWalker[k].nTrack )
							break ;
				} while ( k != 6 ) ;
				info = m_infoTrack[nTrack] ;
				info.dwBeginTime = ::TimeGet () - ::RandGet ( 121 ) * 33 ;
			}
			if ( (float)info.nEndX > info.fPosX )
			{
				DWORD dwFrame = ( ::TimeGet () - info.dwBeginTime ) / 33 ;
				if ( dwFrame > dwFrameAmount )
				{
					dwFrame = 0 ;
					info.dwBeginTime = ::TimeGet () ;
				}
				m_objRole.SetFrame ( dwFrame ) ;
				m_objRole.SetPos ( (int)info.fPosX, (int)info.fPosY, 0, -30, info.fScale ) ;
				info.fPosX += info.fStepX * 0.5f ;
				info.fPosY = info.fPosY - info.fStepY * 0.5f ;
				m_objRole.Draw ( 0, 0 ) ;
			}
			else
				info.nTrack = -1 ;
		}

		for ( nRow = 0; nRow < 3; nRow++ )
			for ( nCol = 0; nCol < 4; nCol++ )
				ShowAni->Show ( 2 + nRow * 4 + nCol, nCol * 0x100, nRow * 0x100 ) ;

		if ( m_ucMode == 1 )
		{
			ShowAni->Show ( 0, ( _SCR_WIDTH - 384 ) / 2, _SCR_HEIGHT - 380 ) ;
			m_LstGroup.Show ( 0, 0 ) ;
			CMyCheck* pChk[10] = { &m_ChkServer1, &m_ChkServer2, &m_ChkServer3, &m_ChkServer4, &m_ChkServer5,
								   &m_ChkServer6, &m_ChkServer7, &m_ChkServer8, &m_ChkServer9, &m_ChkServer10 } ;
			for ( int n = 0; n < 10; n++ )
				if ( pChk[n]->IsWindowEnabled () )
					pChk[n]->Show ( 0, 0 ) ;
			m_LoginExitBtn.Show ( 0, 0 ) ;
		}
		else if ( m_ucMode == 2 )
		{
			ShowAni->Show ( 1, ( _SCR_WIDTH - 218 ) / 2, _SCR_HEIGHT - 380 ) ;
			m_LoginRecordBtn.Show ( 0, 0 ) ;
			m_BtnLogin.Show ( 0, 0 ) ;
			m_BtnBack.Show ( 0, 0 ) ;
			m_LoginAccountEdt.Show ( 0, 0 ) ;
			m_LoginPasswordEdt.Show ( 0, 0 ) ;
		}
	}

	static DWORD dwFocusTime = ::TimeGet () ;
	if ( ::TimeGet () - dwFocusTime >= 100 && dwFocusTime != 0 )
	{
		if ( ::GetForegroundWindow () == CDlgLogin::GetParent ()->m_hWnd )
		{
			if ( m_LoginAccountEdt.GetWindowTextLength () > 0 )
				m_LoginPasswordEdt.SetFocus () ;
			else
				m_LoginAccountEdt.SetFocus () ;
			dwFocusTime = 0 ;
		}
	}
}

LRESULT CDlgLogin::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_SHOWWINDOW )
	{
		m_bShow = wParam ;
		if ( wParam )
		{
			CDlgLogin::SetMode () ;
			if ( m_ucMode == 2 )
			{
				m_LoginPasswordEdt.SetWindowText ( "" ) ;
				m_LoginAccountEdt.SetWindowText ( "" ) ;
			}
			m_GameInputStr.Init ( AfxGetInstanceHandle (), CDlgLogin::GetParent ()->GetParent ()->m_hWnd, 16 ) ;
			DXPlayMedia ( "Music/Login.mp3", 99999 ) ;
			if ( m_ucMode == 2 )
				m_LoginAccountEdt.SetFocus () ;
			else
				CDlgLogin::LoadServer ( m_nCurGroup ) ;
		}
		else
		{
			m_GameInputStr.Destroy () ;
			DXCloseAllMedia () ;
		}
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
		{
			CDlgLogin::OnLoginBtnOk () ;
			return wParam ;
		}
		else if ( wParam == 2 )
			return 1 ;
	}
	else if ( message == CB_GETITEMDATA )
	{
		m_nCurGroup = lParam + 1 ;
		CDlgLogin::LoadServer ( m_nCurGroup ) ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

void CDlgLogin::OnLoginBtnOk()
{
	m_ucMode = 2 ;
	CDlgLogin::SetMode () ;
	m_LoginAccountEdt.SetFocus () ;
}

void CDlgLogin::OnBtnHelp()
{
	CDlgLogin::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_HELPDLG_SHOW, 0 ) ;
}

void CDlgLogin::OnLoginBtnNew()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
}

void CDlgLogin::OnLoginBtnRecord()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	if ( IDYES == CDlgLogin::MessageBox ( CMyShellApp::StringChange ( g_objGameDataSet.GetStr ( 10015 ) ),
										  g_objGameDataSet.GetStr ( 10016 ), MB_YESNO ) )
	{
		char strText[32] ;
		m_LoginAccountEdt.GetWindowText ( strText, 16 ) ;
		if ( strText[0] )
			WritePrivateProfileString ( "Account", "AccountRecord", strText, g_strSetupIni ) ;
	}
}

void CDlgLogin::OnSetfocusLoginEdtAccount()
{
	char strText[32] = "" ;
	m_LoginAccountEdt.GetWindowText ( strText, 16 ) ;
	m_GameInputStr.SetStr ( strText ) ;
}

void CDlgLogin::OnSetfocusLoginEdtPassword()
{
	char strText[32] = "" ;
	m_LoginPasswordEdt.GetWindowText ( strText, 16 ) ;
	m_GameInputStr.SetStr ( strText ) ;
}

#define LOGIN_SERVER_BUTTON(n)								\
	void CDlgLogin::OnLoginServer##n()						\
	{														\
		if ( m_nCurServer != n )							\
		{													\
			CDlgLogin::ClearServerCheck ( m_nCurServer ) ;	\
			m_nCurServer = n ;								\
		}													\
		m_ChkServer1.SetCheckValue ( n ) ;					\
		CDlgLogin::OnLoginBtnOk () ;						\
	}
LOGIN_SERVER_BUTTON(1)
LOGIN_SERVER_BUTTON(2)
LOGIN_SERVER_BUTTON(3)
LOGIN_SERVER_BUTTON(4)
LOGIN_SERVER_BUTTON(5)
LOGIN_SERVER_BUTTON(6)
LOGIN_SERVER_BUTTON(7)
LOGIN_SERVER_BUTTON(8)
LOGIN_SERVER_BUTTON(9)
LOGIN_SERVER_BUTTON(10)

void CDlgLogin::SetMode()
{
	CMyCheck* pChk[10] = { &m_ChkServer9, &m_ChkServer8, &m_ChkServer7, &m_ChkServer6, &m_ChkServer5,
						   &m_ChkServer4, &m_ChkServer3, &m_ChkServer2, &m_ChkServer10, &m_ChkServer1 } ;
	if ( m_ucMode == 1 )
	{
		m_LoginAccountEdt.EnableWindow ( false ) ;
		m_LoginPasswordEdt.EnableWindow ( false ) ;
		m_LoginRecordBtn.EnableWindow ( false ) ;
		m_BtnLogin.EnableWindow ( false ) ;
		m_BtnBack.EnableWindow ( false ) ;
		m_LoginExitBtn.EnableWindow ( true ) ;
		m_LstGroup.EnableWindow ( true ) ;
		for ( int i = 0; i < 10; i++ )
			pChk[i]->EnableWindow ( true ) ;
		CDlgLogin::LoadServer ( m_nCurGroup ) ;
	}
	else if ( m_ucMode == 2 )
	{
		m_LoginAccountEdt.EnableWindow ( true ) ;
		m_LoginPasswordEdt.EnableWindow ( true ) ;
		m_LoginRecordBtn.EnableWindow ( true ) ;
		m_BtnLogin.EnableWindow ( true ) ;
		m_BtnBack.EnableWindow ( true ) ;
		m_LoginExitBtn.EnableWindow ( false ) ;
		m_LstGroup.EnableWindow ( false ) ;
		for ( int i = 0; i < 10; i++ )
			pChk[i]->EnableWindow ( false ) ;
	}
}

void CDlgLogin::OnServerBtnExit()
{
	m_ucMode = 1 ;
	CDlgLogin::SetMode () ;
}

void CDlgLogin::OnServerBtnOk()
{
	CString strAccount;
	m_LoginAccountEdt.GetWindowText(strAccount);

	if (strAccount.GetLength() <= 0)
	{
		this->MessageBox ( g_objGameDataSet.GetStr ( 10013 ),	g_objGameDataSet.GetStr ( 10017 ), MB_ICONERROR ) ;
		return;
	}

	CString strPsw;
	m_LoginPasswordEdt.GetWindowText(strPsw);

	if (strPsw.GetLength() <= 0)
	{
		this->MessageBox ( g_objGameDataSet.GetStr ( 10014 ),	g_objGameDataSet.GetStr ( 10017 ), MB_ICONERROR ) ;
		return;
	}

	GameLoginServer((LPCTSTR )strAccount, LPCTSTR (strPsw), m_szServerIp[m_nCurServer - 1], m_szServerName[m_nCurServer - 1]);
	strcpy( g_szServerName, m_szServerName[m_nCurServer - 1] );
	DXPlaySound ( "Sound/enter.wav" ) ;
	CDlgLogin::ShowWindow ( SW_HIDE ) ;
}

void CDlgLogin::LoadServer(int nGroup)
{
	if ( nGroup == -1 )
		return ;
	m_ChkServer1.EnableWindow ( false ) ;
	m_ChkServer2.EnableWindow ( false ) ;
	m_ChkServer3.EnableWindow ( false ) ;
	m_ChkServer4.EnableWindow ( false ) ;
	m_ChkServer5.EnableWindow ( false ) ;
	m_ChkServer6.EnableWindow ( false ) ;
	m_ChkServer7.EnableWindow ( false ) ;
	m_ChkServer8.EnableWindow ( false ) ;
	m_ChkServer9.EnableWindow ( false ) ;
	m_ChkServer10.EnableWindow ( false ) ;

	char szGroup[32] ;
	sprintf ( szGroup, "Group%d", nGroup ) ;
	int nAmount = GetPrivateProfileInt ( szGroup, "ServerAmount", 0, ".\\Server.dat" ) ;
	if ( nAmount == 0 )
		return ;
	for ( int i = 1; i <= nAmount; i++ )
	{
		char szKey[32] ;
		char szText[32] ;
		sprintf ( szKey, "Server%d", i ) ;
		GetPrivateProfileString ( szGroup, szKey, "", szText, 32, ".\\Server.dat" ) ;
		if ( strlen ( szText ) )
		{
			CDlgLogin::EnableServerCheck ( i ) ;
			strcpy ( m_szServerName[i - 1], szText ) ;
		}
		sprintf ( szKey, "Ip%d", i ) ;
		GetPrivateProfileString ( szGroup, szKey, "", szText, 32, ".\\Server.dat" ) ;
		if ( strlen ( szText ) )
			strcpy ( m_szServerIp[i - 1], szText ) ;
	}
	m_nCurServer = 1 ;
	m_ChkServer1.SetCheckValue ( 1 ) ;
}

void CDlgLogin::EnableServerCheck(int nServer)
{
	CMyCheck* pChk[10] = { &m_ChkServer1, &m_ChkServer2, &m_ChkServer3, &m_ChkServer4, &m_ChkServer5,
						   &m_ChkServer6, &m_ChkServer7, &m_ChkServer8, &m_ChkServer9, &m_ChkServer10 } ;
	if ( nServer >= 1 && nServer <= 10 )
		pChk[nServer - 1]->EnableWindow ( true ) ;
}

void CDlgLogin::ClearServerCheck(int nServer)
{
	CMyCheck* pChk[10] = { &m_ChkServer1, &m_ChkServer2, &m_ChkServer3, &m_ChkServer4, &m_ChkServer5,
						   &m_ChkServer6, &m_ChkServer7, &m_ChkServer8, &m_ChkServer9, &m_ChkServer10 } ;
	if ( nServer >= 1 && nServer <= 10 )
		pChk[nServer - 1]->SetCheckValue ( 0 ) ;
}

void CDlgLogin::OnLoginBtnExit()
{
	DXPlaySound ( "Sound/delete.wav" ) ;
	CDlgLogin::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_EXIT, 0 ) ;
}
