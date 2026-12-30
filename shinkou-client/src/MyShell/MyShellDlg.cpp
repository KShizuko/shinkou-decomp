#include "stdafx.h"
#include "MyShell.h"
#include "MyShellDlg.h"

#include "basefunc.h"
#include "3dgamemap.h"
#include "role.h"
#include "gameplayerset.h"
#include "hero.h"
#include "gamemsg.h"
#include "GameDataSet.h"
#include "NetMsg.h"
#include "NetCmd.h"
#include "Entrance.h"
#include "Register.h"
#include "Shop.h"
#include "3DRoleData.h"
#include "ND_Bitmap.h"
#include "../C3_CORE_DLL/include/c3_main.h"
#include "../ndsound/NDsound.h"
#include <stdlib.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define	REPLAY_OK_STR		"ANSWER_OK"
#define NEW_ROLE_STR		"NEW_ROLE"

extern HWND	g_hGameWnd;
extern UINT	g_uStatus;

void	GameScreenMsg	(const char* pszMsg);
BOOL	GameInit		(HWND hWnd);
BOOL	m_bAlt = false ;
BOOL	m_bShiftDown = false ;
BOOL	g_bShowMapItemInfo = false ;
DWORD	g_dwLastTime = 0 ;

bool TestDebuger(const char* pszFile)
{
	if (!pszFile)
		return false;

	HFILE hFile = _lopen(pszFile, OF_READ);
	if (HFILE_ERROR == hFile)
		return false;


	_lclose(hFile);
	return true;
}

void GameShow ()
{
	CMyPos posAlign = g_objHero.GetAlignPos () ;
	g_objPlayerSet.Process ( posAlign.x, posAlign.y ) ;
	TimeGet () ;
	g_objGameMap.Process ( NULL ) ;
	TimeGet () ;

	int nHeroX, nHeroY ;
	g_objHero.GetWorldPos ( nHeroX, nHeroY ) ;
	CMyPos posView ;
	posView.x = nHeroX - _SCR_WIDTH / 2 ;
	posView.y = nHeroY - _SCR_HEIGHT / 2 ;

	BYTE btState[256] ;
	GetKeyboardState ( btState ) ;
	BOOL bAlt = ( btState[VK_MENU] & 0x80 ) == 0x80 ;
	g_objGameMap.SetViewPos ( posView, bAlt && m_bAlt, true ) ;

	MouseProcess () ;
	TimeGet () ;
	if ( ( btState[VK_SHIFT] & 0x80 ) == 0x80 )
		g_objGameMap.Show ( true, true ) ;
	else
		g_objGameMap.Show ( g_bShowMapItemInfo, m_bShiftDown ) ;
	g_objPlayerSet.ShowX () ;
	g_objHero.ShowXp () ;
	TimeGet () ;

	g_objGameDataSet.Process () ;
	g_objHero.GetWorldPos ( nHeroX, nHeroY ) ;
	::DXProcessSound ( nHeroX, nHeroY ) ;
	g_objNetwork.ProcessNetMsg () ;
}

BOOL BeginShow ()
{
	if ( IfDeviceLost () == 2 )
		ResetDevice () ;
	CMyBitmap::Begin3D () ;
	CMyBitmap::ClearBuffer ( true, false, 0xff000000 ) ;
	return true ;
}

void EndShow ()
{
	CMyBitmap::End3D ();
	CMyBitmap::Flip ();
}

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

	enum { IDD = IDD_ABOUTBOX };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
END_MESSAGE_MAP()

CMyShellDlg::CMyShellDlg(CWnd* pParent )
	: CDialog(CMyShellDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);

	m_hReserved = NULL ;
	m_uCmd = CMD_NORMAL ;
	m_hCursorHand	= ::LoadCursorFromFile ( "Data/Cursor/Hand.ani" ) ;
	m_hCursorPk		= ::LoadCursorFromFile ( "Data/Cursor/Pk.ani" ) ;
	m_hCursorFriend	= ::LoadCursorFromFile ( "Data/Cursor/Friend.ani" ) ;
	m_hCursorPoint	= ::LoadCursorFromFile ( "Data/Cursor/Point.ani" ) ;
	m_hCursorNpc	= ::LoadCursorFromFile ( "Data/Cursor/Npc.ani" ) ;

	m_bLogin = false ;
	m_uMsgDlgType = 0 ;
	m_bIconFix = false ;
	m_nScreenMode = 0 ;
	m_MagicID = 0 ;
	m_DisMagicID = 0 ;
	m_XpID = 0 ;
	m_uCurSkill = 0 ;
	m_bDlgMove = false ;
	m_bWait = false ;
	m_bExpShow = false ;
	m_bExit = false ;
	m_bLbuttonDown = false ;
	m_bLbuttonHold = false ;
	m_dwLastBtnDTime = 0 ;
	m_bInitSuc = false ;
	m_bHeadClosed = false ;
	m_dwMapWasHidden = 0 ;
	m_dwItemUsed = 0 ;
	m_dwRequestTime = 0 ;
	m_dwUplevTime = 0 ;
	m_dwScale = 256 ;
	m_bSysMsg = true ;
	m_nRequestKind = -1 ;
}
void CMyShellDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SHELL_IMG_WARN, m_ImgWarn);
	DDX_Control(pDX, IDC_SHELL_IMG_UPLEV, m_ImgUplev);
	DDX_Control(pDX, IDC_SHELL_IMG_REQUEST, m_ImgRequest);
	DDX_Control(pDX, IDC_SHELL_IMG_HELP, m_ImgHelp);
	DDX_Control(pDX, IDC_BTN_SYSHIDE, m_BtnSysHide);
	DDX_Control(pDX, IDC_BTN_MSGHIDE, m_BtnMsgHide);
	DDX_Control(pDX, IDC_STCBG, m_stcBg);
}

BEGIN_MESSAGE_MAP(CMyShellDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_CTLCOLOR()
	ON_WM_SETCURSOR()
	ON_MESSAGE(WM_MY_MESSAGE, OnMyMessage)
	ON_WM_MOUSEMOVE()
	ON_WM_KEYDOWN()
	ON_WM_RBUTTONDOWN()
	ON_WM_MOVE()
	ON_WM_MOUSEWHEEL()
	ON_BN_CLICKED(IDC_BTN_MSGHIDE, OnBtnMsghide)
	ON_WM_RBUTTONUP()
	ON_BN_CLICKED(IDC_BTN_SYSHIDE, OnBtnSyshide)
	ON_BN_CLICKED(IDC_SHELL_IMG_REQUEST, OnImgRequest)
	ON_BN_CLICKED(IDC_SHELL_IMG_UPLEV, OnImgUplev)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_SHELL_IMG_WARN, OnImgWarn)
END_MESSAGE_MAP()

BOOL CMyShellDlg::OnInitDialog()
{
	EnumDisplaySettings( NULL,
						 ENUM_CURRENT_SETTINGS,
						 &m_OldDeviceMode ) ;
	if ( m_OldDeviceMode.dmBitsPerPel != 16 && m_OldDeviceMode.dmBitsPerPel != 32 )
	{
		AfxMessageBox ( "系统颜色不为16或32位色，请修改后再进入游戏！" ) ;
		EndDialog ( 0 ) ;
		PostQuitMessage ( 18 ) ;
		return false ;
	}
	if ( m_OldDeviceMode.dmPelsWidth < 1024 || m_OldDeviceMode.dmPelsHeight < 768 )
	{
		if ( CMyShellDlg::MessageBox ( "系统分辨率小于游戏分辨率\n选择“是”自动修改系统分辨率\n选择“否”退出游戏", "警告", MB_YESNO ) != IDYES )
		{
			EndDialog ( 0 ) ;
			PostQuitMessage ( 18 ) ;
			return false ;
		}
		m_OldDeviceMode.dmPelsWidth = 1024 ;
		m_OldDeviceMode.dmPelsHeight = 768 ;
		ChangeDisplaySettings ( &m_OldDeviceMode, 0 ) ;
	}

	CDlgLogo dlglogo ;
	dlglogo.Create ( IDD_DIALOG_LOGO, this ) ;
	dlglogo.ShowWindow ( SW_SHOW ) ;

	CDialog::OnInitDialog();

	SetIcon(m_hIcon, TRUE);
	SetIcon(m_hIcon, FALSE);

	m_nScreenMode = GetPrivateProfileInt ( "ScreenMode", "ScreenModeRecord", -1, g_strSetupIni ) ;

	if ( m_nScreenMode == 1 )
	{
		CMyShellDlg::SetScreenMode ( 1 ) ;
	}
	else if ( m_nScreenMode == 2 )
	{
		_SCR_WIDTH = 1024 ;
		_SCR_HEIGHT = 768 ;
		m_nScreenMode = 2 ;
		CMyShellDlg::SetScreenMode ( 2 ) ;
	}
	else if ( m_nScreenMode == 3 )
	{
		_SCR_WIDTH = 1024 ;
		_SCR_HEIGHT = 768 ;
		m_nScreenMode = 3 ;
		CMyShellDlg::SetScreenMode ( 3 ) ;
	}
	else
	{
		m_nScreenMode = 0 ;
		CMyShellDlg::SetScreenMode ( 0 ) ;
	}

	g_objGameDataSet.Init () ;
	g_obj3DRoleData.Init();

	this->MoveWindow(0, 0, _SCR_WIDTH, _SCR_HEIGHT);
	m_stcBg.MoveWindow(0, 0, _SCR_WIDTH, _SCR_HEIGHT);
	CMyShellDlg::GetParent()->SetWindowText ( g_objGameDataSet.GetStr ( 10032 ) ) ;

	if ( ! GameInit ( m_stcBg.m_hWnd) )
	{
		EndDialog(0) ;
		return false;
	}

	g_hGameWnd = this->GetSafeHwnd () ;

#ifndef _SOUND_DISABLE
	if ( 0 != DXSoundinit ( this->GetSafeHwnd ( ) ) )
	{
		this->MessageBox ( g_objGameDataSet.GetStr ( 10048 ), "Error", MB_OK|MB_ICONERROR ) ;
	}
#endif

	m_BtnMsgHide.MoveWindow ( 256, _SCR_HEIGHT - 58, 54, 20 ) ;
	m_BtnMsgHide.EnableWindow ( true ) ;
	m_BtnMsgHide.Init ( 0, 0, "Button5511" ) ;
	m_BtnSysHide.MoveWindow ( 202, _SCR_HEIGHT - 58, 54, 20 ) ;
	m_BtnSysHide.EnableWindow ( true ) ;
	m_BtnSysHide.Init ( 0, 0, "Button5512" ) ;
	m_ImgRequest.MoveWindow ( 0, 96, 32, 32 ) ;
	m_ImgRequest.Init ( 0, 0, "ImageRequest" ) ;
	m_ImgRequest.EnableWindow ( false ) ;
	m_ImgWarn.MoveWindow ( 32, 96, 32, 32 ) ;
	m_ImgWarn.Init ( 0, 0, "ImageWarn" ) ;
	m_ImgWarn.EnableWindow ( false ) ;
	m_ImgUplev.MoveWindow ( 64, 96, 32, 32 ) ;
	m_ImgUplev.Init ( 0, 0, "ImageUplev" ) ;
	m_ImgUplev.EnableWindow ( false ) ;
	m_ImgHelp.MoveWindow ( 96, 96, 32, 32 ) ;
	m_ImgHelp.Init ( 0, 0, "ImageHelp" ) ;
	m_ImgHelp.EnableWindow ( false ) ;

	m_DlgLog.Create ( IDD_DIALOG_LOG, this ) ;

	m_DlgTitleBar.Create ( IDD_DIALOG_TITLEBAR, this ) ;
	m_DlgTitleBar.m_pParentWnd = this ;
	int nMode = GetPrivateProfileInt ( "Interface", "InterfaceRecord", -1, g_strSetupIni ) ;
	if ( nMode != -1 )
	{
		if ( nMode != 0 )
			sprintf ( g_strControlAni, "ani/Control%d.Ani", nMode + 1 ) ;
		else
			strcpy ( g_strControlAni, "ani/Control.Ani" ) ;
		m_DlgTitleBar.ResetBk ( nMode ) ;
		m_DlgLog.ResetBk ( nMode ) ;
	}
	else
	{
		m_DlgTitleBar.ResetBk ( 0 ) ;
		m_DlgLog.ResetBk ( 0 ) ;
	}

	m_DlgConfirm.Create ( IDD_DIALOG_CONFIRM, this ) ;
	CRect rect ;
	m_DlgConfirm.GetWindowRect ( rect ) ;
	m_DlgConfirm.MoveWindow ( ( _SCR_WIDTH - 110 ) / 2,
							  ( _SCR_HEIGHT - 94 ) / 2,
							  110,
							  94 ) ;
	m_DlgConfirm.ShowWindow ( SW_SHOW ) ;
	m_DlgConfirm.EnableWindow ( false ) ;

	m_DlgRoleCreate.Create ( IDD_DIALOG_ROLECREATE, this ) ;

	m_DlgLogin.Create ( IDD_DIALOG_LOGIN, this ) ;
	m_DlgLogin.MoveWindow ( 0, 0, _SCR_WIDTH, _SCR_HEIGHT ) ;
	m_DlgLogin.ShowWindow ( SW_SHOW ) ;

	HFONT font;
	font = ::CreateFont ( 12,
						  0,
						  0,
						  0,
						  0,
						  0,
						  0,
						  0,
						  GB2312_CHARSET,
						  OUT_DEFAULT_PRECIS,
						  CLIP_DEFAULT_PRECIS,
						  ANTIALIASED_QUALITY,
						  VARIABLE_PITCH,
						  g_objGameDataSet.GetStr ( 10049 ) ) ;

	m_pGameFont = CFont::FromHandle ( font ) ;

	m_DlgLogin.m_LoginAccountEdt.SetFont ( m_pGameFont ) ;
	m_DlgLogin.m_LoginPasswordEdt.SetFont ( m_pGameFont ) ;
	m_DlgRoleCreate.m_RoleCreateNameEdt.SetFont ( m_pGameFont ) ;

	if ( strcmp ( g_objGameDataSet.GetStr ( 10657 ), "English" ) == 0 )
	{
		m_DlgLogin.m_LoginAccountEdt.EnableChinese ( false ) ;
		m_DlgLogin.m_LoginPasswordEdt.EnableChinese ( false ) ;
		m_DlgRoleCreate.m_RoleCreateNameEdt.EnableChinese ( false ) ;
		CRect rectCreate ;
		m_DlgRoleCreate.GetWindowRect ( rectCreate ) ;
		m_DlgRoleCreate.m_StaStrength.MoveWindow ( 850, 265, 10, 10 ) ;
		m_DlgRoleCreate.m_StaStrength.Init ( rectCreate.left, rectCreate.top ) ;
		m_DlgRoleCreate.m_StaEndurance.MoveWindow ( 850, 295, 10, 10 ) ;
		m_DlgRoleCreate.m_StaEndurance.Init ( rectCreate.left, rectCreate.top ) ;
		m_DlgRoleCreate.m_StaAgility.MoveWindow ( 850, 325, 10, 10 ) ;
		m_DlgRoleCreate.m_StaAgility.Init ( rectCreate.left, rectCreate.top ) ;
		m_DlgRoleCreate.m_StaSpirit.MoveWindow ( 850, 355, 10, 10 ) ;
		m_DlgRoleCreate.m_StaSpirit.Init ( rectCreate.left, rectCreate.top ) ;
	}

	if (TestDebuger("\\\\.\\SICE")
			|| TestDebuger("\\\\.\\SIWDEBUG")
			|| TestDebuger("\\\\.\\NTICE")
			|| TestDebuger("\\\\.\\SIWVID"))
	{
		EndDialog(0);
		return false;
	}

	if (IsDebuggerPresent())
	{
		EndDialog(0) ;
		return false;
	}

	dlglogo.ShowWindow ( SW_HIDE ) ;
	CMyShellDlg::GetParent()->CenterWindow() ;

	CMyShellDlg::GetParent()->GetWindowRect ( rect ) ;
	m_DlgTitleBar.MoveWindow ( rect.left,
							   rect.top - 20,
							   _SCR_WIDTH,
							   20 ) ;
	m_DlgTitleBar.ShowWindow (SW_SHOW ) ;

	m_bInitSuc = true ;

	return TRUE;
}

void CMyShellDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

void CMyShellDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this);

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

HCURSOR CMyShellDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CMyShellDlg::OnTimer(UINT_PTR nIDEvent)
{
	static DWORD dwTicks = 0;
	dwTicks ++;
	if (IsIconic())
	{
		if (dwTicks%5 != 0)
			return;
	}
	else
	{
		if (this != CWnd::GetActiveWindow()
				&& dwTicks%2 == 0)
			return;
	}

	static volatile bool bInLoop = false;
	if (!bInLoop)
	{
		bInLoop = true;

		if (nIDEvent == 1)
		{
			if ( m_bDlgMove )
				CMyShellDlg::MoveDlg( ) ;

			switch ( g_uStatus )
			{
			case ( _STATUS_NONE ):
				{
					if (!BeginShow())
						break;

					if ( m_DlgLogin.m_bShow )
						m_DlgLogin.Show () ;


					if ( m_DlgRoleCreate.m_bShow )
						m_DlgRoleCreate.Show() ;

					if ( m_DlgConfirm.m_bShow )
						m_DlgConfirm.Show () ;

					EndShow ( ) ;
				}
				break ;

			case ( _STATUS_EXIT ):
				{
					const char* pszMsg	=g_objEntrance.GetLastMsg();
					if (pszMsg)
					{
						const char* pszText = NULL ;
						if ( strstr ( pszMsg, "服务器未启动" ) )
							pszText = g_objGameDataSet.GetStr ( 10664 ) ;
						else if ( strstr ( pszMsg, "帐号名或口令错" ) )
							pszText = g_objGameDataSet.GetStr ( 10665 ) ;
						else if ( strstr ( pszMsg, "请稍后重新登录" ) )
							pszText = g_objGameDataSet.GetStr ( 10666 ) ;
						if ( pszText != NULL )
							::MessageBox(NULL, pszText, g_objGameDataSet.GetStr ( 10050 ), MB_OK|MB_ICONERROR);
						g_uStatus	=_STATUS_NONE;
						g_objGameMsg.ClearMsg ( true ) ;
						g_objGameMsg.DestroyLeaveWord () ;
						if ( m_DlgMain.m_DlgMagic.m_bShow )
							m_DlgMain.m_DlgMagic.ShowWindow ( SW_HIDE ) ;
						m_DlgMain.m_MagicImg.RemoveImage () ;
						m_MagicID = 0 ;
						m_DlgLogin.ShowWindow ( SW_SHOW ) ;
					}
				}
				break ;
			case ( _STATUS_ACCOUNT ):
				{
					GameScreenMsg(g_objGameDataSet.GetStr ( 10051 ) ) ;
					g_objNetwork.ProcessNetMsg();
				}
				break;
			case ( _STATUS_LOGIN ):
				{
					char szMsg[128];
					sprintf(szMsg, g_objGameDataSet.GetStr ( 10052 ), g_szServerName);
 					GameScreenMsg(szMsg);

					g_objNetwork.ProcessNetMsg();

					if ( m_DlgConfirm.m_bShow )
					{
						BeginShow () ;
						m_DlgConfirm.Show () ;
						EndShow ( ) ;
					}

					const char* pszMsg	=g_objEntrance.GetLastMsg();
					if (pszMsg)
					{
						if (0 == stricmp(REPLAY_OK_STR, pszMsg ) )
						{
							CMyShellDlg::StartGame () ;
						}
						else if (0 == stricmp(NEW_ROLE_STR, pszMsg ) )
						{
							g_uStatus = _STATUS_NONE ;
							WPARAM wParam = ON_LOGIN_NEW ;
							this->PostMessage ( WM_MY_MESSAGE, wParam ) ;
						}
						else
						{
							::MessageBox(NULL, pszMsg, "Error", MB_OK|MB_ICONERROR);

							g_uStatus = _STATUS_NONE ;
							m_DlgLogin.ShowWindow ( SW_SHOW ) ;
						}
					}
				}
				break ;

			case ( _STATUS_REGISTER ):
				{
					if ( m_bWait && TimeGet () - g_dwLastTime >= 7000 )
						GameScreenMsg(g_objGameDataSet.GetStr ( 10055 ) ) ;
					else
						GameScreenMsg(g_objGameDataSet.GetStr ( 10054 ) ) ;
					g_objNetwork.ProcessNetMsg () ;

					const char* pszMsg	=g_objRegister.GetLastMsg();
					if ( pszMsg )
					{
						if ( 0 != stricmp(REPLAY_OK_STR, pszMsg ) )
						{
							g_uStatus = _STATUS_NONE ;
							::MessageBox(NULL, pszMsg, "Error", MB_OK|MB_ICONERROR);
							CMyShellDlg::CreateRole ( 0 ) ;
						}
						else
						{
							m_bWait = true ;
							g_dwLastTime = TimeGet() ;
						}
					}
					if ( !m_bWait )
						break ;
					if ( TimeGet () - g_dwLastTime < 10000 )
						break ;
					g_uStatus = _STATUS_NONE ;
					m_DlgLogin.ShowWindow ( SW_SHOW ) ;
					m_bWait = false ;
				}
				break ;
			case ( _STATUS_WAITING ):
				{
					GameScreenMsg(g_objGameDataSet.GetStr ( 10057 ) ) ;
					g_objNetwork.ProcessNetMsg();
				}
				break;

			case ( _STATUS_NORMAL ):
				{
					if (!BeginShow())
						break;

					GameShow() ;

					m_DlgMain.Show();

					if ( m_bLbuttonDown || m_bLbuttonHold )
						CMyShellDlg::ProcessMouseHold () ;

					if ( m_bAutoMagicAtk )
					{
						CPlayer* pPlayer = g_objPlayerSet.GetFocusPlayer ( 0 ) ;
						if ( pPlayer != NULL && m_AutoTargetID == pPlayer->GetID () && !pPlayer->IsDead () )
						{
							if ( !g_objHero.IsMagicAttackBusy () )
								g_objHero.MagicAttack ( m_AutoMagicID, m_AutoTargetID, false ) ;
						}
						else
						{
							m_bAutoMagicAtk = false ;
						}
					}

					if ( m_BtnMsgHide.IsWindowEnabled () )
					{
						if ( !m_DlgMain.m_DlgMsg.m_bShow && g_objGameMsg.GetMsgToHero () )
						{
							static DWORD s_dwFlashBegin = TimeGet () ;
							if ( s_dwFlashBegin == 0 )
								s_dwFlashBegin = TimeGet () ;
							if ( ( ( TimeGet () - s_dwFlashBegin ) / 500 & 1 ) == 1 )
								m_BtnMsgHide.SetCurFrame ( 1 ) ;
							else
								m_BtnMsgHide.SetCurFrame ( 0 ) ;
						}
						m_BtnMsgHide.Show ( 0, 0 ) ;
					}

					if ( m_DlgConfirm.m_bShow )
						m_DlgConfirm.Show () ;

					if ( m_DlgTask.m_bShow )
						m_DlgTask.Show () ;

					m_BtnSysHide.Show ( 0, 0 ) ;

					if ( m_bSysMsg )
					{
						CAni* pAni = g_objGameDataSet.GetDataAni ( g_strControlAni, "Dialog59", EXIGENCE_IMMEDIATE ) ;
						if ( pAni != NULL )
						{
							pAni->Show ( 0, 0, _SCR_HEIGHT - 132 ) ;
							g_objGameMsg.Show ( false, true ) ;
						}
					}

					CMyShellDlg::ShowNoticeImg () ;

					if ( g_bPickUp )
					{
						CMyBitmap::ClearBuffer ( true, false, 0 ) ;
						CMyShellDlg::ShowPickUpIcon () ;
					}
					else if ( g_bMouseMoveIn )
						CMyShellDlg::ShowMsgDlg () ;

					EndShow ( ) ;
				}
				break ;

			default:
				 break ;
			}
		}

		bInLoop = false;
	}
}

void CMyShellDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	if ( m_bLbuttonHold )
		m_bLbuttonHold = false ;

	if ( strlen( g_objGameMsg.GetCaptureName () ) > 0 )
	{
		m_DlgMain.m_DlgTalk.m_TalkNameEdt.SetWindowText ( g_objGameMsg.GetCaptureName () ) ;
		return ;
	}

	if (g_objHero.IsDead() && !g_objHero.TestStatus(USERSTATUS_GHOST))
		return;

	if (_STATUS_WAITING == g_uStatus)
		return;

	CMyShellDlg::SetFocus () ;
	MouseSet(point.x, point.y, 1);

	if(g_objHero.TestStatus(USERSTATUS_GHOST))
	{
		int nPosX, nPosY;
		g_objGameMap.Mouse2Cell(point.x, point.y, nPosX, nPosY);
		g_objHero.Walk(nPosX, nPosY);
		m_bLbuttonDown = true ;
		return;
	}

	CPlayer* pTarget = g_objPlayerSet.GetFocusPlayer(PLAYER_MONSTERPRI);
	if ( pTarget && pTarget->IsDeadSpecialMonster () )
	{
		CMyPos posFocus ;
		if ( g_objGameMap.Get3DFocusMapItem ( posFocus ) == ID_NONE )
		{
			g_objHero.CutMeat ( pTarget, true ) ;
			CDialog::OnLButtonDown(nFlags, point);
			return ;
		}
	}

	if (pTarget && !pTarget->TestStatus(USERSTATUS_DIE) && (pTarget->GetRoleType() == _ROLE_MONSTER || pTarget->GetRoleType() == _ROLE_PLAYER || pTarget->GetRoleType() == _ROLE_HERO))
	{
		int nTargetX, nTargetY;
		pTarget->GetPos(nTargetX, nTargetY);

		BYTE btState[256] ;
		GetKeyboardState ( btState ) ;

		switch(m_uCmd)
		{
		case CMD_NORMAL:
		case CMD_ATK:
			if (nFlags&MK_CONTROL)
			{
				g_objHero.LockAttack (pTarget, true);
			}
			else if ( ( btState[VK_MENU] & 0x80 ) && !pTarget->IsNpc () )
			{
				m_DlgMain.m_DlgTalk.SetTalkTarget ( pTarget ) ;
				g_objHero.Direction ( nTargetX, nTargetY ) ;
			}
			else if ( g_objHero.GetEnemy ( pTarget->GetID () ) )
			{
				g_objHero.LockAttack (pTarget) ;
				return ;
			}
			else if ( g_objHero.GetPkMode () == PKMODE_MONSTERONLY && !pTarget->IsNpc () )
			{
				OBJID idItem = ID_NONE;
				CMyPos ItemPos;
				if ( !g_bPickUp && (idItem = g_objGameMap.Get3DFocusMapItem (ItemPos)) != ID_NONE )
				{
					CMyShellDlg::PickMapItem ( idItem, ItemPos.x, ItemPos.y ) ;
					return ;
				}
			}
			else
				g_objHero.LockAttack (pTarget) ;
			break;
		case CMD_TRADE:
			if ( !pTarget->IsNpc () )
				g_objHero.ApplyTrade ( pTarget ) ;
			break ;
		case CMD_TEMJOIN:
			if ( !pTarget->IsNpc () )
				g_objHero.TeamApplyJion ( pTarget->GetID () ) ;
			break ;
		case CMD_TEMINVITE:
			if ( !pTarget->IsNpc () )
				g_objHero.TeamInvite ( pTarget->GetID () ) ;
			break ;
		case CMD_FACJOIN:
			if ( !pTarget->IsNpc () && pTarget->GetSyndicateRank () == RANK_LEADER )
				g_objHero.SyndicateApplyJoin ( pTarget->GetID () ) ;
			break ;
		case CMD_FACINVITE:
			g_objHero.SyndicateApplyInvite ( pTarget->GetID () ) ;
			break ;
		case CMD_MPCCOURT:
			g_objHero.Court(pTarget);
			break;
		case CMD_DIVORCE:
			g_objHero.Divorce(pTarget);
			break;
		case CMD_FRDMAKE:
			g_objHero.MakeFriend(pTarget->GetID());
			break;
		case CMD_FRDBREAK:
			g_objHero.BreakOffFriend(pTarget->GetID());
			break;
		case CMD_NPCEQUIP:
			g_objHero.m_objPlayerDummy.LockDummy ( pTarget->GetID () ) ;
			m_DlgMain.m_StandChk.SetCheckValue ( 0 ) ;
			m_DlgMain.m_DlgNpcEquip.SetNpcInfo () ;
			break ;
		case CMD_ESCORT:
			m_DlgConfirm.SetConfirmDlg ( 37, pTarget->GetName (), pTarget->GetID () ) ;
			break ;
		case CMD_ADDALLY:
			if ( pTarget->GetSyndicateRank () == RANK_LEADER )
				CNetCmd::SynAlly ( pTarget->GetSyndicate () ) ;
			else
				g_objGameMsg.AddMsg ( ( char* ) g_objGameDataSet.GetStr ( 10599 ) ) ;
			break ;
		case CMD_TEACHERREQ:
			g_objHero.TeacherApply ( pTarget->GetID () ) ;
			break ;
		}

		m_uCmd	=CMD_NORMAL;
	}
	else
	{
		if ( m_uCmd == CMD_LAY )
		{
			g_objHero.FixMousePlayer () ;
			m_uCmd = CMD_NORMAL ;
			return ;
		}

		int nPosX, nPosY;
		g_objGameMap.Mouse2Cell(point.x, point.y, nPosX, nPosY);

		if ( nFlags&MK_SHIFT )
		{
			g_objHero.Direction ( nPosX, nPosY ) ;
			return ;
		}
		else
		{
			OBJID idItem = ID_NONE;
			CMyPos posItem;

			CPlayer* pPlayer = g_objPlayerSet.GetFocusPlayer();
			if ( g_bPickUp )
			{
				if ( m_PickUpDlgID == DLG_MAIN )
					g_bPickUp = false ;
				else if ( m_PickUpDlgID == DLG_MPCGOODS )
					CMyShellDlg::DropMapItem ( point.x, point.y );
				else if ( m_PickUpDlgID == DLG_EQUIP )
				{
					g_bPickUp = false ;
					m_DlgMain.m_DlgMpcGoods.FlashEquip () ;
				}
				return ;
			}
			else if ( (idItem = g_objGameMap.Get3DFocusMapItem (posItem)) != ID_NONE )
			{
				CMyPos posHero ;
				g_objHero.GetPos ( posHero.x, posHero.y ) ;
				if ( nFlags&MK_CONTROL && !( posHero.x == posItem.x && posHero.y == posItem.y ) )
					g_objHero.Run(nPosX, nPosY);
				else
					CMyShellDlg::PickMapItem ( idItem, posItem.x, posItem.y ) ;
				return ;
			}
			if ( !g_bPickUp && pPlayer)
			{
				if ( CMD_DELNPC == m_uCmd )
				{
					m_uCmd = CMD_NORMAL ;
					g_objHero.DelNpc ( pPlayer->GetID () ) ;
					return ;
				}

				switch(pPlayer->GetRoleType())
				{
				case _ROLE_SHOPKEEPER_NPC:
					if ( !m_DlgMain.m_DlgNpcBuy.m_bShow && !m_DlgMain.m_DlgDepot.m_bShow )
						g_objHero.ActiveNpc(pPlayer->GetID());
					break;
				case _ROLE_TASK_NPC:
					if (!m_DlgTask.m_bShow)
						g_objHero.ActiveNpc(pPlayer->GetID());
					break ;
				case _ROLE_STORAGE_NPC:
				case _ROLE_TRUNCK_NPC:
					if ( !m_DlgMain.m_DlgNpcBuy.m_bShow && !m_DlgMain.m_DlgDepot.m_bShow )
						g_objHero.ActiveNpc(pPlayer->GetID());
					break ;
				case _ROLE_FACE_NPC:
					if ( !m_DlgMain.m_DlgNpcFace.m_bShow )
						m_DlgMain.OpenNpcFace () ;
					break ;
				case _ROLE_FORGE_NPC:
					if ( !m_DlgMain.m_DlgImprove.m_bShow )
						m_DlgMain.OpenImprove () ;
					break  ;
				case _ROLE_EMBED_NPC:
					if ( !m_DlgMain.m_DlgEmbed.m_bShow )
						m_DlgMain.OpenEmbed () ;
					break ;
				case _ROLE_STATUARY_NPC:
					if ( nFlags&MK_CONTROL && g_objHero.GetPkMode() == PKMODE_FREE )
						g_objHero.LockAttack (pPlayer, true);
					else
						g_objGameMsg.AddMsg ( ( char* ) g_objGameDataSet.GetStr ( 10352) ) ;
					break ;
				case _ROLE_SYNFLAG_NPC:
					if ( nFlags&MK_CONTROL )
						g_objHero.LockAttack (pPlayer, true);
					else
					{
						g_objHero.ActiveNpc(pPlayer->GetID());
						g_objGameMsg.AddMsg ( ( char* ) g_objGameDataSet.GetStr ( 10349) ) ;
					}
					break ;
				case _ROLE_BOOTH_NPC:
					{
						if ( pPlayer->GetID() == g_objHero.m_objBoothManager.GetID () )
							m_DlgMain.OpenBooth ( true ) ;
						else
						{
							if ( m_DlgMain.m_DlgTrade.m_bShow || ( m_DlgMain.m_DlgMpcBooth.m_bShow && pPlayer->GetID() == g_objHero.m_objBooth.GetID () ) )
							{
								g_objGameMsg.AddMsg ( ( char* ) g_objGameDataSet.GetStr ( 10398) ) ;
							}
							else
							{
								g_objHero.m_objBooth.Open ( pPlayer->GetID() ) ;
								m_DlgMain.OpenBooth ( false ) ;
							}
						}
					}
					break ;
				case _SYNTRANS_NPC:
					if (!m_DlgTask.m_bShow)
						g_objHero.ActiveNpc(pPlayer->GetID());
					break;
				case _ROLE_BOOTH_FLAG_NPC:
					if ( g_objHero.CanBooth ( pPlayer ) )
						m_DlgConfirm.SetConfirmDlg ( 13, NULL, pPlayer->GetID () ) ;
					break;
				case _ROLE_DICE_NPC:
					if ( !m_DlgMain.m_DlgDice.m_bShow)
					{
						if (pTarget)
							m_DlgConfirm.SetConfirmDlg ( 18, NULL, pTarget->GetID () ) ;
					}
					else
						m_DlgConfirm.SetConfirmDlg ( 19 ) ;
					break ;
				case _ROLE_WEAPONGOAL_NPC:
				case _ROLE_TARGET_NPC:
					g_objHero.LockAttack ( pPlayer, true ) ;
					break ;
				case _ROLE_MAGICGOAL_NPC:
					g_objGameMsg.AddMsg ( ( char* ) g_objGameDataSet.GetStr ( 10354 ) ) ;
					break ;
				case _ROLE_NEIGHBOR_DOOR:
					if (!m_DlgTask.m_bShow)
						g_objHero.ActiveNpc(pPlayer->GetID());
					break ;
				}
				return ;
			}

			if ( !pPlayer && CMD_DELNPC == m_uCmd )
			{
				OBJID tempID = g_objGameMap.GetFocusTerrainNpc () ;
				if ( tempID != ID_NONE )
				{
					m_uCmd = CMD_NORMAL ;
					g_objHero.DelNpc ( tempID ) ;
					return ;
				}

			}

			if ( m_DlgMain.m_RunChk.GetCheckValue () )
				g_objHero.Run ( nPosX, nPosY ) ;
			else
				g_objHero.Walk(nPosX, nPosY);
			m_bLbuttonDown = true ;
		}
	}

	CDialog::OnLButtonDown(nFlags, point);
}

HBRUSH CMyShellDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return ( HBRUSH ) g_StockBrush ;
}

BOOL CMyShellDlg::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
	switch ( m_uCmd )
	{
	case CMD_FRDMAKE:
		::SetCursor ( AfxGetApp()->LoadCursor(IDC_CURSOR_FRDADD) ) ;
		return true ;
	case CMD_TEMJOIN:
		::SetCursor ( AfxGetApp()->LoadCursor(IDC_CURSOR_TEAMJOIN) ) ;
		return true ;
	case CMD_TEMINVITE:
		::SetCursor ( AfxGetApp()->LoadCursor(IDC_CURSOR_TEAMINVITE) ) ;
		return true ;
	case CMD_FACJOIN:
		::SetCursor ( AfxGetApp()->LoadCursor(IDC_CURSOR_FACIN) ) ;
		return true ;
	case CMD_TRADE:
		::SetCursor ( AfxGetApp()->LoadCursor(IDC_CURSOR_TRADE) ) ;
		return true ;
	case CMD_MPCCOURT:
		::SetCursor ( AfxGetApp()->LoadCursor(IDC_CURSOR_MARRY) ) ;
		return true ;
	case CMD_DELNPC:
		::SetCursor ( AfxGetApp()->LoadCursor(IDC_CURSOR_DELNPC) ) ;
		return true ;
	case CMD_NPCEQUIP:
		::SetCursor ( AfxGetApp()->LoadCursor(IDC_CURSOR_NPCEQUIP ) ) ;
		return true ;
	default:
		break ;
	}

	if ( g_bPickUp )
	{
		::SetCursor ( NULL ) ;
		return true ;
	}
	if ( m_bIconFix )
		::SetCursor ( AfxGetApp()->LoadCursor(IDC_CURSOR_FIX) ) ;
	else if ( m_bLbuttonHold )
		::SetCursor ( m_hCursorPoint ) ;
	else
		::SetCursor ( AfxGetApp()->LoadCursor(IDC_CURSOR_POINT) ) ;
	return true ;
}

LRESULT CMyShellDlg::OnMyMessage ( WPARAM wParam, LPARAM lParam )
{
	switch ( wParam )
	{
	case ON_EXIT:
		if ( !m_bExit )
			CMyShellDlg::OnExit ( lParam == 1 ? 1 : 0 ) ;
		break ;
	case ON_EXIT_LOGIN:
		if ( m_bExit )
			break ;
		if ( m_DlgLogin.m_bShow )
		{
			CMyShellDlg::OnExit ( 1 ) ;
			break ;
		}
		m_bExit = true ;
		DXPlaySound ( "Sound/exit.wav" ) ;
		m_DlgConfirm.SetConfirmDlg ( EXIT_CONFIRM, NULL, 1 ) ;
		break ;
	case ON_MSG_105:
		if ( lParam == 1 )
		{
			DXCloseSound ( "Sound/exit.wav" ) ;
			m_bExit = false ;
			if ( m_bLogin )
			{
				m_DlgMain.WriteRecord();
				m_DlgMain.m_GoodBox.RemoveIcon ( 0, 0, true ) ;
				g_objNetwork.Destroy() ;
				g_objGameMsg.ClearMsg() ;
				g_objGameMsg.DestroyLeaveWord () ;
				g_uStatus	=_STATUS_NONE ;
				if ( m_DlgMain.m_DlgMagic.m_bShow )
					m_DlgMain.m_DlgMagic.ShowWindow ( SW_HIDE ) ;
				m_DlgMain.m_MagicImg.RemoveImage () ;
				m_MagicID = 0 ;
				if ( g_bPickUp )
					g_bPickUp = false ;
				m_DlgMain.m_DlgMpcGoods.OnChkPage1 () ;
				if ( m_DlgRoleCreate.m_bShow )
					m_DlgRoleCreate.ShowWindow ( SW_HIDE ) ;
				m_DlgLogin.ShowWindow ( SW_SHOW ) ;
				break ;
			}
			g_uStatus	=_STATUS_NONE ;
			m_DlgRoleCreate.ShowWindow ( SW_HIDE ) ;
			m_DlgLogin.ShowWindow ( SW_SHOW ) ;
			m_DlgLogin.SetFocus() ;
			break ;
		}
		m_DlgMain.WriteRecord () ;
		CMyShellDlg::RealExit () ;
		break ;
	case ON_MSG_106:
		m_bExit = false ;
		if ( m_bLogin )
			break ;
		if ( m_DlgLogin.m_bShow && !m_DlgLogin.IsWindowEnabled () )
		{
			m_DlgLogin.EnableWindow ( TRUE ) ;
			break ;
		}
		if ( m_DlgRoleCreate.m_bShow && !m_DlgRoleCreate.IsWindowEnabled () )
			m_DlgRoleCreate.EnableWindow ( TRUE ) ;
		break ;
	case ON_MIN:
		if ( !m_bExit )
		{
			CMyShellDlg::GetParent()->ShowWindow ( SW_SHOWMINIMIZED ) ;
			m_DlgTitleBar.ShowWindow ( SW_HIDE ) ;
		}
		break ;
	case ON_HELPDLG_SHOW:
		CMyShellDlg::ShowHelpDlg ( lParam ) ;
		break ;
	case ON_LOGIN_NEW:
		{
			m_DlgRoleCreate.ShowWindow(SW_SHOW);
			char Acn[16];
			char Pws[16];
			m_DlgLogin.m_LoginAccountEdt.GetWindowText ( Acn, 16) ;
			m_DlgLogin.m_LoginPasswordEdt.GetWindowText ( Pws, 16) ;
			m_DlgRoleCreate.SetAcnAndPsw ( Acn, Pws ) ;
			m_DlgRoleCreate.SetFocus () ;
		}
		break ;
	case ON_ROLECHOOSE_RETURN:
		m_DlgLogin.ShowWindow ( SW_SHOW ) ;
		m_DlgLogin.SetFocus() ;
		break ;
	case ON_ROLECHOOSE_CHOOSE:
		CMyShellDlg::CreateRole ( lParam ) ;
		break ;
	case ON_ROLECREATE_RETURN:
		m_DlgRoleCreate.EnableWindow ( FALSE ) ;
		m_DlgConfirm.SetConfirmDlg ( ROLECREATE_CONFIRM, NULL, 0 ) ;
		break ;
	case ON_MSG_109:
		m_DlgConfirm.SetConfirmDlg ( WARNING_CONFIRM, NULL, lParam ) ;
		break ;
	case ON_MSG_112:
		m_DlgRoleCreate.EnableWindow ( TRUE ) ;
		m_DlgRoleCreate.CreateRole () ;
		break ;
	case ON_MSG_113:
		m_DlgRoleCreate.EnableWindow ( TRUE ) ;
		break ;
	case ON_TALK_CLOSE:
		m_DlgMain.OnShellEnter () ;
		break ;
	case ON_MSGDLG_POINT:
		m_MsgDlgPnt.x = LOWORD ( lParam ) ;
		m_MsgDlgPnt.y = HIWORD ( lParam ) + 42 ;
		break ;
	case ON_MSGDLG_GOODS:
		g_bMouseMoveIn = true ;
		m_uMsgDlgType = ON_MSGDLG_GOODS ;
		m_dwMsgDlgOwner = lParam ;
		break ;
	case ON_MSGDLG_IMAGE:
		g_bMouseMoveIn = true ;
		m_uMsgDlgType = ON_MSGDLG_IMAGE;
		m_dwMsgDlgOwner = lParam ;
		break ;
	case ON_MSGDLG_FACE:
		g_bMouseMoveIn = true ;
		m_uMsgDlgType = ON_MSGDLG_FACE;
		m_dwMsgDlgOwner = lParam ;
		break ;
	case ON_MSGDLG_HIDE:
		g_bMouseMoveIn = false ;
		if ( !m_bExpShow )
			g_objGameMap.SetShowExpFlag ( false ) ;
		break ;
	case ON_MSGDLG_STATIC:
		g_bMouseMoveIn = true ;
		m_uMsgDlgType = ON_MSGDLG_STATIC ;
		m_btStaticID = ( BYTE )lParam ;
		break ;
	case ON_ICON_PICKUP:
		CMyShellDlg::OnIconPickUp ( lParam ) ;
		break ;
	case ON_ICON_DROP:
		CMyShellDlg::OnIconDrop ( lParam ) ;
		break ;
	case ON_ICON_ID:
		m_IconTypeID = lParam ;
		break ;
	case ON_ICON_PNT:
		m_IconMousePnt.x = HIWORD ( lParam ) ;
		m_IconMousePnt.y = LOWORD ( lParam ) ;
		break ;
	case ON_ICON_TRADE:
		CMyShellDlg::OnIconTrade ( lParam ) ;
		break ;
	case ON_ICON_USE:
		if ( !g_bPickUp )
			CMyShellDlg::OnIconUse ( lParam ) ;
		break ;
	case ON_ICON_QUSE:
		CMyShellDlg::OnIconQUse ( lParam ) ;
		break ;
	case ON_ICON_BUY:
		CMyShellDlg::OnIconBuy ( lParam ) ;
		break ;
	case ON_MPCGOODS_CLOSE:
		CMyShellDlg::OnMpcGoodsClose ( ) ;
		break ;
	case ON_MPCGOODS_MONEYDROP:
		m_DlgConfirm.SetConfirmDlg( 5, NULL ) ;
		break ;
	case ON_NPCBUY_CLOSE:
		m_DlgMain.m_uCurMDlgID = -1 ;
		m_bIconFix = false ;
		if ( m_DlgMain.m_DlgMpcGoods.m_bShow )
			m_DlgMain.m_DlgMpcGoods.EnableWindow ( false ) ;
		if ( g_bPickUp && m_PickUpDlgID == DLG_NPCBUY )
		{
			CMyShellDlg::OnIconDrop ( DLG_ALL ) ;
			g_bPickUp = false ;
		}
		m_DlgMain.m_DlgMpcGoods.SetGridContain ();
		break ;
	case ON_NPCBUY_FIX:
		if ( !g_bPickUp )
			m_bIconFix = true ;
		break ;
	case ON_MAIN_TRADE:
		g_objGameMsg.AddMsg ( ( char* )g_objGameDataSet.GetStr ( 10065 ) ) ;
		m_uCmd = CMD_TRADE ;
		break ;
	case ON_TRADE_ACCEPT:
		if ( !m_DlgMain.m_DlgTrade.m_bShow )
			g_objHero.AcceptTrade ( ) ;
		break ;
	case ON_TRADE_CLOSE:
		m_DlgMain.m_uCurLDlgID = -1 ;
		if ( m_DlgMain.m_DlgMpcGoods.m_bShow )
			m_DlgMain.m_DlgMpcGoods.EnableWindow ( false ) ;
		break ;
	case ON_IMPROVE_CLOSE:
		m_DlgMain.m_uCurLDlgID = -1 ;
		break ;
	case ON_EMBED_CLOSE:
		m_DlgMain.m_uCurLDlgID = -1 ;
		if ( m_DlgMain.m_DlgMpcGoods.m_bShow )
		{
			m_DlgMain.m_DlgMpcGoods.EnableWindow ( false ) ;
			m_DlgMain.m_uCurRDlgID = -1 ;
		}
		m_DlgMain.m_DlgMpcGoods.SetGridContain ();
		break ;
	case ON_MAIN_SCREENMOVE:
		m_bAlt = lParam ;
		if ( m_bAlt == 0 )
			g_objGameMap.ResetViewPos () ;
		break ;
	case ON_TALK_DEL:
		m_DlgConfirm.SetConfirmDlg ( 7 ) ;
		break ;
	case ON_TALK_LOG:
		{
			if ( !m_DlgLog.IsWindowVisible () )
			{
				CRect rect, Hrect ;
				CMyShellDlg::GetWindowRect ( rect ) ;
				m_DlgLog.GetWindowRect ( Hrect ) ;
				m_DlgLog.MoveWindow ( rect.left + ( rect.Width () - Hrect.Width () ) / 2,
									   rect.top + ( rect.Height () - Hrect.Height () ) / 2,
									   Hrect.Width (),
									   Hrect.Height () ) ;
				m_DlgLog.ShowWindow ( SW_SHOW ) ;
			}
			else
				m_DlgLog.ShowWindow ( SW_HIDE ) ;
		}
		break ;
	case ON_GROUP_JOIN:
		m_uCmd = CMD_TEMJOIN ;
		break ;
	case ON_GROUP_INVITE:
		m_uCmd = CMD_TEMINVITE ;
		break ;
	case ON_TEAMJOIN_ACCEPT:
		g_objHero.TeamAgreeApply () ;
		break ;
	case ON_TEAMINVITE_ACCEPT:
		g_objHero.TeamAcceptInvite () ;
		break ;
	case ON_FRIENDDEL_ACCEPT:
		m_DlgMain.m_DlgContact.m_DlgFriend.DelSelectFriend () ;
		break ;
	case ON_FRIENDADD_ACCEPT:
		g_objHero.MakeFriend ( lParam ) ;
		break ;
	case ON_TALKDEL_ACCEPT:
		m_DlgMain.m_DlgTalk.DeleteTalkTarget () ;
		break ;
	case ON_FACTIONSUB_ACCEPT:
		if ( lParam )
			g_objHero.SynContribute ( lParam ) ;
		break ;
	case ON_FACTION_KICK:
		m_DlgConfirm.SetConfirmDlg ( 12, m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgMember.m_strCurName ) ;
		break ;
	case ON_FACTION_SUB:
		m_DlgConfirm.SetConfirmDlg ( 9 ) ;
		break ;
	case ON_FACTION_INVITE:
		m_uCmd = CMD_FACINVITE ;
		break ;
	case ON_FACTION_JOIN:
		g_objGameMsg.AddMsg ( ( char* )g_objGameDataSet.GetStr ( 10066 ) ) ;
		m_uCmd = CMD_FACJOIN ;
		break ;
	case ON_FACTION_OUT:
		m_DlgConfirm.SetConfirmDlg ( 8 ) ;
		break ;
	case ON_FACTIONINVITE_ACCEPT:
		g_objHero.SyndicateAcceptInvite () ;
		break ;
	case ON_FACTIONJOIN_ACCEPT:
		g_objHero.SynDicateAcceptJoin () ;
		break ;
	case ON_MONEYDROP_ACCEPT:
		if ( lParam )
		{
			int xPos, yPos ;
			g_objHero.GetScrPos ( xPos, yPos ) ;
			g_objHero.DropMoney ( lParam, xPos, yPos ) ;
			DXPlaySound ( "Sound/Dropmoney.wav" ) ;
		}
		break ;
	case ON_FACTIONOUT_ACCEPT:
		CNetCmd::Syn15 () ;
		break ;
	case ON_ACTION_INI:
		if ( lParam )
		{
			CNetCmd::SynFireMember ( m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgMember.m_strCurName ) ;
			g_objHero.QuerySynMemberList ( 0 ) ;
			m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgMember.m_nCurPage = 0 ;
		}
		strcpy ( m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgMember.m_strCurName, "" ) ;
		break ;
	case ON_FRIEND_ADD:
		g_objGameMsg.AddMsg ( ( char* )g_objGameDataSet.GetStr ( 10345 ) ) ;
		m_uCmd = CMD_FRDMAKE ;
		break ;
	case ON_FRIEND_CHAT:
		{
			char strName[32] ;
			m_DlgMain.m_DlgContact.m_DlgFriend.m_LstFriend.GetText ( lParam, strName ) ;
			m_DlgMain.m_DlgTalk.m_TalkNameEdt.SetWindowText ( strName ) ;
			m_DlgMain.m_DlgTalk.m_TalkDataCob.SetFocus () ;
		}
		break ;
	case ON_FRIEND_LEAVE:
		if ( !m_DlgMain.m_DlgMsgSend.m_bShow && lParam != NULL )
		{
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.m_uCurMDlgID = DLG_MSGSEND ;
			m_DlgMain.m_DlgMsgSend.EnableWindow ( true ) ;
			m_DlgMain.m_DlgMsgSend.SetTargetFriend ( ( char* )lParam ) ;
			delete[] ( char* )lParam ;
		}
		break ;
	case ON_FRDSTATE_DEL:
		m_DlgConfirm.SetConfirmDlg( 6, NULL ) ;
		break ;
	case ON_SETUP_MODECHANGE:
		if ( m_nScreenMode != lParam )
		{
			CMyShellDlg::SetScreenMode ( lParam, false ) ;
		}
		break ;
	case ON_MSG_63:
		m_DlgConfirm.SetConfirmDlg ( 0x28 ) ;
		break ;
	case ON_MSG_136:
		m_DlgConfirm.SetConfirmDlg ( 0x29 ) ;
		break ;
	case ON_MSG_137:
		g_objHero.DeleteRole () ;
		break ;
	case ON_MAGIC_CHOOSE:
		{
			if ( m_DlgMain.m_DlgMagic.m_bShow || m_DlgMain.m_DlgKongfu.m_bShow )
			{
				m_DlgMain.m_DlgMagic.ShowWindow ( SW_HIDE ) ;
				m_DlgMain.m_DlgKongfu.ShowWindow ( SW_HIDE ) ;
			}
			m_uCurSkill = 1 ;
			m_MagicID = lParam ;
			char SkillType[32] ;
			sprintf ( SkillType, "MagicSkillType%d", m_MagicID ) ;
			m_DlgMain.m_MagicImg.InsertImage ( SkillType, 0, m_MagicID, true, 0 ) ;
			g_bMouseMoveIn = false ;
		}
		break ;
	case ON_XP_CHOOSE:
		{
			m_XpID = lParam ;
			for ( int i = 0; i < g_objHero.GetXpSkillAmount (); i++ )
			{
				CMagic* pXp = g_objHero.GetXpSkillByIndex ( i ) ;
				if ( pXp && pXp->GetIDType() == m_XpID )
				{
					if ( pXp->TestTarget ( 2 ) )
					{
						g_objHero.MagicAttack( m_XpID, g_objHero.GetID() ) ;
					}
					else
					{
						m_uCurSkill = 2 ;
						char SkillType[32] ;
						sprintf ( SkillType, "XpSkillType%d", m_XpID ) ;
						m_DlgMain.m_MagicImg.InsertImage ( SkillType, 0, m_XpID, true, 0 ) ;
						break ;
					}
				}
			}
		}
		break ;
	case ON_OWNER_MOVE:
		m_bDlgMove = true ;
		CMyShellDlg::GetParent()->GetWindowRect ( m_InitDlgRect ) ;
		break ;
	case ON_OWNER_STOP:
		m_bDlgMove = false ;
		break ;
	case ON_MSGSEND_VIEW:
		m_DlgMain.CloseCurDlg ( 1 ) ;
		m_DlgMain.m_DlgMsgReceive.EnableWindow ( true ) ;
		break ;
	case ON_MSGREC_REVERT:
		m_DlgMain.CloseCurDlg ( 1 ) ;
		m_DlgMain.m_uCurMDlgID = DLG_MSGSEND ;
		if ( lParam != NULL )
		{
			m_DlgMain.m_DlgMsgSend.SetTargetFriend ( ( char* )lParam ) ;
			delete[] ( char* )lParam ;
		}
		m_DlgMain.m_DlgMsgSend.EnableWindow ( true ) ;
		break ;

	case ON_MPCBOOTH_ADDITEM:
		m_DlgConfirm.SetConfirmDlg ( 10 ) ;
		break ;
	case ON_BOOTHOPEN_ACCEPT:
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer ( lParam ) ;
			if ( pPlayer != NULL )
			{
				if(!g_objHero.m_objBoothManager.IsActive())
					g_objHero.LockBooth(pPlayer);
			}
		}
		break ;
	case ON_MPCBOOTHADD_ACCEPT:
		{
			CItem* pItem = g_objHero.GetItemByIndex ( m_DlgMain.m_DlgMpcBooth.m_nCurRealID ) ;
			if ( pItem )
				g_objHero.m_objBoothManager.AddItem ( pItem->GetID (),
													  lParam ) ;
		}
		break ;
	case ON_MPCBOOTH_HAWK:
		if ( !m_DlgMain.m_DlgHawk.m_bShow )
		{
			m_DlgMain.m_DlgHawk.ShowWindow ( SW_SHOW ) ;
		}
		break ;
	case ON_MPCCOURT_ACCEPT:
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer ( lParam ) ;
			if ( pPlayer != NULL )
				g_objHero.Marriage ( pPlayer ) ;
		}
		break ;
	case ON_OTHER_DELNPC:
		m_DlgMain.m_DlgOther.ShowWindow ( SW_HIDE ) ;
		m_uCmd = CMD_DELNPC ;
		break ;
	case ON_MAIN_NPCEQUIP:
		if ( lParam )
			m_uCmd = CMD_NPCEQUIP ;
		else if ( CMD_NPCEQUIP == m_uCmd )
			m_uCmd = CMD_NORMAL ;
		break ;
	case ON_IMPTITEM_ACCEPT:
		{
			CItem* pItem = g_objHero.GetItemByIndex ( m_nImptIndex ) ;
			if ( pItem )
			{
				g_objHero.SellItem ( pItem->GetID () ) ;
			}
		}
		break ;
	case ON_DROPITEM_ACCEPT:
		{
			CItem* pItem = g_objHero.GetItemByIndex ( m_nDropIndex ) ;
			if ( pItem )
			{
				if ( !g_objHero.DropItem ( pItem->GetID (), m_DropPnt.x, m_DropPnt.y ) )
					CMyShellDlg::WindowProc ( WM_MY_MESSAGE, CMD_FLASHITEM, NULL ) ;
			}
		}
		break ;
	case ON_TACKOFF_ACCEPT:
		m_DlgMain.m_DlgEmbed.TackOffGem () ;
		break ;
	case ON_EMBED_TACKOFF:
		m_DlgConfirm.SetConfirmDlg ( 17 ) ;
		break ;
	case ON_SETUP_SHIFT:
		m_bShiftDown = lParam ;
		break ;
	case ON_MSG_90:
		g_bShowMapItemInfo = lParam ;
		break ;
	case ON_MAIN_EXPDOWN:
		m_bExpShow = !m_bExpShow ;
		if ( m_bExpShow )
			g_objGameMap.SetShowExpFlag ( true ) ;
		else
			g_objGameMap.SetShowExpFlag ( false ) ;
		break ;
	case ON_JOINDICE_ACCEPT:
		g_objHero.m_objDiceManager.Open ( lParam ) ;
		break ;
	case ON_OUTDICE_ACCEPT:
		g_objHero.m_objDiceManager.Close () ;
		break ;
	case ON_DICE_LIST:
		m_DlgMain.m_DlgDiceList.ShowWindow ( !m_DlgMain.m_DlgDiceList.m_bShow ) ;
		break ;
	case ON_ENMSTATE_DEL:
		m_DlgConfirm.SetConfirmDlg( 20, NULL ) ;
		break ;
	case ON_ENEMYDEL_ACCEPT:
		m_DlgMain.m_DlgEnemy.m_DlgEnmState.DelEnemy () ;
		break ;
	case ON_FRDSTATE_SHOW:
		if ( m_DlgMain.m_DlgEnemy.m_bShow )
			m_DlgMain.m_DlgEnemy.ShowWindow ( SW_HIDE ) ;
		break ;
	case ON_DICE_HIDE:
		if ( m_DlgMain.m_DlgDiceList.m_bShow )
			m_DlgMain.m_DlgDiceList.ShowWindow ( SW_HIDE ) ;
		break ;
	case ON_INTERFACE_CHANGE:
		m_DlgTitleBar.ResetBk ( lParam ) ;
		m_DlgLog.ResetBk ( lParam ) ;
		break ;
	case ON_INSHELP_SHOW:
		m_DlgMain.CloseCurDlg ( 1 ) ;
		break ;
	case ON_RESOURCE_ACCEPT:
		::ShellExecute(m_hWnd, NULL, g_objGameDataSet.GetStr ( 10367 ), NULL, NULL, SW_SHOW );
		break ;
	case ON_TALKACT_SHOW:
		if ( m_DlgMain.m_DlgPk.m_bShow )
			m_DlgMain.m_DlgPk.ShowWindow ( SW_HIDE ) ;
		break ;
	case ON_LEVWORD_CHAT:
		{
			BulletinTitleInfo* pBulletInfo = g_objHero.m_objBulletin.GetListLine ( lParam ) ;
			if ( pBulletInfo )
			{
				m_DlgMain.m_DlgTalk.m_TalkNameEdt.SetWindowText ( pBulletInfo->szName ) ;
				m_DlgMain.m_DlgTalk.SetTalkMode ( 5002 ) ;
				m_DlgMain.m_DlgTalk.m_TalkDataCob.SetFocus () ;
			}
		}
		break ;
	case ON_EMPTY_MSG:
		m_DlgConfirm.SetConfirmDlg ( 0x17 ) ;
		break ;
	case ON_MSG_110:
		m_DlgConfirm.SetConfirmDlg ( 0x1E ) ;
		break ;
	case ON_MSG_111:
		m_DlgMain.m_DlgMsg.CloseAllChannel () ;
		break ;
	case ON_MSG_114:
		g_objHero.SplitItem ( LOWORD ( lParam ), HIWORD ( lParam ) ) ;
		break ;
	case ON_MSG_115:
		if ( !m_DlgMain.m_DlgQuery.m_bShow )
			m_DlgMain.OnMainQuery () ;
		m_DlgMain.m_DlgQuery.OnChkAttr () ;
		m_DlgMain.m_DlgQuery.m_ChkAttr.SetCheckValue ( 1 ) ;
		break ;
	case ON_RSIDEDLG_OPEN:
		if ( m_DlgMain.m_DlgMipmap.m_bMapHide )
			m_dwMapWasHidden = 1 ;
		else
		{
			m_DlgMain.m_DlgMipmap.m_bMapHide = true ;
			m_dwMapWasHidden = 0 ;
		}
		break ;
	case ON_RSIDEDLG_CLOSE:
		if ( m_dwMapWasHidden == 0 )
			m_DlgMain.m_DlgMipmap.m_bMapHide = false ;
		if ( m_DlgMain.m_HeadChk.GetCheckValue () )
			m_DlgMain.m_HeadChk.SetCheckValue ( 0 ) ;
		break ;
	case ON_MSG_118:
		m_uCmd = CMD_ADDALLY ;
		break ;
	case ON_MSG_119:
		m_DlgConfirm.SetConfirmDlg ( 0x20 ) ;
		break ;
	case ON_MSG_120:
		CNetCmd::SynAlly ( g_objPlayerSet.GetSyndicateName ( g_objHero.GetLastSynAlly () ) ) ;
		break ;
	case ON_MSG_121:
		{
			char szSynName[32] ;
			m_DlgConfirm.m_ConfirmEdtName.GetWindowText ( szSynName, 32 ) ;
			if ( strlen ( szSynName ) != 0 )
				CNetCmd::SynAntagonize ( szSynName ) ;
		}
		break ;
	case ON_MSG_122:
		m_DlgConfirm.SetConfirmDlg ( 0x21, m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgMember.m_strCurName ) ;
		break ;
	case ON_MSG_123:
		m_DlgConfirm.SetConfirmDlg ( 0x22, m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgMember.m_strCurName ) ;
		break ;
	case ON_MSG_124:
		m_DlgConfirm.SetConfirmDlg ( 0x23, m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgMember.m_strCurName ) ;
		break ;
	case ON_MSG_125:
		m_DlgConfirm.SetConfirmDlg ( 0x24, m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgMember.m_strCurName ) ;
		break ;
	case ON_MSG_126:
		CNetCmd::SynAppoint ( 0x5A, m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgMember.m_strCurName ) ;
		strcpy ( m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgMember.m_strCurName, "" ) ;
		break ;
	case ON_MSG_127:
		CNetCmd::SynAppoint ( 0x50, m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgMember.m_strCurName ) ;
		strcpy ( m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgMember.m_strCurName, "" ) ;
		break ;
	case ON_MSG_128:
		CNetCmd::SynDemise ( m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgMember.m_strCurName ) ;
		strcpy ( m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgMember.m_strCurName, "" ) ;
		break ;
	case ON_MSG_129:
		CNetCmd::SynUnAppoint ( m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgMember.m_strCurName ) ;
		strcpy ( m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgMember.m_strCurName, "" ) ;
		break ;
	case ON_MSG_130:
		m_uCmd = CMD_ESCORT ;
		g_objGameMsg.AddMsg ( ( char* )g_objGameDataSet.GetStr ( 10585 ) ) ;
		break ;
	case ON_MSG_131:
		if ( lParam == 0 )
			strcpy ( m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgFunction.m_strCurName, "" ) ;
		break ;
	case ON_MSG_132:
		m_DlgConfirm.SetConfirmDlg ( 0x26, m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgFunction.m_strCurName ) ;
		break ;
	case ON_MSG_133:
		CNetCmd::Syn14 ( m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgFunction.m_strCurName ) ;
		strcpy ( m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgFunction.m_strCurName, "" ) ;
		break ;
	case ON_MSG_138:
		m_uCmd = CMD_TEACHERREQ ;
		g_objGameMsg.AddMsg ( ( char* )g_objGameDataSet.GetStr ( 10660 ) ) ;
		break ;
	case ON_MSG_139:
		g_objHero.AgreeStudentApply ( g_objHero.GetTeacher () ) ;
		break ;
	default:
		break ;
	}
	return 0 ;
}

HHOOK glhHook ;
CDlgMain* gpDlgMain = NULL ;
CMyShellDlg* gpDlgShell = NULL ;
DWORD	gdwLastTime = 0 ;
int		gnLastCode = 0 ;
BOOL	gbKeyUp = true ;
LRESULT CALLBACK KeyBoardProc(int nCode,WPARAM wparam,LPARAM lparam)
{

	if ( wparam == 13 )
	{
		if ( !gpDlgShell->m_bLogin)
			return true ;
		if ( CWnd::GetFocus ()->GetSafeHwnd () != gpDlgMain->m_DlgTalk.m_TalkDataCob.GetSafeHwnd ()
			&& CWnd::GetFocus ()->GetSafeHwnd () != gpDlgMain->m_DlgTalk.m_TalkNameEdt.GetSafeHwnd ()
			&& CWnd::GetFocus ()->GetSafeHwnd () != gpDlgMain->m_DlgMsgSend.m_MsgSendData.GetSafeHwnd () )
		{
			gpDlgMain->OnShellEnter () ;
			return true ;
		}
		return CallNextHookEx(glhHook,nCode,wparam,lparam);
	}

	if ( wparam < 16 ||
			( wparam > 18 && wparam < 37 ) ||
				( wparam > 40 && wparam < 48 ) ||
					( wparam > 90 && wparam < 112) ||
						wparam > 123 )
		return CallNextHookEx(glhHook,nCode,wparam,lparam);

	BYTE btState[256] ;
	GetKeyboardState ( btState ) ;
	if ( ( btState[VK_SHIFT] & 0x80 ) && wparam == 53 )
		return true;

	if ( wparam >= 48 && wparam <= 90
		&& !( btState[VK_MENU] & 0x80 ) && !( btState[VK_CONTROL] & 0x80 ) && !( btState[VK_SHIFT] & 0x80 ) )
		return CallNextHookEx(glhHook,nCode,wparam,lparam);

	if ( !gbKeyUp && ( lparam & 0x80000000 ) )
		gbKeyUp = true ;

	if ( gnLastCode == wparam )
	{
		if ( ( TimeGet() - gdwLastTime ) < 200 )
				return CallNextHookEx(glhHook,nCode,wparam,lparam);
	}
	else
		gnLastCode = wparam ;
	gdwLastTime = TimeGet() ;

	if ( ( wparam >= 53 && wparam <= 80 ) || ( wparam >= 85 && wparam <= 90 ) )
		if ( gpDlgShell->ProcessHotkey ( wparam ) )
			return true ;

	int nIndex = -1;
	switch ( wparam )
	{
	case 37:
		if ( btState[VK_CONTROL] >> 7 )
		{
			gpDlgMain->m_DlgTalk.CycleTalkTarget ( SB_LEFT ) ;
			return true ;
		}
		break ;
	case 38:
		if ( btState[VK_CONTROL] >> 7 )
		{
			gpDlgMain->m_DlgTalk.CycleTalkChannel ( SB_TOP ) ;
			return true ;
		}
		break ;
	case 39:
		if ( btState[VK_CONTROL] >> 7 )
		{
			gpDlgMain->m_DlgTalk.CycleTalkTarget ( SB_RIGHT ) ;
			return true ;
		}
		break ;
	case 40:
		if ( btState[VK_CONTROL] >> 7 )
		{
			gpDlgMain->m_DlgTalk.CycleTalkChannel ( SB_BOTTOM ) ;
			return true ;
		}
		break ;
	case 49:
		if ( btState[VK_MENU] >> 7 )
			g_objHero.Emotion ( 140 ) ;
		break ;
	case 50:
		if ( btState[VK_MENU] >> 7 )
			g_objHero.Emotion ( 150 ) ;
		break ;
	case 51:
		if ( btState[VK_MENU] >> 7 )
			g_objHero.Emotion ( 160 ) ;
		break ;
	case 52:
		if ( btState[VK_MENU] >> 7 )
			g_objHero.Emotion ( 170 ) ;
		break ;
	case 53:
		if ( btState[VK_MENU] >> 7 )
			g_objHero.Emotion ( 180 ) ;
		break ;
	case 54:
		if ( btState[VK_MENU] >> 7 )
			g_objHero.Emotion ( 190 ) ;
		break ;
	case 112:
		nIndex = 0 ;
		break ;
	case 113:
		nIndex = 1 ;
		break ;
	case 114:
		nIndex = 2 ;
		break ;
	case 115:
		nIndex = 3 ;
		break ;
	case 116:
		nIndex = 4 ;
		break ;
	case 117:
		nIndex = 5 ;
		break ;
	case 118:
		nIndex = 6 ;
		break ;
	case 119:
		nIndex = 7 ;
		break ;
	case 123:
		g_objGameMsg.AddMsg ( ( char* )g_objGameDataSet.GetStr ( 10067 ), 2005, 0xFF0000, 0, false ) ;
		CMyBitmap::ScreenShot ( NULL ) ;
		gdwLastTime = TimeGet() ;
		return true ;
	}
	if ( nIndex != -1 )
	{
		if ( gpDlgMain->m_GoodBox.GetGridAble ( CPoint ( nIndex + 1, 1 ) ) )
		{
			LPARAM lParam = ( nIndex + 1 ) | gpDlgMain->m_GoodBox.GetIconTypeID ( nIndex ) << 8 ;
			if ( gbKeyUp )
			{
				gpDlgShell->OnIconQUse ( lParam ) ;
				gbKeyUp = false ;
			}
		}
		return true;
	}
	return CallNextHookEx(glhHook,nCode,wparam,lparam);
}

void CMyShellDlg::StartGame()
{
	if ( !m_bLogin )
	{
		m_bLogin = true ;

		m_DlgLogin.EndDialog ( 0 ) ;
		CRect rect ;

		CMyPos posSys ;
		posSys.x = 0 ;
		posSys.y = _SCR_HEIGHT - 66 ;
		g_objGameMsg.SetSysAreaShowStates ( posSys, 256 ) ;

		m_DlgTask.Create ( IDD_DIALOG_TASK, this ) ;
		m_DlgTask.GetWindowRect ( rect ) ;
		m_DlgTask.MoveWindow ( 356, 128, rect.Width (), rect.Height () ) ;
		m_DlgTask.ShowWindow ( SW_SHOW ) ;
		m_DlgTask.EnableWindow ( false ) ;

		m_DlgMain.Create ( IDD_MAIN_DIALOG, this ) ;
		m_DlgMain.GetWindowRect ( rect ) ;
		m_DlgMain.MoveWindow ( _SCR_WIDTH - rect.Width (),
							   _SCR_HEIGHT - rect.Height (),
							   rect.Width (),
							   rect.Height () ) ;
		m_DlgMain.m_DlgMsg.EnableWindow ( true ) ;
		m_DlgMain.m_DlgProgress.EnableWindow ( true ) ;
		m_DlgMain.m_DlgMipmap.EnableWindow ( true ) ;
		m_DlgMain.m_DlgTalk.EnableWindow ( true ) ;

		m_DlgTask.m_TaskEdtAnswer.SetFont ( m_pGameFont ) ;
		m_DlgMain.m_DlgDepot.m_DepotEdtMoney.SetFont ( m_pGameFont ) ;
		m_DlgMain.m_DlgTalk.m_TalkDataCob.SetFont ( m_pGameFont ) ;
		m_DlgMain.m_DlgTalk.m_TalkNameEdt.SetFont ( m_pGameFont ) ;
		m_DlgMain.m_DlgTrade.m_TradeEdtMpcMoney.SetFont ( m_pGameFont ) ;
		m_DlgMain.m_DlgMsgSend.m_MsgSendData.SetFont ( m_pGameFont ) ;
		m_DlgMain.m_DlgHawk.m_EdtData.SetFont ( m_pGameFont ) ;
		m_DlgMain.m_DlgLevWord.m_LevWordEdtData.SetFont ( m_pGameFont ) ;
		m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgSub.m_EdtMoney.SetFont ( m_pGameFont ) ;
		m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgArmy.m_Edt1.SetFont ( m_pGameFont ) ;
		m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgArmy.m_Edt2.SetFont ( m_pGameFont ) ;

		m_DlgConfirm.m_ConfirmEdtData.SetFont ( m_pGameFont ) ;
		m_DlgConfirm.m_ConfirmEdtName.SetFont ( m_pGameFont ) ;

		if ( strcmp ( g_objGameDataSet.GetStr ( 10657 ), "English" ) == 0 )
		{
			m_DlgTask.m_TaskEdtAnswer.EnableChinese ( false ) ;
			m_DlgMain.m_DlgDepot.m_DepotEdtMoney.EnableChinese ( false ) ;
			m_DlgMain.m_DlgTalk.m_TalkDataCob.EnableChinese ( false ) ;
			m_DlgMain.m_DlgTalk.m_TalkNameEdt.EnableChinese ( false ) ;
			m_DlgMain.m_DlgTrade.m_TradeEdtMpcMoney.EnableChinese ( false ) ;
			m_DlgMain.m_DlgMsgSend.m_MsgSendData.EnableChinese ( false ) ;
			m_DlgMain.m_DlgHawk.m_EdtData.EnableChinese ( false ) ;
			m_DlgMain.m_DlgLevWord.m_LevWordEdtData.EnableChinese ( false ) ;
			m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgSub.m_EdtMoney.EnableChinese ( false ) ;
			m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgArmy.m_Edt1.EnableChinese ( false ) ;
			m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgArmy.m_Edt2.EnableChinese ( false ) ;

			m_DlgConfirm.m_ConfirmEdtData.EnableChinese ( false ) ;
			m_DlgConfirm.m_ConfirmEdtName.EnableChinese ( false ) ;
		}

		POINT ptRgn[6] ;
		ptRgn[0].x = 438 ;			ptRgn[0].y = 0 ;
		ptRgn[1].x = 480 ;			ptRgn[1].y = 0 ;
		ptRgn[2].x = 480 ;			ptRgn[2].y = 288 ;
		ptRgn[3].x = 0 ;			ptRgn[3].y = 288 ;
		ptRgn[4].x = 0 ;			ptRgn[4].y = 246 ;
		ptRgn[5].x = 438 ;			ptRgn[5].y = 246 ;
		CRgn rgn ;
		rgn.CreatePolygonRgn ( ptRgn, 6, ALTERNATE ) ;
		m_DlgMain.SetWindowRgn ( rgn, true ) ;
		m_DlgMain.ShowWindow ( SW_SHOW ) ;

		CMyShellDlg::GetWindowRect ( rect ) ;
		CRect PrgRect ;

		m_DlgMain.m_RunChk.GetWindowRect ( PrgRect ) ;
		m_StaticPoint[0] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top - 20 ) ;
		m_DlgMain.m_PkChk.GetWindowRect ( PrgRect ) ;
		m_StaticPoint[1] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top - 20 ) ;
		m_DlgMain.m_DlgTalk.m_PrgExp.GetWindowRect ( PrgRect ) ;
		m_StaticPoint[2] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top - 4 ) ;
		m_DlgMain.m_ChatBtn.GetWindowRect ( PrgRect ) ;
		m_StaticPoint[3] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top - 20 ) ;
		m_StaticPoint[4] = CPoint ( 0, 0 ) ;
		m_DlgMain.m_StandChk.GetWindowRect ( PrgRect ) ;
		m_StaticPoint[5] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top - 20 ) ;
		m_DlgMain.m_ActBtn.GetWindowRect ( PrgRect ) ;
		m_StaticPoint[6] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top - 20 ) ;
		m_DlgMain.m_FriendBtn.GetWindowRect ( PrgRect ) ;
		m_StaticPoint[7] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top - 20 ) ;
		m_StaticPoint[8] = CPoint ( 0, 0 ) ;
		m_StaticPoint[9] = CPoint ( 0, 0 ) ;
		m_DlgMain.m_SetupBtn.GetWindowRect ( PrgRect ) ;
		m_StaticPoint[10] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top - 20 ) ;
		m_DlgMain.m_GoodBtn.GetWindowRect ( PrgRect ) ;
		m_StaticPoint[11] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top - 20 ) ;
		m_DlgMain.m_QueryBtn.GetWindowRect ( PrgRect ) ;
		m_StaticPoint[12] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top - 20 ) ;
		m_DlgMain.m_EquipBtn.GetWindowRect ( PrgRect ) ;
		m_StaticPoint[13] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top - 20 ) ;
		m_DlgMain.m_GroupBtn.GetWindowRect ( PrgRect ) ;
		m_StaticPoint[14] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top - 20 ) ;
		m_DlgMain.m_HeadChk.GetWindowRect ( PrgRect ) ;
		m_StaticPoint[15] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top - 20 ) ;
		m_DlgMain.m_DlgProgress.m_PrgPetMp.GetWindowRect ( PrgRect ) ;
		m_StaticPoint[16] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top ) ;
		m_DlgMain.m_DlgProgress.m_PrgPetMp.GetWindowRect ( PrgRect ) ;
		m_StaticPoint[17] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top ) ;
		m_DlgMain.m_DlgProgress.m_PrgPetHp.GetWindowRect ( PrgRect ) ;
		m_StaticPoint[18] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top ) ;
		m_DlgMain.m_DlgProgress.m_PrgHeroMp.GetWindowRect ( PrgRect ) ;
		m_StaticPoint[19] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top ) ;
		m_DlgMain.m_DlgProgress.m_PrgHeroHp.GetWindowRect ( PrgRect ) ;
		m_StaticPoint[20] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top ) ;
		m_DlgMain.m_DlgProgress.m_PrgHeroHeavy.GetWindowRect ( PrgRect ) ;
		m_StaticPoint[21] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top ) ;
		m_DlgMain.m_DlgProgress.m_PrgHeroForce.GetWindowRect ( PrgRect ) ;
		m_StaticPoint[22] = CPoint ( PrgRect.left - rect.left, PrgRect.top - rect.top ) ;

		glhHook = SetWindowsHookEx ( WH_KEYBOARD,
									 KeyBoardProc,
									 NULL,
									 GetCurrentThreadId() );
		if ( glhHook != NULL )
		{
			gpDlgMain = &m_DlgMain ;
			gpDlgShell = this ;
		}
	}
	else
	{
		m_DlgMain.m_DlgGroup.SetGroupContain () ;
	}
	CMyShellDlg::SetFocus () ;
}

void CMyShellDlg::CreateRole ( BYTE btRoleType )
{
	m_DlgRoleCreate.ShowWindow(SW_SHOW);
	m_DlgRoleCreate.SetFocus () ;
}

void CMyShellDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	if ( m_bDlgMove )
	{
		if ( nFlags == 0 )
			m_bDlgMove = false ;
	}

	MouseSet(point.x, point.y, 0);

	CPlayer* pTarget	=g_objPlayerSet.GetFocusPlayer(PLAYER_INCLUDEDEAD);
	if ( pTarget )
	{
		if ( pTarget->IsDeadSpecialMonster () && g_objHero.CanCutMeat () )
		{
			::SetCursor ( m_hCursorPk ) ;
			return ;
		}
		if ( pTarget->TestStatus ( USERSTATUS_DIE ) )
			return ;
		if ( g_objHero.GetEnemy ( pTarget->GetID () ) )
		{
			::SetCursor ( m_hCursorPk ) ;
			return ;
		}
		if ( pTarget->IsNpc () && m_hCursorPk && m_hCursorNpc && !g_bPickUp )
		{
			switch ( pTarget->GetRoleType () )
			{
			case _ROLE_SHOPKEEPER_NPC:
			case _ROLE_TASK_NPC:
			case _ROLE_STORAGE_NPC:
			case _ROLE_TRUNCK_NPC:
				::SetCursor ( m_hCursorNpc ) ;
				break ;
			default:
				::SetCursor ( m_hCursorPk ) ;
				break ;
			}
			CDialog::OnMouseMove(nFlags, point);
			return ;
		}
		if ( m_uCmd != CMD_NORMAL )
		{
			if ( ( m_uCmd == CMD_TEMJOIN || m_uCmd == CMD_TEMINVITE || m_uCmd == CMD_FRDMAKE ) && m_hCursorFriend )
				::SetCursor ( m_hCursorFriend ) ;
		}
		else
		{
			switch ( g_objHero.GetPkMode () )
			{
			case 0:
				if ( m_hCursorPk && !g_bPickUp )
					::SetCursor ( m_hCursorPk ) ;
				break ;
			case 2:
				if ( !g_objHero.IsTeamMember ( pTarget->GetID () ) && m_hCursorPk && !g_bPickUp )
					::SetCursor ( m_hCursorPk ) ;
				break ;
			}
		}
	}
	else
	{
		CMyPos Pos = { 0, 0 };
		if ( !g_bPickUp && g_objGameMap.Get3DFocusMapItem (Pos) != ID_NONE && m_hCursorHand )
			::SetCursor ( m_hCursorHand ) ;
	}

	CDialog::OnMouseMove(nFlags, point);
}

void CMyShellDlg::SetMsgDlgPnt(LPARAM lParam, int nWidth)
{
	int nMsgDlgHeight = lParam * 18 ;
	if ( m_MsgDlgPnt.x + nWidth > _SCR_WIDTH )
		m_MsgDlgPnt.x -= (m_MsgDlgPnt.x + nWidth) - _SCR_WIDTH ;
	if ( m_MsgDlgPnt.y + nMsgDlgHeight > _SCR_HEIGHT )
	{
		if ( m_MsgDlgPnt.y - 42 - nMsgDlgHeight < 0 )
			m_MsgDlgPnt.y = 0 ;
		else
			m_MsgDlgPnt.y -= 42 + nMsgDlgHeight ;
	}
}

void CMyShellDlg::ShowMsgDlg()
{
	switch ( m_uMsgDlgType )
	{
	case ON_MSGDLG_GOODS:
		{
			switch ( m_dwMsgDlgOwner )
			{
			case DLG_MAIN:
				{
					DWORD dwTypeID = m_DlgMain.m_GoodBox.GetMouseMoveTypeID () ;
					int nItemNum = 0 ;
					int nItemIndex = 0 ;
					for (int i = 0; i < g_objHero.GetItemAmount (); i++ )
					{
						if ( g_objHero.GetItemByIndex ( i )->GetTypeID () == dwTypeID )
						{
							if ( nItemNum  == 0 )
							{
								nItemNum = 1 ;
								nItemIndex = i ;
							}
							else
								nItemNum++ ;
						}
					}
					CItem* pItem = g_objHero.GetItemByIndex ( nItemIndex ) ;
					if ( pItem != NULL )
						ShowMessage ( pItem, nItemNum, true ) ;
				}
				break ;
			case DLG_NPCBUY:
				{
					CItem* pItem = g_objShop.GetItem ( m_DlgMain.m_DlgNpcBuy.m_NpcBuySaleGri.GetMouseMoveIndex () ) ;
					if ( pItem != NULL )
						ShowMessage ( pItem, 0, true ) ;
				}
				break ;
			case DLG_MPCGOODS:
				{
					CItem* pItem = g_objHero.GetItemByIndex ( m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetMouseMoveIndex () ) ;
					if ( pItem != NULL )
						ShowMessage ( pItem, -1, true ) ;
				}
				break ;
			case DLG_TRADENPC:
				{
					DWORD dwIndex = m_DlgMain.m_DlgTrade.m_TradeGriNpc.GetMouseMoveIndex () ;
					CItem* pItem = g_objHero.GetPlayerTradeItemByIndex ( m_DlgMain.m_DlgTrade.m_nNpcPage + dwIndex ) ;
					if ( pItem != NULL )
						ShowMessage ( pItem, 0, true ) ;
				}
				break ;
			case DLG_IMPROVE:
				{
					CItem* pItem = g_objHero.GetItemByIndex ( m_DlgMain.m_DlgImprove.GetMouseMoveId () ) ;
					if ( pItem != NULL )
						ShowMessage ( pItem, 0, true ) ;
				}
			case DLG_TRADEMPC:
				{
					DWORD dwIndex = m_DlgMain.m_DlgTrade.m_TradeGriMpc.GetMouseMoveIndex () ;
					CItem* pItem = g_objHero.GetHeroTradeItemByIndex ( m_DlgMain.m_DlgTrade.m_nMpcPage + dwIndex ) ;
					if ( pItem != NULL )
						ShowMessage ( pItem, 0, true ) ;
				}
				break ;
			case DLG_DEPOT:
				{
					CItem* pItem = g_objHero.GetPackageItemByIndex ( m_DlgMain.m_DlgDepot.m_DepotGriLay.GetMouseMoveIndex () ) ;
					if ( pItem != NULL )
						ShowMessage ( pItem, 0, false ) ;
				}
				break ;
			case DLG_NPCFACE:
				{
					CMyBitmap::ShowString ( m_MsgDlgPnt.x,
											m_MsgDlgPnt.y + 20,
											0xffff00,
											g_objGameDataSet.GetStr ( 10068 ) ) ;
					CMyBitmap::ShowString ( m_MsgDlgPnt.x,
											m_MsgDlgPnt.y + 38,
											0xffff00,
											g_objGameDataSet.GetStr ( 10069 ) ) ;
				}
				break ;
			case DLG_EMBED:
				{
					OBJID idItem = 0 ;
					CItem* pItem = NULL ;
					int nType = m_DlgMain.m_DlgEmbed.GetMouseMoveId ( &idItem ) ;
					if ( nType == 1 )
						pItem = g_objHero.GetItemByIndex ( idItem ) ;
					if ( nType == 1 )
					{
						if ( pItem != NULL )
							ShowMessage ( pItem, 0, true ) ;
						return ;
					}
					ItemTypeInfo info ;
					if ( !CItem::s_ItemData.GetItemTypeInfo ( idItem, info ) )
						break ;
					int nLine = 1 ;
					int nDescLine = 0 ;
					int nLineFull[10] ;
					if ( strlen ( info.szDesc ) != 0 )
					{
						int nChar = 0 ;
						for ( UINT i = 0; i < strlen ( info.szDesc ); i++ )
						{
							nChar++ ;
							if ( nChar > 13 )
							{
								nChar = 0 ;
								nDescLine++ ;
								nLine++ ;
								nLineFull[nDescLine] = 1 ;
							}
						}
						if ( nChar < 14 && nChar != 0 )
						{
							nDescLine++ ;
							nLine++ ;
						}
					}
					CAni* pAni = g_objGameDataSet.GetDataAni ( g_strControlAni, "Dialog21", EXIGENCE_IMMEDIATE ) ;
					if ( pAni != NULL )
					{
						RECT rect = { 0, 0, 100, 200 } ;
						pAni->ShowEx ( 0, m_MsgDlgPnt.x, m_MsgDlgPnt.y, &rect, 100, nLine * 18 ) ;
					}
					CMyBitmap::ShowString ( m_MsgDlgPnt.x, m_MsgDlgPnt.y, 0xffffff, info.szName ) ;
					const char* pszDesc = info.szDesc ;
					int nOffset = 18 ;
					for ( int k = 0; k < nDescLine; k++ )
					{
						char strLine[16] ;
						if ( nLineFull )
						{
							strncpy ( strLine, pszDesc, 14 ) ;
							strLine[14] = 0 ;
							pszDesc += 14 ;
						}
						else
						{
							strncpy ( strLine, pszDesc, 13 ) ;
							strLine[13] = 0 ;
							pszDesc += 13 ;
						}
						CMyBitmap::ShowString ( m_MsgDlgPnt.x, m_MsgDlgPnt.y + nOffset, 0xffffff, strLine ) ;
						nOffset += 18 ;
					}
				}
				break ;
			case DLG_EQUIP:
				{
					CItem* pItem = g_objHero.GetEquipment ( m_DlgMain.m_DlgMpcGoods.GetMouseMovePosition () ) ;
					if ( pItem != NULL )
						ShowMessage ( pItem, 0, true ) ;
				}
				break ;
			case DLG_MPCBOOTH:
				{
					int nIndex = m_DlgMain.m_DlgMpcBooth.GetMouseMoveIndex () ;
					if ( nIndex == -1 )
						return ;
					CItem* pItem = g_objHero.m_objBoothManager.GetItemByIndex ( nIndex ) ;
					if ( pItem )
						ShowMessage ( pItem, -1, true ) ;
				}
				break ;
			case DLG_NPCEQUIP:
				{
					int nIndex = m_DlgMain.m_DlgNpcEquip.GetMouseMovePosition() ;
					if ( nIndex <= 0 )
						return ;
					CItem* pItem = g_objHero.m_objPlayerDummy.GetEquipment(nIndex);
					if ( pItem != NULL )
						ShowMessage ( pItem, 0, true ) ;
				}
				break;
			case DLG_BAG:
				{
					CItem* pItem = g_objHero.GetPackageItemByIndex ( m_DlgMain.m_DlgMpcGoods.m_DlgBag.m_Grid.GetMouseMoveIndex () ) ;
					if ( pItem != NULL )
						ShowMessage ( pItem, 0, false ) ;
				}
				break ;

			default:
				break ;
			}

		}
		break ;
	case ON_MSGDLG_STATIC:
		{
			char message[256] = "";
			if ( m_btStaticID < 16 && m_btStaticID != 1 && m_btStaticID != 2 && m_btStaticID != 0 )
				strcpy ( message, g_objGameDataSet.GetStr ( m_btStaticID + 10500 ) ) ;
			else
			{
				switch ( m_btStaticID )
				{
				case 0:
					if ( m_DlgMain.m_RunChk.GetCheckValue () )
						strcpy ( message, g_objGameDataSet.GetStr ( 10341 ) ) ;
					else
						strcpy ( message, g_objGameDataSet.GetStr ( 10330 ) ) ;
					break ;
				case 1:
					sprintf ( message, "%s%s", g_objGameDataSet.GetStr ( 10501 ), g_objGameDataSet.GetStr ( g_objHero.GetPkMode () + 10310 ) ) ;
					break ;
				case 2:
					sprintf ( message, "%d/%d", g_objHero.GetExp (), g_objHero.GetNextLevelExp () ) ;
					break ;
				case 16:
				case 17:
				case 18:
					return ;
				case 19:
					sprintf ( message, "%s%d/%d", g_objGameDataSet.GetStr ( 10076 ), g_objHero.GetMana (), g_objHero.GetMaxMana () ) ;
					break ;
				case 20:
					sprintf ( message, "%s%d/%d", g_objGameDataSet.GetStr ( 10077 ), g_objHero.GetData ( CPlayer::_PLAYER_LIFE ), g_objHero.GetMaxLife () ) ;
					break ;
				case 21:
					sprintf ( message, "%s%d/%d", g_objGameDataSet.GetStr ( 10078 ), g_objHero.GetItemTotalWeight (), g_objHero.GetCarryingCapacity () ) ;
					break ;
				case 22:
					sprintf ( message, "%s%d/%d", g_objGameDataSet.GetStr ( 10079 ), g_objHero.GetPhysicalForce (), g_objHero.GetMaxPhysicalForce () ) ;
					break ;
				default:
					break ;
				}
			}
			CAni* pAni = g_objGameDataSet.GetDataAni ( g_strControlAni, "Dialog21", EXIGENCE_IMMEDIATE ) ;
			int nWidth = strlen ( message ) * 6 ;
			int nOver = 0 ;
			if ( m_StaticPoint[m_btStaticID].x + nWidth > _SCR_WIDTH )
				nOver = m_StaticPoint[m_btStaticID].x + nWidth - _SCR_WIDTH ;
			if ( pAni != NULL )
			{
				RECT rect = { 0, 0, 0x40, 0x40 } ;
				pAni->ShowEx ( 2, m_StaticPoint[m_btStaticID].x - nOver, m_StaticPoint[m_btStaticID].y, &rect, nWidth, 15 ) ;
			}
			CMyBitmap::ShowString ( m_StaticPoint[m_btStaticID].x - nOver,
									m_StaticPoint[m_btStaticID].y,
									0xffffff,
									message) ;
		}
		break ;
	case ON_MSGDLG_IMAGE:
		{
			if ( m_dwMsgDlgOwner == 0 )
			{
				if ( m_DlgMain.m_DlgXp.m_bDie )
				{
					CAni* pAni = g_objGameDataSet.GetDataAni ( g_strControlAni, "Dialog21", EXIGENCE_IMMEDIATE ) ;
					if ( pAni != NULL )
					{
						RECT rect = { 0, 0, 100, 200 } ;
						pAni->ShowEx ( 0, m_MsgDlgPnt.x, m_MsgDlgPnt.y - 60, &rect, 24, 14 ) ;
					}
					CMyBitmap::ShowString ( m_MsgDlgPnt.x, m_MsgDlgPnt.y - 60, 0xffffff, g_objGameDataSet.GetStr ( 10355 ) ) ;
					return ;
				}
				if ( m_DlgMain.m_DlgXp.m_btBoothType == 2 )
				{
					CAni* pAni = g_objGameDataSet.GetDataAni ( g_strControlAni, "Dialog21", EXIGENCE_IMMEDIATE ) ;
					if ( pAni != NULL )
					{
						RECT rect = { 0, 0, 100, 200 } ;
						pAni->ShowEx ( 0, m_MsgDlgPnt.x, m_MsgDlgPnt.y - 60, &rect, 24, 14 ) ;
					}
					if ( m_DlgMain.m_DlgXp.m_bTransform && m_MsgDlgPnt.x == 750 )
						CMyBitmap::ShowString ( m_MsgDlgPnt.x, m_MsgDlgPnt.y - 60, 0xffffff, g_objGameDataSet.GetStr ( 10379 ) ) ;
					else
						CMyBitmap::ShowString ( m_MsgDlgPnt.x, m_MsgDlgPnt.y - 60, 0xffffff, g_objGameDataSet.GetStr ( 10357 ) ) ;
					return ;
				}
				if ( m_DlgMain.m_DlgXp.m_bTransform )
				{
					CAni* pAni = g_objGameDataSet.GetDataAni ( g_strControlAni, "Dialog21", EXIGENCE_IMMEDIATE ) ;
					if ( pAni != NULL )
					{
						RECT rect = { 0, 0, 100, 200 } ;
						pAni->ShowEx ( 0, m_MsgDlgPnt.x - 4, m_MsgDlgPnt.y - 60, &rect, 48, 14 ) ;
					}
					CMyBitmap::ShowString ( m_MsgDlgPnt.x, m_MsgDlgPnt.y - 60, 0xffffff, g_objGameDataSet.GetStr ( 10379 ) ) ;
					return ;
				}
				if ( m_DlgMain.m_DlgXp.m_bFly )
				{
					CAni* pAni = g_objGameDataSet.GetDataAni ( g_strControlAni, "Dialog21", EXIGENCE_IMMEDIATE ) ;
					if ( pAni != NULL )
					{
						RECT rect = { 0, 0, 100, 200 } ;
						pAni->ShowEx ( 0, m_MsgDlgPnt.x, m_MsgDlgPnt.y - 60, &rect, 24, 14 ) ;
					}
					CMyBitmap::ShowString ( m_MsgDlgPnt.x, m_MsgDlgPnt.y - 60, 0xffffff, g_objGameDataSet.GetStr ( 10396 ) ) ;
					return ;
				}
			}
			CMagic* pMagic = g_objHero.GetMagic ( m_dwMsgDlgOwner ) ;
			if ( pMagic == NULL )
				return ;
			CAni* pAni = g_objGameDataSet.GetDataAni ( g_strControlAni, "Dialog21", EXIGENCE_IMMEDIATE ) ;
			if ( pAni == NULL )
				return ;
			char message[256] ;
			sprintf ( message, "%s:%d", pMagic->GetName (), pMagic->GetLevel () ) ;
			RECT rect = { 0, 0, 100, 200 } ;
			pAni->ShowEx ( 0, m_MsgDlgPnt.x, m_MsgDlgPnt.y - 60, &rect, strlen ( message ) * 6, 14 ) ;
			CMyBitmap::ShowString ( m_MsgDlgPnt.x,
									m_MsgDlgPnt.y - 60,
									0xffffff,
									message ) ;
			break;
		}
	case ON_MSGDLG_FACE:
		{
			DWORD dwIndex = m_dwMsgDlgOwner ;
			if ( m_DlgMain.m_DlgGroup.m_btOwnerPos < dwIndex )
				dwIndex++ ;
			dwIndex-- ;
			TeamMemberInfo* pInfo = g_objHero.GetTeamMemberInfo ( dwIndex ) ;
			if ( pInfo == NULL )
				return ;
			CMyBitmap::ShowString ( m_MsgDlgPnt.x, m_MsgDlgPnt.y + 20, 0xffffffff, pInfo->szName ) ;
		}
		break ;
	default:
		break;
	}
}

#define SHINKOU_SHOW_TIP_HEAD( nHeight )	\
	{	\
		int nOver = m_MsgDlgPnt.y - _SCR_HEIGHT + ( nHeight ) + 0x9D ;	\
		if ( nOver > 0 )	\
			m_MsgDlgPnt.y -= nOver ;	\
		nOver = m_MsgDlgPnt.x - _SCR_WIDTH + 0x9A ;	\
		if ( nOver > 0 )	\
			m_MsgDlgPnt.x -= nOver ;	\
		CMyBitmap::ClearBuffer ( true, false, 0 ) ;	\
		RECT rect = { 0, 0, 0x9A, 0x9A } ;	\
		pAni->ShowEx ( 0, m_MsgDlgPnt.x, m_MsgDlgPnt.y, &rect, 0x9A, 0x9A ) ;	\
		pItem->Show ( m_MsgDlgPnt.x + 0x4D, m_MsgDlgPnt.y + 0x8A, true, false ) ;	\
		RECT rectFoot = { 0, 0, 0x9A, 0x5E } ;	\
		pAni->ShowEx ( 1, m_MsgDlgPnt.x, m_MsgDlgPnt.y + 0x98, &rectFoot, 0x9A, ( nHeight ) + 3 ) ;	\
	}

#define SHINKOU_SHOW_TIP_LINE( color )	\
	{	\
		CMyBitmap::ShowString ( nPosX, m_MsgDlgPnt.y + nOffset, color, strMsg ) ;	\
		nOffset += 18 ;	\
	}

void CMyShellDlg::ShowMessage(CItem *pItem, int nItemNum, BOOL bShowDur)
{
	CAni* pAni = g_objGameDataSet.GetDataAni ( g_strControlAni, "Dialog21", EXIGENCE_IMMEDIATE ) ;
	if ( pItem == NULL || pAni == NULL )
		return;

	if ( pItem->TestStatus ( _ITEM_STATUS_NOT_IDENT ) )
	{
		char strMsg[32] = "" ;
		int nHeight = ( pItem->GetProfessionRequired () != 0 ? 2 : 1 ) * 18 ;
		SHINKOU_SHOW_TIP_HEAD ( nHeight ) ;
		int nPosX = m_MsgDlgPnt.x + 6 ;
		int nOffset = 0x9A ;
		if ( pItem->GetProfessionRequired () )
		{
			strcpy ( strMsg, g_objGameDataSet.GetStr ( 10081 ) ) ;
			strcat ( strMsg, g_objHero.GetProfessionalName ( pItem->GetProfessionRequired () ) ) ;
			CMyBitmap::ShowString ( nPosX, m_MsgDlgPnt.y + nOffset,
									ShellTipJobFits ( pItem->GetProfessionRequired (), g_objHero.GetProfession () ) ? 0xffffff : 0xff0000, strMsg ) ;
			nOffset = 0xAC ;
		}
		sprintf ( strMsg, "(%s)", g_objGameDataSet.GetStr ( 10412 ) ) ;
		CMyBitmap::ShowString ( nPosX, m_MsgDlgPnt.y + nOffset, 0xff0000, strMsg ) ;
		return ;
	}

	int nMsgLine = 0 ;
	if ( pItem->GetName () )
		nMsgLine = 1 ;
	if ( pItem->GetProfessionRequired () )
		nMsgLine++ ;
	if ( pItem->GetSexRequried () )
		nMsgLine++ ;
	if ( pItem->GetForceRequired () )
		nMsgLine++ ;
	if ( pItem->GetSpeedRequired () )
		nMsgLine++ ;
	if ( pItem->GetHealthRequired () )
		nMsgLine++ ;
	if ( pItem->GetSoulRequired () )
		nMsgLine++ ;
	if ( pItem->GetMonopoly () )
		nMsgLine++ ;
	if ( pItem->GetWeight () )
		nMsgLine++ ;
	if ( pItem->IsSprite () )
	{
		bShowDur = false ;
		nMsgLine += 3 ;
	}
	else
	{
		if ( pItem->GetMaxAttack () || pItem->GetMinAttack () )
			nMsgLine++ ;
		if ( pItem->GetLevelRequired () )
			nMsgLine++ ;
	}
	if ( pItem->GetDefense () )
		nMsgLine++ ;
	if ( pItem->GetMagicDefence () )
		nMsgLine++ ;
	if ( pItem->GetMaxMagicAttack () )
		nMsgLine++ ;
	if ( pItem->GetDodge () )
		nMsgLine++ ;
	if ( pItem->GetLife () )
		nMsgLine++ ;
	if ( pItem->GetMana () )
		nMsgLine++ ;
	if ( pItem->GetGem1 () != 0 && pItem->GetGem1 () != 0xFF )
		nMsgLine++ ;
	if ( pItem->GetAddition () )
		nMsgLine++ ;
	if ( pItem->GetDodge () )
		nMsgLine++ ;
	if ( pItem->GetLucky () )
		nMsgLine++ ;
	if ( pItem->GetStatus () )
		nMsgLine++ ;
	if ( pItem->GetAttackSpeed () && pItem->GetTypeID () > 400000 && pItem->GetTypeID () < 600000 )
		nMsgLine++ ;
	if ( nItemNum > 0 )
		nMsgLine++ ;
	if ( bShowDur )
		nMsgLine++ ;
	if ( !pItem->TestStatus ( _ITEM_STATUS_NONE ) )
		nMsgLine++ ;

	int nDescLine = 0 ;
	int nCharIndex[10] ;
	nCharIndex[0] = 0 ;
	if ( strcmp ( pItem->GetDesc (), g_objGameDataSet.GetStr ( 10075 ) ) != 0 )
		nDescLine = ShellTipWrapDesc ( pItem->GetDesc (), strcmp ( g_objGameDataSet.GetStr ( 10657 ), "English" ) == 0, nCharIndex ) ;
	nMsgLine += nDescLine ;
	if ( m_DlgMain.m_DlgNpcBuy.m_bShow || m_DlgMain.m_DlgTrade.m_bShow )
		nMsgLine++ ;
	if ( nItemNum == -1 && m_bIconFix && pItem->GetSort () != ITEMSORT_EXPEND )
		nMsgLine++ ;

	CMyShellDlg::SetMsgDlgPnt ( nMsgLine, 0x9A ) ;
	SHINKOU_SHOW_TIP_HEAD ( nMsgLine * 18 ) ;

	char strMsg[32] = "" ;
	int nPosX = m_MsgDlgPnt.x + 6 ;
	DWORD dwColor = 0xffffff ;
	OBJID idType = pItem->GetTypeID () ;
	if ( idType < 1000000 && idType % 10 > 1 )
	{
		dwColor = 0x00ff00 ;
		sprintf ( strMsg, "%s(+%d)", pItem->GetName (), idType % 10 - 1 ) ;
	}
	else
		strcpy ( strMsg, pItem->GetName () ) ;
	int nOffset = 0x9A ;
	SHINKOU_SHOW_TIP_LINE ( dwColor ) ;

	if ( pItem->GetProfessionRequired () )
	{
		strcpy ( strMsg, g_objGameDataSet.GetStr ( 10081 ) ) ;
		strcat ( strMsg, g_objHero.GetProfessionalName ( pItem->GetProfessionRequired () ) ) ;
		dwColor = ShellTipJobFits ( pItem->GetProfessionRequired (), g_objHero.GetProfession () ) ? 0xffffff : 0xff0000 ;
		SHINKOU_SHOW_TIP_LINE ( dwColor ) ;
	}
	if ( pItem->GetLevelRequired () || pItem->IsSprite () )
	{
		if ( pItem->IsSprite () )
		{
			sprintf ( strMsg, g_objGameDataSet.GetStr ( 10080 ), pItem->GetLevelRequired () ) ;
			SHINKOU_SHOW_TIP_LINE ( 0xffffff ) ;
			sprintf ( strMsg, g_objGameDataSet.GetStr ( 10073 ), pItem->GetSpriteExp () ) ;
			SHINKOU_SHOW_TIP_LINE ( 0xffffff ) ;
			sprintf ( strMsg, g_objGameDataSet.GetStr ( 10074 ), pItem->GetSpriteNextExp () ) ;
			SHINKOU_SHOW_TIP_LINE ( 0xffffff ) ;
		}
		else
		{
			sprintf( strMsg, g_objGameDataSet.GetStr( 10084 ), pItem->GetLevelRequired () ) ;
			if ( pItem->GetLevelRequired () > g_objHero.GetLev () )
				dwColor = 0xff0000 ;
			else
				dwColor = 0xffffff ;
			SHINKOU_SHOW_TIP_LINE ( dwColor ) ;
		}
	}
	if ( pItem->GetSexRequried () )
	{
		sprintf ( strMsg, g_objGameDataSet.GetStr ( 10085 ), pItem->GetSexRequried () ) ;
		CMyBitmap::ShowString ( nPosX, m_MsgDlgPnt.y + nOffset, 0xff0000, strMsg ) ;
	}
	if ( pItem->GetForceRequired () )
	{
		sprintf ( strMsg, g_objGameDataSet.GetStr ( 10086 ), pItem->GetForceRequired () ) ;
		if ( pItem->GetForceRequired () > g_objHero.GetForce () )
			dwColor = 0xff0000 ;
		else
			dwColor = 0xffffff ;
		SHINKOU_SHOW_TIP_LINE ( dwColor ) ;
	}
	if ( pItem->GetSpeedRequired () )
	{
		sprintf ( strMsg, g_objGameDataSet.GetStr ( 10087 ), pItem->GetSpeedRequired () ) ;
		if ( pItem->GetSpeedRequired () > g_objHero.GetSpeed () )
			dwColor = 0xff0000 ;
		else
			dwColor = 0xffffff ;
		SHINKOU_SHOW_TIP_LINE ( dwColor ) ;
	}
	if ( pItem->GetHealthRequired () )
	{
		sprintf ( strMsg, g_objGameDataSet.GetStr ( 10088 ), pItem->GetHealthRequired () ) ;
		if ( pItem->GetHealthRequired () > g_objHero.GetHealth () )
			dwColor = 0xff0000 ;
		else
			dwColor = 0xffffff ;
		SHINKOU_SHOW_TIP_LINE ( dwColor ) ;
	}
	if ( pItem->GetSoulRequired () )
	{
		sprintf ( strMsg, g_objGameDataSet.GetStr ( 10089 ), pItem->GetSoulRequired () ) ;
		if ( pItem->GetSoulRequired () > g_objHero.GetOriginalSoul () )
			dwColor = 0xff0000 ;
		else
			dwColor = 0xffffff ;
		SHINKOU_SHOW_TIP_LINE ( dwColor ) ;
	}
	if ( pItem->GetMaxAttack () || pItem->GetMinAttack () )
	{
		sprintf ( strMsg, g_objGameDataSet.GetStr ( 10090 ), pItem->GetMinAttack (), pItem->GetMaxAttack () ) ;
		SHINKOU_SHOW_TIP_LINE ( 0xffffff ) ;
	}
	if ( pItem->GetDefense () )
	{
		sprintf ( strMsg, g_objGameDataSet.GetStr ( 10091 ), pItem->GetDefense () ) ;
		SHINKOU_SHOW_TIP_LINE ( 0xffffff ) ;
	}
	if ( pItem->GetMaxMagicAttack () )
	{
		sprintf ( strMsg, g_objGameDataSet.GetStr ( 10094 ), pItem->GetMinMagicAttack (), pItem->GetMaxMagicAttack () ) ;
		SHINKOU_SHOW_TIP_LINE ( 0x8ccefd ) ;
	}
	if ( pItem->GetMagicDefence () )
	{
		sprintf ( strMsg, g_objGameDataSet.GetStr ( 10093 ), pItem->GetMagicDefence () ) ;
		SHINKOU_SHOW_TIP_LINE ( 0x8ccefd ) ;
	}
	if ( pItem->GetLife () )
	{
		sprintf ( strMsg, g_objGameDataSet.GetStr ( 10097 ), pItem->GetLife () ) ;
		SHINKOU_SHOW_TIP_LINE ( 0xffffff ) ;
	}
	if ( pItem->GetMana () )
	{
		sprintf ( strMsg, g_objGameDataSet.GetStr ( 10098 ), pItem->GetMana () ) ;
		SHINKOU_SHOW_TIP_LINE ( 0xffffff ) ;
	}
	if ( pItem->GetGem1 () != 0 && pItem->GetGem1 () != 0xFF )
	{
		sprintf ( strMsg, g_objGameDataSet.GetStr ( 10118 ), pItem->GetGem1 () ) ;
		SHINKOU_SHOW_TIP_LINE ( 0x7df983 ) ;
	}
	if ( pItem->GetAttackSpeed () && pItem->GetTypeID () > 400000 && pItem->GetTypeID () < 600000 )
	{
		sprintf ( strMsg, g_objGameDataSet.GetStr ( 10402 ), 100000 / pItem->GetAttackSpeed () ) ;
		SHINKOU_SHOW_TIP_LINE ( 0xffffff ) ;
	}
	if ( pItem->GetAddition () )
	{
		int nSort = pItem->GetSort () ;
		int nStr ;
		if ( nSort == ITEMSORT_RING || nSort == ITEMSORT_SHOES || nSort == ITEMSORT_WEAPON_SINGLE_HAND || nSort == ITEMSORT_WEAPON_DOUBLE_HAND )
			nStr = pItem->TestStatus ( _ITEM_STATUS_MAGIC_ADD ) ? 10308 : 10306 ;
		else
			nStr = pItem->TestStatus ( _ITEM_STATUS_MAGIC_ADD ) ? 10309 : 10307 ;
		sprintf ( strMsg, g_objGameDataSet.GetStr ( nStr ), pItem->GetAddition () ) ;
		SHINKOU_SHOW_TIP_LINE ( 0x8ccefd ) ;
	}
	if ( pItem->GetDodge () )
	{
		sprintf ( strMsg, g_objGameDataSet.GetStr ( 10518 ), pItem->GetDodge () ) ;
		SHINKOU_SHOW_TIP_LINE ( 0x8ccefd ) ;
	}
	if ( pItem->GetLucky () )
	{
		sprintf ( strMsg, g_objGameDataSet.GetStr ( 10517 ), pItem->GetLucky () ) ;
		SHINKOU_SHOW_TIP_LINE ( 0x8ccefd ) ;
	}
	if ( pItem->GetWeight () )
	{
		sprintf ( strMsg, g_objGameDataSet.GetStr ( 10100 ), pItem->GetWeight () ) ;
		SHINKOU_SHOW_TIP_LINE ( 0xffffff ) ;
	}
	if ( bShowDur && !pItem->IsSprite () )
	{
		if ( pItem->GetTypeID () == _ARROW || pItem->GetTypeID () == _DART || pItem->GetSort () == ITEMSORT_EXPEND )
			sprintf ( strMsg, g_objGameDataSet.GetStr ( 10391 ), pItem->GetAmount () ) ;
		else
			sprintf ( strMsg, g_objGameDataSet.GetStr ( 10101 ), pItem->GetAmount () / 500, pItem->GetAmountLimit () / 500 ) ;
		SHINKOU_SHOW_TIP_LINE ( 0xffffff ) ;
	}
	if ( !pItem->TestStatus ( _ITEM_STATUS_NONE ) )
	{
		if ( pItem->TestStatus ( _ITEM_STATUS_NOT_IDENT ) )
			CMyBitmap::ShowString ( nPosX, m_MsgDlgPnt.y + nOffset, 0xff0000, g_objGameDataSet.GetStr ( 10412 ) ) ;
		if ( pItem->TestStatus ( _ITEM_STATUS_CANNOT_REPAIR ) )
			CMyBitmap::ShowString ( nPosX, m_MsgDlgPnt.y + nOffset, 0xffff00, g_objGameDataSet.GetStr ( 10413 ) ) ;
		if ( pItem->TestStatus ( _ITEM_STATUS_NEVER_DAMAGE ) )
			CMyBitmap::ShowString ( nPosX, m_MsgDlgPnt.y + nOffset, 0x00ff00, g_objGameDataSet.GetStr ( 10414 ) ) ;
		nOffset += 18 ;
	}
	if ( strcmp ( pItem->GetDesc (), g_objGameDataSet.GetStr ( 10075 ) ) != 0 && nDescLine > 0 )
	{
		for ( int i = 0; i < nDescLine; i++ )
		{
			char strTemp[32] ;
			int nLength = nCharIndex[i + 1] - nCharIndex[i] ;
			strncpy ( strTemp, pItem->GetDesc () + nCharIndex[i], nLength );
			strTemp[nLength] = '\0';
			CMyBitmap::ShowString ( nPosX, m_MsgDlgPnt.y + nOffset, 0xffffff, CMyShellApp::StringChange ( strTemp, 1 ) ) ;
			nOffset += 18 ;
		}
	}
	if ( m_DlgMain.m_DlgNpcBuy.m_bShow || m_DlgMain.m_DlgTrade.m_bShow )
	{
		if ( nItemNum == 0 )
		{
			sprintf ( strMsg, g_objGameDataSet.GetStr ( 10102 ), pItem->GetPrice () );
		}
		else if (nItemNum == -1 || nItemNum >= 1)
		{
			sprintf ( strMsg, g_objGameDataSet.GetStr ( 10103 ), pItem->GetSellPrice () );
		}
		SHINKOU_SHOW_TIP_LINE ( 0xffff00 ) ;
	}
	if ( nItemNum == -1 )
	{
		if ( m_bIconFix && pItem->GetSort() != ITEMSORT_EXPEND )
		{
			sprintf ( strMsg, g_objGameDataSet.GetStr ( 10104 ), pItem->GetRepairCost () );
			CMyBitmap::ShowString ( nPosX, m_MsgDlgPnt.y + nOffset, 0xe8a900, strMsg ) ;
		}
	}
	else if ( nItemNum > 0 )
	{
		sprintf ( strMsg, g_objGameDataSet.GetStr ( 10105 ), nItemNum ) ;
		CMyBitmap::ShowString ( nPosX, m_MsgDlgPnt.y + nOffset, nItemNum > 3 ? 0xffffff : 0xff0000, strMsg ) ;
	}
}

void CMyShellDlg::OnIconPickUp(LPARAM lParam)
{
	m_PickUpDlgID = lParam ;
	switch ( lParam )
	{
	case DLG_MAIN:
		m_IconMousePnt = m_DlgMain.m_GoodBox.GetPickUpMousePnt ( ) ;
		m_IconTypeID = m_DlgMain.m_GoodBox.GetPickUpTypeID () ;
		m_IconIndex = m_DlgMain.m_GoodBox.GetPickUpIndex () ;
		m_btIconType = ICON_TYPE_ITEM ;
		m_IconRealID = m_DlgMain.m_GoodBox.GetPickUpRealID () ;
		g_bPickUp = true ;
		break ;
	case DLG_NPCBUY:
		m_IconMousePnt = m_DlgMain.m_DlgNpcBuy.m_NpcBuySaleGri.GetPickUpMousePnt () ;
		m_IconTypeID = m_DlgMain.m_DlgNpcBuy.m_NpcBuySaleGri.GetPickUpTypeID () ;
		m_IconIndex =  m_DlgMain.m_DlgNpcBuy.m_NpcBuySaleGri.GetPickUpIndex () ;
		m_IconRealID = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetPickUpRealID () ;
		m_btIconType = m_DlgMain.m_DlgNpcBuy.m_NpcBuySaleGri.GetPickUpType () ;
		g_bPickUp = true ;
		break ;
	case DLG_MPCGOODS:
		if ( m_bIconFix )
		{
			m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp();
			CItem* RepairItem = g_objHero.GetItemByIndex ( m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetMouseMoveIndex () ) ;
			if ( RepairItem != NULL )
				g_objHero.RepairItem ( RepairItem->GetID () ) ;
			break ;
		}

		m_IconMousePnt = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetPickUpMousePnt () ;
		m_IconTypeID = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetPickUpTypeID () ;
		m_IconIndex = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetPickUpIndex () ;
		m_IconRealID = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetPickUpRealID () ;
		m_btIconType = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetPickUpType () ;
		m_DlgMain.m_DlgMpcGoods.SetPickUpItemID ( m_IconRealID ) ;
		m_DlgMain.m_DlgIdentify.SetPickUpItemID ( m_IconRealID ) ;
		m_DlgMain.m_DlgMountDye.SetPickUpItemID ( m_IconRealID ) ;
		m_DlgMain.m_DlgGemRepair.SetPickUpItemID ( m_IconRealID ) ;
		m_DlgMain.m_DlgImprove.SetPickUpState ( m_IconRealID ) ;
		m_DlgMain.m_DlgMpcBooth.SetPickUpState ( m_IconRealID ) ;
		g_bPickUp = true ;
		break ;
	case DLG_EQUIP:
		m_IconMousePnt = m_DlgMain.m_DlgMpcGoods.GetPickUpMousePnt () ;
		m_IconIndex = m_DlgMain.m_DlgMpcGoods.GetPickUpPosition () ;
		m_btIconType = ICON_TYPE_EQUIP ;
		g_bPickUp = true ;
		break ;
	case DLG_DEPOT:
		{
			if ( g_objHero.GetItemTotalWeight () >= g_objHero.GetCarryingCapacity () )
			{
				g_objGameMsg.AddMsg ( g_objGameDataSet.GetStr ( 10106 ), 2005, 0xFF0000, 0, false ) ;
				m_DlgMain.m_DlgDepot.m_DepotGriLay.ReSumePickUp () ;
				return ;
			}
			m_IconIndex = m_DlgMain.m_DlgDepot.m_DepotGriLay.GetPickUpIndex () ;
			CItem* pOutItem = g_objHero.GetPackageItemByIndex ( m_IconIndex ) ;
			if ( pOutItem != NULL )
				g_objHero.CheckOutItem ( pOutItem->GetID (), 0 ) ;
		}
		break ;
	case DLG_ACT:
		m_btIconType = ICON_TYPE_ACTION ;
		g_bPickUp = true ;
		break ;
	case DLG_MAGIC:
		m_btIconType = ICON_TYPE_SKILL ;
		g_bPickUp = true ;
		break ;
	case DLG_BAG:
		{
			if ( g_objHero.GetItemTotalWeight () >= g_objHero.GetCarryingCapacity () )
			{
				g_objGameMsg.AddMsg ( g_objGameDataSet.GetStr ( 10106 ), 2005, 0xFF0000, 0, false ) ;
				m_DlgMain.m_DlgMpcGoods.m_DlgBag.m_Grid.ReSumePickUp () ;
				return ;
			}
			m_IconIndex = m_DlgMain.m_DlgMpcGoods.m_DlgBag.m_Grid.GetPickUpIndex () ;
			CItem* pOutItem = g_objHero.GetPackageItemByIndex ( m_IconIndex ) ;
			if ( pOutItem != NULL )
				g_objHero.CheckOutItem ( pOutItem->GetID (), 0 ) ;
		}
		break ;

	}
	CRect rect ;
	CMyShellDlg::GetWindowRect ( rect ) ;
	switch ( lParam )
	{
	case DLG_ACT:
		m_IconShowPnt.x = m_IconMousePnt.x - rect.left - 16;
		m_IconShowPnt.y = m_IconMousePnt.y - rect.top - 16;
		break ;
	case DLG_MAGIC:
		m_IconShowPnt.x = m_IconMousePnt.x - rect.left - 25;
		m_IconShowPnt.y = m_IconMousePnt.y - rect.top - 25;
		break ;
	default:
		m_IconShowPnt.x = m_IconMousePnt.x - rect.left ;
		m_IconShowPnt.y = m_IconMousePnt.y - rect.top ;
		break ;
	}
}

void CMyShellDlg::ShowPickUpIcon()
{
	if (!g_bPickUp)
		return;

	POINT mousePnt ;
	GetCursorPos ( &mousePnt ) ;
	CAni* ShowAni = NULL ;
	CItem* pItem = NULL ;
	char strName[32] ;
	int nMouseX, nMouseY ;
	switch ( m_btIconType )
	{
	case ICON_TYPE_ITEM:
		pItem = g_objHero.GetItem ( m_IconRealID ) ;
		if ( pItem == NULL )
		{
			g_bPickUp = false ;
			return ;
		}
		break ;
	case ICON_TYPE_EQUIP:
		pItem = g_objHero.GetEquipment ( m_IconIndex ) ;
		if ( pItem == NULL )
		{
			g_bPickUp = false ;
			return ;
		}
		break ;
	case ICON_TYPE_SHOP:
		pItem = g_objShop.GetItem ( m_IconIndex ) ;
		if ( pItem == NULL )
			return ;
		break ;
	case ICON_TYPE_ACTION:
		sprintf ( strName, "ButtonA%d", m_IconTypeID ) ;
		ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
												strName,
												EXIGENCE_IMMEDIATE ) ;
		break ;
	case ICON_TYPE_SKILL:
		sprintf ( strName, "MagicSkillType%d", m_IconTypeID ) ;
		if ( m_IconTypeID == 0 )
			return ;
		ShowAni = g_objGameDataSet.GetDataAni ( g_strMagicAni,
												strName,
												EXIGENCE_IMMEDIATE ) ;
		break ;
	case ICON_TYPE_XP:
		sprintf ( strName, "XpSkillType%d", m_IconTypeID ) ;
		ShowAni = g_objGameDataSet.GetDataAni ( g_strMagicAni,
												strName,
												EXIGENCE_IMMEDIATE ) ;
		break;
	default:
		return ;
	}
	if ( pItem != NULL )
	{
		::MouseCheck ( nMouseX, nMouseY ) ;
		pItem->Show ( m_IconShowPnt.x + ( mousePnt.x - m_IconMousePnt.x ),
					  m_IconShowPnt.y + ( mousePnt.y - m_IconMousePnt.y ),
					  false,
					  false ) ;
	}
	else if ( ShowAni != NULL )
		ShowAni->Show ( 0,
						m_IconShowPnt.x + ( mousePnt.x - m_IconMousePnt.x ),
						m_IconShowPnt.y + ( mousePnt.y - m_IconMousePnt.y ) ) ;
}

void CMyShellDlg::OnIconDrop( LPARAM lParam )
{

	CPoint InsertLandR ;
	switch ( lParam )
	{
	case DLG_MAIN:
		if ( m_PickUpDlgID == DLG_MPCGOODS )
		{
			g_bPickUp = false ;
			for ( int i = 1; i <= 8; i++ )
			{
				if ( m_DlgMain.m_GoodBox.GetGridAble ( CPoint ( i, 1 ) )
					&& m_DlgMain.m_GoodBox.GetIconType ( i - 1 ) == ICON_TYPE_QUSE
					&& m_DlgMain.m_GoodBox.GetIconTypeID ( i - 1 ) == m_IconTypeID )
				{
					m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp () ;
					return ;
				}
			}
			InsertLandR = m_DlgMain.m_GoodBox.GetInsertLandR () ;
			m_DlgMain.m_GoodBox.InsertIcon ( InsertLandR.y,
											 InsertLandR.x,
											 m_IconTypeID,
											 m_IconIndex,
											 ICON_TYPE_QUSE ) ;
			m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp () ;
			CMyShellDlg::SetQUseItemNum ( ) ;
		}
		else if ( m_PickUpDlgID == DLG_MAIN )
		{
			g_bPickUp = false ;
			InsertLandR = m_DlgMain.m_GoodBox.GetInsertLandR () ;
			m_DlgMain.m_GoodBox.InsertIcon ( InsertLandR.y,
											 InsertLandR.x,
											 m_IconTypeID,
											 m_IconIndex,
											 ICON_TYPE_QUSE ) ;
			CMyShellDlg::SetQUseItemNum ( ) ;
		}
		break ;
	case DLG_NPCBUY:
		g_bPickUp = false ;
		if ( m_PickUpDlgID == DLG_MPCGOODS )
		{
			CItem* pItem = g_objHero.GetItem ( m_IconRealID ) ;
			if ( pItem )
				g_objHero.SellItem ( pItem->GetID () ) ;
		}
		else if ( m_PickUpDlgID == DLG_NPCBUY )
		{
			InsertLandR = m_DlgMain.m_DlgNpcBuy.m_NpcBuySaleGri.GetInsertLandR () ;
			m_DlgMain.m_DlgNpcBuy.m_NpcBuySaleGri.InsertIcon ( InsertLandR.y,
															   InsertLandR.x,
															   m_IconTypeID,
															   m_IconIndex,
															   ICON_TYPE_SHOP ) ;
		}
		break ;
	case DLG_MPCGOODS:
		g_bPickUp = false ;
		if ( m_PickUpDlgID == DLG_NPCBUY )
		{
			g_objHero.BuyItem ( m_IconTypeID ) ;
			m_DlgMain.m_DlgNpcBuy.m_NpcBuySaleGri.ReSumePickUp ( ) ;
		}
		else if ( m_PickUpDlgID == DLG_MPCGOODS )
		{
			g_objHero.GetItem ( m_IconRealID ) ;
			InsertLandR = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetInsertLandR () ;
			int nIndex = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.InsertIcon( InsertLandR.y,
																		   InsertLandR.x,
																		   m_IconTypeID,
																		   m_IconIndex,
																		   ICON_TYPE_ITEM ) ;
			m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.SetIconRealID( nIndex, m_IconRealID ) ;
		}
		else if ( m_PickUpDlgID == DLG_EQUIP )
		{
			if ( !g_objHero.UnequipItem ( m_IconIndex ) )
				m_DlgMain.m_DlgMpcGoods.FlashEquip () ;
		}
		break ;
	case DLG_TRADEMPC:
		g_bPickUp = false ;
		if ( m_PickUpDlgID == DLG_MPCGOODS )
			g_objHero.AddHeroTradeItem ( g_objHero.GetItemByIndex ( m_IconIndex ) ) ;
		break ;
	case DLG_ALL:
		g_bPickUp = false ;
		m_DlgMain.m_DlgMpcGoods.SetGridContain () ;
		break ;
	case DLG_DEPOT:
	case DLG_BAG:
		if ( m_PickUpDlgID != DLG_MPCGOODS )
			break ;
		if ( g_objHero.GetPackageItemAmount () >= g_objHero.GetPackageMaxItemAmount () )
		{
			g_objGameMsg.AddMsg ( g_objGameDataSet.GetStr ( 10107 ), 2005, 0xFF0000, 0, false ) ;
			return ;
		}
		else
		{
			CItem* pItem = g_objHero.GetItemByIndex ( m_IconIndex ) ;
			if ( pItem && pItem->GetID () == m_IconRealID )
				g_objHero.CheckInItem ( pItem->GetID (), 0 ) ;
			g_bPickUp = false ;
		}
		break ;
	case DLG_MAGIC:
		{
			if ( g_bPickUp )
			{
				CPoint MousePnt ;
				CRect rect ;
				GetCursorPos ( &MousePnt ) ;
				m_DlgMain.m_GoodBox.GetWindowRect ( rect ) ;
				if ( rect.PtInRect ( MousePnt ) )
				{
					for ( int i = 1; i <= 8; i++ )
					{
						if ( m_DlgMain.m_GoodBox.GetGridAble ( CPoint ( i, 1 ) )
							&& m_DlgMain.m_GoodBox.GetIconType ( i - 1 ) == ICON_TYPE_SKILL
							&& m_DlgMain.m_GoodBox.GetIconTypeID ( i - 1 ) == m_IconTypeID )
						{
							g_bPickUp = false ;
							return ;
						}
					}
					MousePnt.x = MousePnt.x - rect.left ;
					MousePnt.y = MousePnt.y - rect.top ;
					MousePnt = m_DlgMain.m_GoodBox.GetLineAndRow ( MousePnt ) ;
					m_DlgMain.m_GoodBox.InsertIcon ( MousePnt.y,
													 MousePnt.x,
													 m_IconTypeID,
													 0,
													 ICON_TYPE_SKILL,
													 false ) ;
					g_bPickUp = false ;
					break ;
				}

				m_DlgMain.m_MagicImg.GetWindowRect ( rect ) ;
				if ( rect.PtInRect ( CPoint ( m_IconMousePnt.y, m_IconMousePnt.x ) ) )
				{
					if ( !rect.PtInRect ( MousePnt ) )
					{
						m_DlgMain.m_MagicImg.RemoveImage () ;
						m_uCurSkill = 0 ;
						m_MagicID = 0 ;
						m_XpID = 0 ;
					}
				}
				g_bPickUp = false ;
			}
		}
		break ;

	default:
		{
			int nMouseX, nMouseY;
			::MouseCheck(nMouseX, nMouseY);

			OBJID idItem = ID_NONE;
			if ( m_PickUpDlgID == DLG_MPCGOODS )
			{
				CItem* pItem = g_objHero.GetItemByIndex(m_IconIndex);
				if (pItem)
					idItem = pItem->GetID();
				g_bPickUp = false ;
			}
			g_objHero.DropItem(idItem, nMouseX, nMouseY);
		}
		break;
	}
}

void CMyShellDlg::OnIconTrade( LPARAM lParam)
{

	CPoint TradeLandR ;
	switch ( lParam )
	{
	case DLG_MAIN:
		if ( m_PickUpDlgID == DLG_MAIN )
		{
			g_bPickUp = false ;
			TradeLandR = m_DlgMain.m_GoodBox.GetInsertLandR () ;
			m_DlgMain.m_GoodBox.ChangeIcon( TradeLandR,
											m_IconTypeID,
											m_IconRealID,
											m_IconIndex,
											ICON_TYPE_QUSE ) ;
			CMyShellDlg::SetQUseItemNum ( ) ;
		}
		else if ( m_PickUpDlgID == DLG_MPCGOODS )
		{
			g_bPickUp = false ;
			TradeLandR = m_DlgMain.m_GoodBox.GetInsertLandR () ;
			m_DlgMain.m_GoodBox.ChangeIcon( TradeLandR,
											m_IconTypeID,
											m_IconRealID,
											m_IconIndex,
											ICON_TYPE_QUSE ) ;
			m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ReSumePickUp () ;
			CMyShellDlg::SetQUseItemNum ( ) ;
		}
		break ;
	case DLG_MPCGOODS:
		if ( m_PickUpDlgID == DLG_NPCBUY )
		{
			g_bPickUp = false ;
			g_objHero.BuyItem ( m_IconTypeID ) ;
			m_DlgMain.m_DlgNpcBuy.m_NpcBuySaleGri.ReSumePickUp () ;
		}
		else if ( m_PickUpDlgID == DLG_MPCGOODS )
		{
			TradeLandR = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetInsertLandR () ;
			m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.ChangeIcon( TradeLandR,
															  m_IconTypeID,
															  m_IconRealID,
															  m_IconIndex,
															  ICON_TYPE_ITEM ) ;
			m_IconRealID = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetPickUpRealID () ;
			m_IconTypeID = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetPickUpTypeID () ;
			m_IconIndex = m_DlgMain.m_DlgMpcGoods.m_MpcGoodsGri.GetPickUpIndex () ;
			m_DlgMain.m_DlgMpcGoods.SetPickUpItemID ( m_IconRealID ) ;
			m_DlgMain.m_DlgIdentify.SetPickUpItemID ( m_IconRealID ) ;
			m_DlgMain.m_DlgMountDye.SetPickUpItemID ( m_IconRealID ) ;
			m_DlgMain.m_DlgGemRepair.SetPickUpItemID ( m_IconRealID ) ;
			m_DlgMain.m_DlgImprove.SetPickUpState ( m_IconRealID ) ;
			m_DlgMain.m_DlgMpcBooth.SetPickUpState ( m_IconRealID ) ;
		}
		else if ( m_PickUpDlgID == DLG_EQUIP )
		{
			if ( !g_objHero.UnequipItem ( m_IconIndex ) )
				m_DlgMain.m_DlgMpcGoods.FlashEquip () ;
			g_bPickUp = false ;
		}
		else if ( m_PickUpDlgID == DLG_MAIN )
			g_bPickUp = false ;
		break ;
	case DLG_NPCBUY:
		if ( m_PickUpDlgID == DLG_MPCGOODS )
		{
			g_bPickUp = false ;
			CItem* pItem = g_objHero.GetItem ( m_IconRealID ) ;
			if ( pItem )
				g_objHero.SellItem ( pItem->GetID () ) ;
		}
		else if ( m_PickUpDlgID == DLG_NPCBUY )
		{
			TradeLandR = m_DlgMain.m_DlgNpcBuy.m_NpcBuySaleGri.GetInsertLandR () ;
			m_DlgMain.m_DlgNpcBuy.m_NpcBuySaleGri.ChangeIcon( TradeLandR,
															  m_IconTypeID,
															  m_IconRealID,
															  m_IconIndex,
															  ICON_TYPE_SHOP ) ;
			m_IconTypeID = m_DlgMain.m_DlgNpcBuy.m_NpcBuySaleGri.GetPickUpTypeID () ;
			m_IconIndex = m_DlgMain.m_DlgNpcBuy.m_NpcBuySaleGri.GetPickUpIndex () ;
		}
		break ;
	case DLG_DEPOT:
	case DLG_BAG:
		if ( m_PickUpDlgID != DLG_MPCGOODS )
			break ;
		if ( g_objHero.GetPackageItemAmount () >= g_objHero.GetPackageMaxItemAmount () )
		{
			g_objGameMsg.AddMsg ( g_objGameDataSet.GetStr ( 10107 ), 2005, 0xFF0000, 0, false ) ;
			return ;
		}
		else
		{
			CItem* pItem = g_objHero.GetItemByIndex ( m_IconIndex ) ;
			if ( pItem && pItem->GetID () == m_IconRealID )
				g_objHero.CheckInItem ( pItem->GetID (), 0 ) ;
			g_bPickUp = false ;
		}
		break;

	}
}

void CMyShellDlg::OnIconUse(LPARAM lParam)
{
	CItem* pItem = g_objHero.GetItemByIndex ( lParam ) ;
	if ( pItem == NULL )
		return ;
	if ( !g_objHero.TryItem ( pItem ) )
		return ;
	OBJID idType = pItem->GetTypeID () ;
	if ( idType == 2010001 || idType == 2010002 || idType == 2010003 )
	{
		m_DlgMain.m_DlgMpcGoods.m_DlgBag.SetPage ( idType % 10 ) ;
		m_DlgMain.m_DlgMpcGoods.m_DlgBag.EnableWindow ( true ) ;
		g_objHero.OpenPackage ( pItem->GetID (), 30 ) ;
		if ( m_DlgMain.m_DlgDepot.m_bShow )
			m_DlgMain.CloseCurDlg ( 1 ) ;
		return ;
	}
	if ( !g_objHero.UseItem ( pItem->GetID () ) )
		g_objGameMsg.AddMsg ( g_objGameDataSet.GetStr ( 10658 ), 2005, 0xFF0000, 0, false ) ;
	m_dwItemUsed = 1 ;
}

void CMyShellDlg::OnIconBuy(LPARAM lParam)
{
	g_objHero.BuyItem( lParam ) ;
}

void CMyShellDlg::OnIconQUse (LPARAM lParam)
{
	int nGridIndex = (BYTE)lParam ;
	int nIconTypeID = lParam >> 8 & 0xffffff ;
	switch ( m_DlgMain.m_GoodBox.GetIconType ( nGridIndex - 1 ) )
	{
	case ICON_TYPE_QUSE:
		{
			for ( int i = 0; i < g_objHero.GetItemAmount (); i++ )
			{
				CItem* pItem = g_objHero.GetItemByIndex( i ) ;
				if ( pItem && pItem->GetTypeID () == ( OBJID )nIconTypeID )
				{
					if ( !g_objHero.UseItem ( pItem->GetID () ) )
						g_objGameMsg.AddMsg ( g_objGameDataSet.GetStr ( 10658 ), 2005, 0xFF0000, 0, false ) ;
					CMyShellDlg::SetQUseItemNum () ;
					return ;
				}
			}
		}
		break ;
	case ICON_TYPE_SKILL:
		{
			if ( m_DlgMain.m_GoodBox.GetIconRealID ( nGridIndex - 1 ) == -1 )
				break ;
			char SkillType[32] ;
			m_MagicID = nIconTypeID ;
			m_uCurSkill = 1 ;
			sprintf ( SkillType, "MagicSkillType%d", m_MagicID ) ;
			m_DlgMain.m_MagicImg.InsertImage ( SkillType, 0, m_MagicID, true, 0 ) ;
		}
		break ;
	default:
		break ;
	}
}

void CMyShellDlg::FlashQUseMagic()
{
	for ( int i = 0; i < 8; i++ )
	{
		if ( m_DlgMain.m_GoodBox.GetGridAble ( CPoint ( i + 1, 1 ) )
			&& m_DlgMain.m_GoodBox.GetIconType ( i ) == ICON_TYPE_SKILL )
		{
			CMagic* pMagic = g_objHero.GetMagic ( m_DlgMain.m_GoodBox.GetIconTypeID ( i ) ) ;
			if ( pMagic != NULL )
				m_DlgMain.m_GoodBox.SetIconRealID ( i, pMagic->IsEnable () - 1 ) ;
		}
	}
}

LRESULT CMyShellDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_COMMAND )
	{
		if ( wParam == IDOK )
		{
			if ( m_bLogin )
				m_DlgMain.OnShellEnter () ;
			return true ;
		}
		if ( wParam == IDCANCEL )
		{
			if ( g_objHero.IsTradeActive () )
			{
				g_objGameMsg.AddMsg ( g_objGameDataSet.GetStr ( 10026 ), 2005, 0xFF0000, 0, false ) ;
				return true ;
			}
			if ( g_bPickUp )
				g_bPickUp = false ;
			m_DlgMain.CloseCurDlg ( 0 ) ;
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.CloseCurDlg ( 2 ) ;
			m_DlgMain.CloseCurDlg ( 3 ) ;
			return true ;
		}
		if ( wParam == ID_HELP )
			return true ;
	}
	else if ( message == WM_MY_MESSAGE )
	{
		switch ( wParam )
		{
		case CMD_FLASHITEM:
			if ( m_dwItemUsed )
			{
				m_dwItemUsed = 0 ;
				g_bPickUp = false ;
			}
			m_DlgMain.m_DlgMpcGoods.SetGridContain () ;
			CMyShellDlg::SetQUseItemNum () ;
			break ;
		case CMD_FLASHMONEY:
		case CMD_TRADHEROEMONEY:
			m_DlgMain.m_DlgTrade.SetMpcMoney () ;
			break ;
		case CMD_TRADPLAYERMONEY:
			m_DlgMain.m_DlgTrade.SetNpcMoney () ;
			break ;
		case CMD_OPENTRADE:
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.m_uCurMDlgID = DLG_TRADE ;
			m_DlgMain.m_DlgTrade.EnableWindow ( true ) ;
			if ( !m_DlgMain.m_DlgMpcGoods.m_bShow )
			{
				m_DlgMain.CloseCurDlg ( 2 ) ;
				m_DlgMain.m_DlgMpcGoods.EnableWindow ( true ) ;
				m_DlgMain.m_uCurRDlgID = DLG_MPCGOODS ;
			}
			break ;
		case CMD_TRADEOK:
			m_DlgMain.m_DlgTrade.EnableWindow ( false ) ;
			m_DlgMain.m_uCurMDlgID = -1 ;
			break ;
		case CMD_TRADEFALSE:
			if ( g_objHero.IsTradeActive () )
				g_objGameMsg.AddMsg ( g_objGameDataSet.GetStr ( 10109 ), 2005, 0xFF0000, 0, false ) ;
			m_DlgMain.m_DlgTrade.EnableWindow ( false ) ;
			m_DlgMain.m_DlgMpcGoods.SetGridContain () ;
			m_DlgMain.m_uCurMDlgID = -1 ;
			break ;
		case CMD_TRADEPLAYERITEM:
			m_DlgMain.m_DlgTrade.SetNpcGridContain () ;
			break ;
		case CMD_TRADEHEROITEM:
			m_DlgMain.m_DlgTrade.SetMpcGridContain () ;
			break ;
		case CMD_TRADEPLAYERAGREE:
			g_objGameMsg.AddMsg ( g_objGameDataSet.GetStr ( 10108 ), 2005, 0xFF0000, 0, false ) ;
			m_DlgMain.m_DlgTrade.m_TradeStaNpcAgree.InsertImage () ;
			break ;
		case CMD_TRADEPLAYERAPPLY:
			if ( m_ImgRequest.IsWindowEnabled () )
			{
				if ( m_nRequestKind != 0 )
					g_objHero.Reject ( 1 ) ;
			}
			else if ( !m_DlgMain.m_DlgTrade.m_bShow )
			{
				char szTip[32] ;
				sprintf ( szTip, "%s%s", g_objHero.GetApplyTradeName (), g_objGameDataSet.GetStr ( 10000 ) ) ;
				m_nRequestKind = 0 ;
				m_dwRequestTime = TimeGet () ;
				m_ImgRequest.SetTip ( szTip ) ;
				m_ImgRequest.EnableWindow ( true ) ;
			}
			break ;
		case CMD_FLASHPACKAGEITEM:
			m_DlgMain.m_DlgDepot.SetItem () ;
			if ( m_DlgMain.m_DlgMpcGoods.m_DlgBag.m_bShow )
				m_DlgMain.m_DlgMpcGoods.m_DlgBag.SetPackage () ;
			break ;
		case CMD_FLASHBANKMONEY:
			m_DlgMain.m_DlgDepot.SetMoney () ;
			break ;
		case CMD_TASKDIALOGOPEN:
			if ( !m_DlgTask.m_bShow )
				m_DlgTask.EnableWindow ( true ) ;
			break ;
		case CMD_FLASHFRIENDLIST:
			if ( m_DlgMain.m_DlgContact.m_DlgFriend.GetSafeHwnd () )
				m_DlgMain.m_DlgContact.m_DlgFriend.SetFriendList () ;
			break ;
		case CMD_FLASHEQUIPMENT:
			if ( m_DlgMain.m_DlgMpcGoods.GetSafeHwnd () )
				m_DlgMain.m_DlgMpcGoods.FlashEquip () ;
			if ( m_DlgMain.m_DlgQuery.m_DlgRole.GetSafeHwnd () )
				m_DlgMain.m_DlgQuery.m_DlgRole.SetRoleInfo () ;
			if ( m_DlgMain.m_DlgQuery.m_DlgAttr.GetSafeHwnd () )
				m_DlgMain.m_DlgQuery.m_DlgAttr.FlashAttr () ;
			break ;
		case CMD_FLASHTEAM:
		case CMD_FLASH_TEAM_FACE:
			m_DlgMain.m_DlgGroup.SetGroupContain () ;
			break ;
		case CMD_TEAMINVITE:
			if ( m_ImgRequest.IsWindowEnabled () )
			{
				if ( m_nRequestKind != 2 )
					g_objHero.Reject ( 2 ) ;
			}
			else
			{
				char szTip[32] ;
				sprintf ( szTip, "%s%s", g_objHero.GetTeamApplyerName (), g_objGameDataSet.GetStr ( 10003 ) ) ;
				m_nRequestKind = 2 ;
				m_dwRequestTime = TimeGet () ;
				m_ImgRequest.SetTip ( szTip ) ;
				m_ImgRequest.EnableWindow ( true ) ;
			}
			break ;
		case CMD_TEAMAPPLY:
			if ( m_ImgRequest.IsWindowEnabled () )
			{
				if ( m_nRequestKind != 1 )
					g_objHero.Reject ( 2 ) ;
			}
			else
			{
				char szTip[32] ;
				sprintf ( szTip, "%s%s", g_objHero.GetTeamApplyerName (), g_objGameDataSet.GetStr ( 10002 ) ) ;
				m_nRequestKind = 1 ;
				m_dwRequestTime = TimeGet () ;
				m_ImgRequest.SetTip ( szTip ) ;
				m_ImgRequest.EnableWindow ( true ) ;
			}
			break ;
		case CMD_CHANGEPKMODE:
			{
				m_DlgMain.m_PkChk.SetCheckValue ( g_objHero.GetPkMode () ) ;
				char strAppName[32] ;
				sprintf ( strAppName, "%sRecord", g_objHero.GetName () ) ;
				char* pstrTemp = strchr ( strAppName, '[' ) ;
				if ( pstrTemp != NULL )
					strncpy ( pstrTemp, "(", 1 ) ;
				pstrTemp = strchr ( strAppName, ']' ) ;
				if ( pstrTemp != NULL )
					strncpy ( pstrTemp, ")", 1 ) ;
				char strRecord[32] ;
				itoa ( g_objHero.GetPkMode (), strRecord, 10 ) ;
				WritePrivateProfileString ( strAppName, "PkModeRecord", strRecord, m_strOwnerIni ) ;
			}
			break ;
		case CMD_SETPKMODE:
			{
				sprintf ( m_strOwnerIni, "Log/%s/%s/Setup.ini", g_szServerName, g_objHero.GetName () ) ;
				char strAppName[32] ;
				sprintf ( strAppName, "%sRecord", g_objHero.GetName () ) ;
				char* pstrTemp = strchr ( strAppName, '[' ) ;
				if ( pstrTemp != NULL )
					strncpy ( pstrTemp, "(", 1 ) ;
				pstrTemp = strchr ( strAppName, ']' ) ;
				if ( pstrTemp != NULL )
					strncpy ( pstrTemp, ")", 1 ) ;
				for ( int i = 0; i < 8; i++ )
				{
					char strKeyName[32] ;
					sprintf ( strKeyName, "HotKey%d%d", 0, i ) ;
					g_nHotkeyValue[i] = GetPrivateProfileInt ( strAppName, strKeyName, -1, m_strOwnerIni ) ;
				}
				m_DlgMain.m_DlgSetup.m_DlgHotkey.SetChildList ( 0 ) ;
				m_nFacWordValue = GetPrivateProfileInt ( strAppName, "FacWordRecord", -1, m_strOwnerIni ) ;
				m_DlgMain.SetRecord ( m_strOwnerIni ) ;
				CMyShellDlg::SetQUseItemNum () ;
			}
			break ;
		case CMD_LEVELUP:
			if ( m_DlgMain.m_DlgQuery.m_DlgRole.GetSafeHwnd () )
				m_DlgMain.m_DlgQuery.m_DlgRole.SetRoleInfo () ;
			if ( m_DlgMain.m_DlgQuery.m_DlgAttr.GetSafeHwnd () )
				m_DlgMain.m_DlgQuery.m_DlgAttr.FlashAttr () ;
			if ( m_DlgMain.m_DlgMpcGoods.GetSafeHwnd () )
				m_DlgMain.m_DlgMpcGoods.SetGridContain () ;
			m_dwUplevTime = TimeGet () ;
			m_ImgUplev.SetTip ( ( char* )g_objGameDataSet.GetStr ( 10662 ) ) ;
			m_ImgUplev.EnableWindow ( true ) ;
			break ;
		case CMD_FLASHCHATLOGFILELIST:
			m_DlgLog.SetLog ( 0 ) ;
			break ;
		case CMD_FLASHCURRENTCHATLOGLINELIST:
			if ( !m_DlgLog.IsWindowVisible () )
			{
				if ( m_DlgLog.m_bFirst )
				{
					m_DlgLog.SetLog ( 1 ) ;
					m_DlgLog.m_bFirst = false ;
				}
			}
			else
				m_DlgLog.SetLog ( 1 ) ;
			break ;
		case CMD_FLASH_MAGIC:
			if ( m_DlgMain.m_DlgSkill.GetSafeHwnd () )
			{
				m_DlgMain.m_DlgSkill.SetMagicSkill () ;
				m_DlgMain.m_DlgSkill.SetMagicExp () ;
			}
			break ;
		case CMD_FLASH_MAGIC_EXP:
			if ( m_DlgMain.m_DlgSkill.GetSafeHwnd () )
				m_DlgMain.m_DlgSkill.SetMagicExp () ;
			break ;
		case CMD_SYNDICATE_APPLY:
			{
				CPlayer* pPlayer = g_objPlayerSet.GetPlayer ( g_objHero.GetLastSyndicateApplyID () ) ;
				if ( pPlayer != NULL && !m_ImgRequest.IsWindowEnabled () )
				{
					char szTip[32] ;
					sprintf ( szTip, "%s%s", pPlayer->GetName (), g_objGameDataSet.GetStr ( 10004 ) ) ;
					m_nRequestKind = 3 ;
					m_dwRequestTime = TimeGet () ;
					m_ImgRequest.SetTip ( szTip ) ;
					m_ImgRequest.EnableWindow ( true ) ;
				}
			}
			break ;
		case CMD_SYNDICATE_INVITE:
			{
				char strName[32] ;
				strcpy ( strName, g_objPlayerSet.GetSyndicateName ( g_objHero.GetLastSyndicateID () ) ) ;
				m_DlgConfirm.SetConfirmDlg ( 4, strName, 0 ) ;
			}
			break ;
		case CMD_FLASH_SYNDICATE:
			if ( m_DlgMain.m_DlgContact.m_DlgKnightage.GetSafeHwnd () )
				m_DlgMain.m_DlgContact.m_DlgKnightage.FlashKnightage () ;
			if ( g_objHero.GetSyndicateRank () )
			{
				if ( m_DlgMain.m_DlgQuery.m_DlgRole.GetSafeHwnd () )
					m_DlgMain.m_DlgQuery.m_DlgRole.SetRoleInfo () ;
				if ( m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgBasic.GetSafeHwnd () )
					m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgBasic.FlashInfo () ;
				if ( m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgSub.GetSafeHwnd () )
					m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgSub.FlashInfo () ;
			}
			break ;
		case CMD_XPFULL:
			if ( !g_objHero.IsDead () )
				m_DlgMain.OnXpFull () ;
			break ;
		case CMD_XPEMPTY:
			{
				m_DlgMain.m_DlgXp.ShowWindow ( SW_HIDE ) ;
				m_uCurSkill = 1 ;
				char SkillType[32] ;
				if ( m_MagicID == 0 )
				{
					sprintf ( SkillType, "Magic%d", 0 ) ;
					m_DlgMain.m_MagicImg.InsertImage ( SkillType, 0, 0, true, 0 ) ;
				}
				else
				{
					sprintf ( SkillType, "MagicSkillType%d", m_MagicID ) ;
					m_DlgMain.m_MagicImg.InsertImage ( SkillType, 0, m_MagicID, true, 0 ) ;
				}
			}
			break ;
		case CMD_XPCHANGE:
			if ( g_objHero.GetXP () < 100 )
				m_DlgMain.PlayXp () ;
			break ;
		case CMD_QUERYFRIEND_OK:
			m_DlgMain.m_DlgContact.m_DlgFriend.SetFriendInfo () ;
			break ;
		case CMD_QUERYFRIEND_TIMEOUT:
			CMyShellDlg::MessageBox ( CMyShellApp::StringChange ( g_objGameDataSet.GetStr ( 10110 ) ), g_objGameDataSet.GetStr ( 10117 ), MB_ICONERROR ) ;
			break ;
		case CMD_FLASH_SYNDICATE_WORD:
			if ( m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgArmy.GetSafeHwnd () )
				m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgArmy.FlashWord () ;
			break ;
		case CMD_REBORN:
		case CMD_GHOST_END:
			m_DlgMain.HeroReborn () ;
			break ;
		case CMD_FRIEND_APPLY:
			if ( m_ImgRequest.IsWindowEnabled () )
			{
				if ( m_nRequestKind != 0x1B )
					g_objHero.Reject ( 0 ) ;
			}
			else
			{
				char szTip[32] ;
				sprintf ( szTip, "%s%s", g_objHero.GetFriendLastApplyInfo (), g_objGameDataSet.GetStr ( 10033 ) ) ;
				m_nRequestKind = 0x1B ;
				m_dwRequestTime = TimeGet () ;
				m_ImgRequest.SetTip ( szTip ) ;
				m_ImgRequest.EnableWindow ( true ) ;
			}
			break ;
		case CMD_GHOST_BEGIN:
			m_DlgMain.HeroDie () ;
			break ;
		case CMD_FLASH_LEAVE_WORD:
			m_DlgMain.m_DlgMsgReceive.SetReceiveMsg () ;
			break ;
		case CMD_NEW_LEAVE_WORD:
			if ( !m_DlgMain.m_bLevRead )
				m_DlgMain.m_bLevRead = true ;
			break ;
		case CMD_FLASH_BOOTH_ITEM:
		case CMD_FLASH_BOOTHMANAGER_ITEM:
			m_DlgMain.m_DlgMpcBooth.SetMpcBooth () ;
			break ;
		case CMD_FLASH_BULLETIN_LIST:
			if ( m_DlgMain.m_DlgLevWord.m_bShow )
				m_DlgMain.m_DlgLevWord.SetLevWordList () ;
			break ;
		case CMD_FLASH_BULLETIN_NOTE:
			if ( m_DlgMain.m_DlgLevWord.m_bShow )
				m_DlgMain.m_DlgLevWord.SetLevWordNote () ;
			break ;
		case CMD_OPEN_PLACE_STATUARY_DIALOG:
			if ( !m_DlgMain.m_DlgEffigy.m_bShow )
				m_DlgMain.OpenEffigy () ;
			break ;
		case CMD_COURT:
			m_uCmd = CMD_MPCCOURT ;
			break ;
		case CMD_BECOURT:
			{
				CPlayer* pPlayer = g_objPlayerSet.GetPlayer ( ( OBJID )lParam ) ;
				if ( pPlayer != NULL )
					m_DlgConfirm.SetConfirmDlg ( MPCCOURT_CONFIRM, pPlayer->GetName (), lParam ) ;
			}
			break ;
		case CMD_OPEN_PLACE_NPC_INFO_DIALOG:
			m_uCmd = CMD_LAY ;
			break ;
		case CMD_OPEN_PLACE_NPC_MODIFY_DIALOG:
			if ( !m_DlgMain.m_DlgLay.m_bShow )
				m_DlgMain.OpenLay () ;
			break ;
		case CMD_OPEN_FLASH_SYN_MEMBER:
			m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgMember.SetMemberList () ;
			break ;
		case CMD_OPEN_FLASH_SYN_MEMBER_INFO:
			m_DlgMain.m_DlgContact.m_DlgKnightage.m_DlgMember.SetMemberInfo () ;
			break ;
		case CMD_FLASH_MAGIC_STATUS:
			{
				CMagic* pMagic = g_objHero.GetMagic ( m_MagicID ) ;
				if ( pMagic != NULL )
				{
					if ( !pMagic->IsEnable () )
					{
						m_DlgMain.m_MagicImg.RemoveImage () ;
						m_DisMagicID = m_MagicID ;
						m_MagicID = 0 ;
					}
					else
					{
						char SkillType[32] ;
						sprintf ( SkillType, "MagicSkillType%d", m_MagicID ) ;
						m_DlgMain.m_MagicImg.InsertImage ( SkillType, 0, m_MagicID, false, 0 ) ;
					}
				}
				if ( m_DisMagicID != 0 )
				{
					pMagic = g_objHero.GetMagic ( m_DisMagicID ) ;
					if ( pMagic != NULL && pMagic->IsEnable () )
					{
						char SkillType[32] ;
						sprintf ( SkillType, "MagicSkillType%d", m_DisMagicID ) ;
						m_DlgMain.m_MagicImg.InsertImage ( SkillType, 0, m_DisMagicID, true, 0 ) ;
						m_MagicID = m_DisMagicID ;
						m_DisMagicID = 0 ;
					}
				}
				if ( m_DlgMain.m_DlgMagic.m_bShow )
					m_DlgMain.m_DlgMagic.InitMagicDialog () ;
				if ( m_DlgMain.m_DlgSkill.GetSafeHwnd () )
					m_DlgMain.m_DlgSkill.SetMagicSkill () ;
				CMyShellDlg::FlashQUseMagic () ;
			}
			break ;
		case CMD_FLASH_OTHERPLAYER_EQUIPMENT:
			if ( m_DlgMain.m_uCurRDlgID != DLG_NPCEQUIP )
				m_DlgMain.CloseCurDlg ( 2 ) ;
			m_DlgMain.m_uCurRDlgID = DLG_NPCEQUIP ;
			if ( !m_DlgMain.m_DlgNpcEquip.m_bShow )
				m_DlgMain.m_DlgNpcEquip.EnableWindow ( true ) ;
			m_DlgMain.m_DlgNpcEquip.SetNpcEquip () ;
			break ;
		case CMD_OPEN_ABORT_TRANSFORM_DLG:
			m_DlgMain.m_DlgXp.SetTransform ( true ) ;
			break ;
		case CMD_CLOSE_ABORT_TRANSFORM_DLG:
			m_DlgMain.m_DlgXp.SetTransform ( false ) ;
			break ;
		case CMD_DICE_JOIN:
			m_DlgMain.OpenDice ( true ) ;
			break ;
		case CMD_DICE_QUIT:
			m_DlgMain.OpenDice ( false ) ;
			break ;
		case CMD_DICE_FLASH_PLAYERLIST:
			m_DlgMain.m_DlgDiceList.SetDiceList () ;
			break ;
		case CMD_DICE_FLASH_ANTES:
			m_DlgMain.m_DlgDice.SetAntes () ;
			break ;
		case CMD_FLASHENEMYLIST:
			if ( m_DlgMain.m_DlgContact.m_DlgEnemy.GetSafeHwnd () )
				m_DlgMain.m_DlgContact.m_DlgEnemy.SetEnemyList () ;
			break ;
		case CMD_QUERYENEMY_OK:
			m_DlgMain.m_DlgContact.m_DlgEnemy.SetEnemyInfo () ;
			break ;
		case CMD_QUERYENEMY_TIMEOUT:
			CMyShellDlg::MessageBox ( CMyShellApp::StringChange ( g_objGameDataSet.GetStr ( 10399 ) ), g_objGameDataSet.GetStr ( 10117 ), MB_ICONERROR ) ;
			break ;
		case CMD_RESET:
			m_DlgMain.CloseCurDlg ( 0 ) ;
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.CloseCurDlg ( 2 ) ;
			m_DlgMain.CloseCurDlg ( 3 ) ;
			if ( m_DlgConfirm.m_bShow )
				m_DlgConfirm.EnableWindow ( false ) ;
			break ;
		case CMD_RESOURCE_LOSE:
			m_DlgMain.m_DlgSetup.OnResourceLose () ;
			m_DlgConfirm.SetConfirmDlg ( RESOURCE_CONFIRM, NULL, 0 ) ;
			break ;
		case CMD_ACTION_MESSAGEBOX:
			m_DlgConfirm.SetConfirmDlg ( ACTION_CONFIRM, g_objHero.GetActionMessage (), 0 ) ;
			break ;
		case ::CMD_NORMAL + 87:
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.m_DlgIdentify.EnableWindow ( true ) ;
			m_DlgMain.m_uCurMDlgID = DLG_IDENTIFY ;
			if ( !m_DlgMain.m_DlgMpcGoods.m_bShow )
			{
				m_DlgMain.m_DlgMpcGoods.EnableWindow ( true ) ;
				m_DlgMain.m_uCurRDlgID = DLG_MPCGOODS ;
			}
			break ;
		case CMD_FRIEND_ACCEPT:
			m_DlgConfirm.SetConfirmDlg ( FRIENDADDSUC_CONFIRM, g_objHero.GetFriendLastAcceptInfo (), 0 ) ;
			break ;
		case ::CMD_NORMAL + 89:
			if ( !m_DlgMain.m_DlgEmblemBuy.m_bShow )
			{
				m_DlgMain.CloseCurDlg ( 1 ) ;
				m_DlgMain.m_DlgEmblemBuy.SetEmblemBuy () ;
				m_DlgMain.m_DlgEmblemBuy.EnableWindow ( true ) ;
				m_DlgMain.m_uCurMDlgID = DLG_EMBLEMBUY ;
			}
			break ;
		case ::CMD_NORMAL + 91:
			m_DlgMain.OpenNpcShop ( 1, g_objHero.GetLastDialogPara () ) ;
			break ;
		case ::CMD_NORMAL + 92:
			m_DlgMain.OpenDepot ( 3, g_objHero.GetLastDialogPara () ) ;
			break ;
		case ::CMD_NORMAL + 93:
			m_DlgMain.OpenImprove () ;
			break ;
		case ::CMD_NORMAL + 94:
			if ( m_DlgMain.m_DlgQuery.m_DlgMedal.GetSafeHwnd () )
				m_DlgMain.m_DlgQuery.m_DlgMedal.ShowMedal () ;
			break ;
		case ::CMD_NORMAL + 96:
			if ( !m_ImgRequest.IsWindowEnabled () )
			{
				char szTip[32] ;
				sprintf ( szTip, "%s%s", g_objPlayerSet.GetSyndicateName ( g_objHero.GetLastSynAlly () ), g_objGameDataSet.GetStr ( 10588 ) ) ;
				m_nRequestKind = 0x1F ;
				m_dwRequestTime = TimeGet () ;
				m_ImgRequest.SetTip ( szTip ) ;
				m_ImgRequest.EnableWindow ( true ) ;
			}
			break ;
		case ::CMD_NORMAL + 98:
			g_objHero.QuitTrade () ;
			break ;
		case ::CMD_NORMAL + 99:
			m_DlgTask.OnBtnClose () ;
			break ;
		case ::CMD_NORMAL + 100:
			if ( m_DlgMain.m_DlgContact.m_DlgTeacher.GetSafeHwnd () )
				m_DlgMain.m_DlgContact.m_DlgTeacher.FlashPerson () ;
			break ;
		case ::CMD_NORMAL + 101:
			if ( m_DlgMain.m_DlgContact.m_DlgTeacher.GetSafeHwnd () )
				m_DlgMain.m_DlgContact.m_DlgTeacher.FlashHeads () ;
			break ;
		case ::CMD_NORMAL + 102:
			if ( !m_ImgRequest.IsWindowEnabled () )
			{
				char szTip[32] ;
				sprintf ( szTip, "%s%s", g_objHero.GetTeacherName (), g_objGameDataSet.GetStr ( 10661 ) ) ;
				m_nRequestKind = 0x2A ;
				m_dwRequestTime = TimeGet () ;
				m_ImgRequest.SetTip ( szTip ) ;
				m_ImgRequest.EnableWindow ( true ) ;
			}
			break ;
		case ::CMD_NORMAL + 103:
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.m_DlgMountDye.EnableWindow ( true ) ;
			m_DlgMain.m_uCurMDlgID = DLG_MOUNTDYE ;
			if ( !m_DlgMain.m_DlgMpcGoods.m_bShow )
			{
				m_DlgMain.m_DlgMpcGoods.EnableWindow ( true ) ;
				m_DlgMain.m_uCurRDlgID = DLG_MPCGOODS ;
			}
			break ;
		case ::CMD_NORMAL + 104:
			m_DlgMain.CloseCurDlg ( 1 ) ;
			m_DlgMain.m_DlgGemRepair.EnableWindow ( true ) ;
			m_DlgMain.m_uCurMDlgID = DLG_GEMREPAIR ;
			if ( !m_DlgMain.m_DlgMpcGoods.m_bShow )
			{
				m_DlgMain.m_DlgMpcGoods.EnableWindow ( true ) ;
				m_DlgMain.m_uCurRDlgID = DLG_MPCGOODS ;
			}
			break ;
		case ::CMD_NORMAL + 105:
			m_DlgMain.m_DlgNpcBuy.EnableWindow ( false ) ;
			m_DlgMain.m_DlgNpcBuy.CloseShop () ;
			m_DlgMain.m_uCurMDlgID = -1 ;
			m_bIconFix = false ;
			if ( m_DlgMain.m_DlgMpcGoods.m_bShow )
				m_DlgMain.m_DlgMpcGoods.EnableWindow ( false ) ;
			if ( g_bPickUp && m_PickUpDlgID == DLG_NPCBUY )
			{
				CMyShellDlg::OnIconDrop ( DLG_ALL ) ;
				g_bPickUp = false ;
			}
			m_DlgMain.m_DlgMpcGoods.SetGridContain () ;
			break ;
		default:
			break ;
		}
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

void CMyShellDlg::OnMpcGoodsClose()
{
	m_DlgMain.m_DlgMpcGoods.EnableWindow ( false ) ;
}

void CMyShellDlg::OnExit( UINT uType )
{
	if ( uType == 1 )
	{
		CMyShellDlg::RealExit () ;
		return ;
	}
	m_bExit = true ;
	if ( m_bLogin )
	{
		if ( m_DlgConfirm.m_bShow )
		{
			m_DlgConfirm.EnableWindow ( false ) ;
			return ;
		}
	}
	else
	{
		if ( m_DlgLogin.m_bShow )
			m_DlgLogin.EnableWindow ( false ) ;
		else if ( m_DlgRoleCreate.m_bShow )
			m_DlgRoleCreate.EnableWindow ( false ) ;
	}
	DXPlaySound ( "Sound/exit.wav" ) ;
	m_DlgConfirm.SetConfirmDlg ( EXIT_CONFIRM, NULL, 0 ) ;
}

void CMyShellDlg::RealExit()
{
	CMyShellDlg::KillTimer ( 1 ) ;
	if ( m_nScreenMode == 1 )
		ChangeDisplaySettings( &m_OldDeviceMode,
							   0 ) ;
	if ( m_pGameFont )
		m_pGameFont->DeleteObject () ;
	if ( m_hCursorHand )
		::DeleteObject ( m_hCursorHand ) ;
	if ( m_hCursorPk )
		::DeleteObject ( m_hCursorPk ) ;
	if ( m_hCursorFriend )
		::DeleteObject ( m_hCursorFriend ) ;
	if ( m_hCursorPoint )
		::DeleteObject ( m_hCursorPoint ) ;
	if ( m_hCursorNpc )
		::DeleteObject ( m_hCursorNpc ) ;

#ifndef _SOUND_DISABLE
	DXDestroy() ;
#endif
	gpDlgMain = NULL ;
	gpDlgShell = NULL ;

	if ( m_bLogin )
	{
		char strAppName[32] ;
		sprintf ( strAppName, "%sRecord", g_objHero.GetName () ) ;

		char* pstrTemp = strchr ( strAppName, '[' ) ;
		if ( pstrTemp != NULL )
		{
			strncpy ( pstrTemp, "(", 1 ) ;
			pstrTemp = NULL ;
		}
		pstrTemp = strchr ( strAppName, ']' ) ;
		if ( pstrTemp != NULL )
		{
			strncpy ( pstrTemp, ")", 1 ) ;
			pstrTemp = NULL ;
		}

		char strRecord[8] ;

		itoa ( m_DlgLog.m_LogRecord.GetCheck (), strRecord, 10 ) ;
		WritePrivateProfileString ( strAppName, "LogRecord", strRecord, m_strOwnerIni ) ;
	}
	CMyShellDlg::EndDialog ( 0 ) ;
	::PostQuitMessage( WM_QUIT ) ;
	return ;
}

void CMyShellDlg::DropMapItem(int nPosx, int nPosy)
{
	CItem* pItem = g_objHero.GetItemByIndex ( m_IconIndex ) ;
	if ( pItem )
	{
		OBJID idType = pItem->GetTypeID () ;
		if ( ( idType >= 700000 && idType <= 700100 && idType % 10 > 1 )
			|| ( idType / 100000 < 10 && idType % 10 >= 7 )
			|| ( pItem->GetSort () == 9 && pItem->GetSubType () == 10000 )
			|| pItem->GetMonopoly () == 2 || pItem->GetMonopoly () == 3
			|| idType == 1088002 || idType == 1088001 || idType == 1088000 )
		{
			m_nDropIndex = m_IconIndex ;
			m_DropPnt = CPoint ( nPosx, nPosy ) ;
			m_DlgConfirm.SetConfirmDlg ( 16, NULL, 0 ) ;
		}
		else
		{
			pItem = g_objHero.GetItemByIndex ( m_IconIndex ) ;
			if ( !g_objHero.DropItem ( pItem->GetID (), nPosx, nPosy	) )
			{
				CMyShellDlg::WindowProc ( WM_MY_MESSAGE, CMD_FLASHITEM, NULL ) ;
			}
		}
	}
	CMyShellDlg::OnIconDrop ( DLG_ALL ) ;
}

void CMyShellDlg::PickMapItem(OBJID ItemID, int nPosx, int nPosy)
{
	g_objHero.PickUpItem ( ItemID, nPosx, nPosy ) ;
}


void CMyShellDlg::ShowHelpDlg(LPARAM lParam)
{
	switch ( lParam )
	{
	case 4:
		m_DlgMain.m_DlgSetup.m_DlgHelp.SetHelpText ( 4 ) ;
		break ;
	case 8:
		m_DlgMain.m_DlgSetup.m_DlgHelp.SetHelpText ( 6 ) ;
		break ;
	case 13:
		m_DlgMain.m_DlgSetup.m_DlgHelp.SetHelpText ( 5 ) ;
		break ;
	case 18:
		m_DlgMain.m_DlgSetup.m_DlgHelp.SetHelpText ( 7 ) ;
		break ;
	case 45:
		m_DlgMain.m_DlgSetup.m_DlgHelp.SetHelpText ( 8 ) ;
		break ;
	}
	if ( !m_DlgMain.m_DlgSetup.m_bShow )
		m_DlgMain.OnMainSetup () ;
	m_DlgMain.m_DlgSetup.OnSetupBtnHelp () ;
}

void CMyShellDlg::SetQUseItemNum()
{
	for ( int i = 1; i <= 8; i++ )
	{
		if ( m_DlgMain.m_GoodBox.GetGridAble ( CPoint ( i, 1 ) ) )
		{
			if ( m_DlgMain.m_GoodBox.GetIconType ( i - 1 ) != ICON_TYPE_QUSE )
				continue ;
			DWORD dwTypeID = m_DlgMain.m_GoodBox.GetIconTypeID ( i - 1 ) ;
			int nItemNum = 0 ;
			for ( int j = 0; j < g_objHero.GetItemAmount (); j++ )
			{
				CItem * pItem = g_objHero.GetItemByIndex( j ) ;
				if ( pItem != NULL && pItem->GetTypeID () == dwTypeID )
				{
					if ( pItem->GetSort () == ITEMSORT_EXPEND )
						nItemNum += pItem->GetAmount () ;
					else
						nItemNum++ ;
				}
			}
			if ( nItemNum == 0 )
				m_DlgMain.m_GoodBox.RemoveIcon ( 1, i ) ;
			else
				m_DlgMain.m_GoodBox.SetIconNum ( i - 1, nItemNum ) ;
		}
	}
}

void CMyShellDlg::SetScreenMode(BYTE btType, BOOL bBegin)
{
	switch ( btType )
	{
	case 0:
		if ( m_nScreenMode == 2 || m_nScreenMode == 3 )
		{
			if ( CMyShellDlg::MessageBox ( g_objGameDataSet.GetStr ( 10112 ), g_objGameDataSet.GetStr ( 10116 ), MB_YESNO ) == IDYES )
			{
				WritePrivateProfileString ( "ScreenMode", "ScreenModeRecord", "0", g_strSetupIni ) ;
				CMyShellDlg::OnExit( 1 ) ;
				return ;
			}
			else
				return ;
		}
		m_nScreenMode = btType ;
		if ( ( m_OldDeviceMode.dmBitsPerPel != 16 ||
				 m_OldDeviceMode.dmPelsWidth != 800 ||
					m_OldDeviceMode.dmPelsHeight != 600 ) &&
						!bBegin )
			ChangeDisplaySettings( &m_OldDeviceMode,
								   0) ;

		WritePrivateProfileString ( "ScreenMode", "ScreenModeRecord", "0", g_strSetupIni ) ;
		break ;
	case 1:
		{
		if ( m_nScreenMode == 2 || m_nScreenMode == 3 )
			{
			if ( CMyShellDlg::MessageBox ( g_objGameDataSet.GetStr ( 10112 ), g_objGameDataSet.GetStr ( 10116 ), MB_YESNO ) == IDYES )
			{
				WritePrivateProfileString ( "ScreenMode", "ScreenModeRecord", "1", g_strSetupIni ) ;
				CMyShellDlg::OnExit( 1 ) ;
				return ;
			}
			else
				return ;
		}
		m_nScreenMode = btType ;
		EnumDisplaySettings( NULL,
							 ENUM_CURRENT_SETTINGS,
							 &m_OldDeviceMode ) ;
		if ( m_OldDeviceMode.dmBitsPerPel != 16 ||
				m_OldDeviceMode.dmPelsWidth != 800 ||
					m_OldDeviceMode.dmPelsHeight != 600 )
		{
			DEVMODE ChangeMode ;
			ChangeMode = m_OldDeviceMode ;
			ChangeMode.dmBitsPerPel = 16 ;
			ChangeMode.dmPelsWidth  = 800 ;
			ChangeMode.dmPelsHeight = 600 ;
			ChangeDisplaySettings( &ChangeMode,
								   0 ) ;
		}
		WritePrivateProfileString ( "ScreenMode", "ScreenModeRecord", "1", g_strSetupIni ) ;
		}
		break ;
	case 2:
		if ( m_nScreenMode == 0 || m_nScreenMode == 1 )
		{
			if ( m_nScreenMode == 1 )
			{
				if ( m_OldDeviceMode.dmPelsWidth < 1024 || m_OldDeviceMode.dmPelsHeight < 768 )
				{
					AfxMessageBox ( CMyShellApp::StringChange ( g_objGameDataSet.GetStr ( 10113 ) ) ) ;
					return ;
				}
			}
			else
			{
				DEVMODE CurrentMode ;
				EnumDisplaySettings( NULL,
									 ENUM_CURRENT_SETTINGS,
									 &CurrentMode ) ;
				if ( CurrentMode.dmPelsWidth < 1024 || CurrentMode.dmPelsHeight < 768 )
				{
					AfxMessageBox ( CMyShellApp::StringChange ( g_objGameDataSet.GetStr ( 10113 ) ) ) ;
					return ;
				}
			}
			if ( CMyShellDlg::MessageBox ( g_objGameDataSet.GetStr ( 10112 ), g_objGameDataSet.GetStr ( 10116 ), MB_YESNO ) == IDYES )
			{
				WritePrivateProfileString ( "ScreenMode", "ScreenModeRecord", "2", g_strSetupIni ) ;
				CMyShellDlg::OnExit( 1 ) ;
				return ;
			}
			else
				return ;
		}
		{
		DEVMODE CurrentMode ;
		EnumDisplaySettings( NULL,
							 ENUM_CURRENT_SETTINGS,
							 &CurrentMode ) ;
		if ( CurrentMode.dmPelsWidth < 1024 || CurrentMode.dmPelsHeight < 768 )
		{
			AfxMessageBox ( CMyShellApp::StringChange ( g_objGameDataSet.GetStr ( 10113 ) ) ) ;
			_SCR_WIDTH = 800 ;
			_SCR_WIDTH = 600 ;
			return ;
		}
		m_nScreenMode = btType ;

		if ( ( m_OldDeviceMode.dmBitsPerPel != 16 ||
				  m_OldDeviceMode.dmPelsWidth != 1024 ||
					m_OldDeviceMode.dmPelsHeight != 768 ) &&
						!bBegin )
			ChangeDisplaySettings( &m_OldDeviceMode,
								   0) ;

		WritePrivateProfileString ( "ScreenMode", "ScreenModeRecord", "2", g_strSetupIni ) ;
		}
		break ;
	case 3:
		{
		if ( m_nScreenMode == 0 || m_nScreenMode == 1 )
		{
			if ( m_nScreenMode == 1 )
			{
				if ( m_OldDeviceMode.dmPelsWidth < 1024 || m_OldDeviceMode.dmPelsHeight < 768 )
				{
					AfxMessageBox ( CMyShellApp::StringChange ( g_objGameDataSet.GetStr ( 10113 ) ) ) ;
					return ;
				}
			}
			else
			{
				DEVMODE CurrentMode ;
				EnumDisplaySettings( NULL,
									 ENUM_CURRENT_SETTINGS,
									 &CurrentMode ) ;
				if ( CurrentMode.dmPelsWidth < 1024 || CurrentMode.dmPelsHeight < 768 )
				{
					AfxMessageBox ( CMyShellApp::StringChange ( g_objGameDataSet.GetStr ( 10113 ) ) ) ;
					return ;
				}
			}
			if ( CMyShellDlg::MessageBox ( g_objGameDataSet.GetStr ( 10112 ), g_objGameDataSet.GetStr ( 10116 ), MB_YESNO ) == IDYES )
			{
				WritePrivateProfileString ( "ScreenMode", "ScreenModeRecord", "3", g_strSetupIni ) ;
				CMyShellDlg::OnExit( 1 ) ;
				return ;
			}
			else
				return ;
		}
		DEVMODE CurrentMode ;
		EnumDisplaySettings( NULL,
							 ENUM_CURRENT_SETTINGS,
							 &CurrentMode ) ;
		if ( CurrentMode.dmPelsWidth < 1024 || CurrentMode.dmPelsHeight < 768 )
		{
			AfxMessageBox ( CMyShellApp::StringChange ( g_objGameDataSet.GetStr ( 10113 ) ) ) ;
			_SCR_WIDTH = 800 ;
			_SCR_WIDTH = 600 ;
			return ;
		}
		m_nScreenMode = btType ;
		EnumDisplaySettings( NULL,
							 ENUM_CURRENT_SETTINGS,
							 &m_OldDeviceMode ) ;
		if ( m_OldDeviceMode.dmBitsPerPel != 16 ||
				m_OldDeviceMode.dmPelsWidth != 1024 ||
					m_OldDeviceMode.dmPelsHeight != 768 )
		{
			DEVMODE ChangeMode ;
			ChangeMode = m_OldDeviceMode ;
			ChangeMode.dmBitsPerPel = 16 ;
			ChangeMode.dmPelsWidth  = 1024 ;
			ChangeMode.dmPelsHeight = 768 ;
			ChangeDisplaySettings( &ChangeMode,
								   0 ) ;
		}
		WritePrivateProfileString ( "ScreenMode", "ScreenModeRecord", "3", g_strSetupIni ) ;
		}
		break ;
	}
}

void CMyShellDlg::OnRButtonDown(UINT nFlags, CPoint point)
{
	if ( m_bLbuttonHold )
		m_bLbuttonHold = false ;

	MouseSet(point.x, point.y, 1);

	if (_STATUS_WAITING == g_uStatus)
		return;

	if ( m_uCmd == CMD_LAY )
		g_objHero.DelMousePlayer () ;

	if ( m_uCmd != CMD_NORMAL )
	{
		if ( m_uCmd == CMD_NPCEQUIP )
			m_DlgMain.m_StandChk.SetCheckValue ( 0 ) ;
		m_uCmd = CMD_NORMAL ;
		return ;
	}

	if ( m_bIconFix )
	{
		m_bIconFix = false ;
		return ;
	}

	if ( g_objHero.IsDead () )
		return ;

	if ( m_uCurSkill == 1 )
	{
		CMagic* pMagic = NULL ;
		if ( m_MagicID != 0 )
			pMagic = g_objHero.GetMagic ( m_MagicID ) ;
		if ( pMagic != NULL )
		{
			if ( pMagic->TestTarget ( 4 ) )
			{
				CMyPos posTarget ;
				g_objGameMap.Screen2Cell ( point.x, point.y, posTarget.x, posTarget.y ) ;
				if ( !g_objHero.IsMiner () )
				{
					g_objHero.MagicAttack ( m_MagicID, posTarget ) ;
					return ;
				}
			}
			else
			{
				CPlayer* pPlayer = NULL ;
				if ( pMagic->TestTarget ( 1 ) )
					pPlayer = g_objPlayerSet.GetFocusPlayer ( PLAYER_INCLUDESELF ) ;
				else if ( pMagic->TestTarget ( 2 ) )
					pPlayer = &g_objHero ;
				else
				{
					DWORD dwFlag = PLAYER_NORMAL ;
					if ( pMagic->GetIDType () == 1100 || pMagic->GetIDType () == 1050 )
						dwFlag = PLAYER_INCLUDEDEAD ;
					if ( pMagic->m_infoMagicType.dwCrime == 1 )
						dwFlag |= PLAYER_MONSTERPRI ;
					else
						dwFlag |= PLAYER_PLAYERPRI ;
					pPlayer = g_objPlayerSet.GetFocusPlayer ( dwFlag ) ;
				}
				if ( pPlayer != NULL && pPlayer->GetRoleType () != _ROLE_SHOPKEEPER_NPC && pPlayer->GetRoleType () != _ROLE_TASK_NPC
					&& pPlayer->GetRoleType () != _ROLE_STORAGE_NPC && pPlayer->GetRoleType () != _ROLE_TRUNCK_NPC )
				{
					if ( pPlayer->GetID () != g_objHero.GetID () && pPlayer->IsNpc ()
						&& !pMagic->TestTarget ( 1 ) && !pMagic->TestTarget ( 2 ) )
					{
						m_bAutoMagicAtk = true ;
						m_AutoMagicID = m_MagicID ;
						m_AutoTargetID = pPlayer->GetID () ;
					}
					if ( nFlags & MK_CONTROL )
						g_objHero.MagicAttack ( m_MagicID, pPlayer->GetID (), true ) ;
					else
						g_objHero.MagicAttack ( m_MagicID, pPlayer->GetID (), false ) ;
					CDialog::OnRButtonDown(nFlags, point);
					return ;
				}
			}
		}
	}
	else if ( m_uCurSkill == 2 )
	{
		CPlayer* pPlayer = g_objPlayerSet.GetFocusPlayer ( PLAYER_INCLUDEDEAD ) ;
		if ( pPlayer != NULL && pPlayer->GetRoleType () != _ROLE_SHOPKEEPER_NPC && pPlayer->GetRoleType () != _ROLE_TASK_NPC
			&& pPlayer->GetRoleType () != _ROLE_STORAGE_NPC && pPlayer->GetRoleType () != _ROLE_TRUNCK_NPC )
		{
			g_objHero.MagicAttack ( m_XpID, pPlayer->GetID (), false ) ;
			CDialog::OnRButtonDown(nFlags, point);
			return ;
		}
	}

	if ( g_objHero.IsMiner () )
	{
		g_objHero.Mine () ;
		return ;
	}
	CDialog::OnRButtonDown(nFlags, point);
}

void CMyShellDlg::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);
}

void CMyShellDlg::MoveDlg()
{
	CPoint MousePnt ;
	CRect rect ;
	m_DlgTitleBar.GetWindowRect ( rect ) ;
	::GetCursorPos ( &MousePnt ) ;
	if ( !rect.PtInRect ( MousePnt ) )
	{
		m_bDlgMove = false ;
		return ;
	}
	MousePnt = m_DlgTitleBar.GetOffset () ;
	CMyShellDlg::GetParent()->MoveWindow ( m_InitDlgRect.left + MousePnt.x,
										   m_InitDlgRect.top + MousePnt.y,
										   m_InitDlgRect.Width (),
										   m_InitDlgRect.Height () ) ;
}

BOOL CMyShellDlg::ProcessHotkey(int nKey)
{
	int nMod = 0 ;
	BYTE btState[256] ;
	GetKeyboardState ( btState ) ;
	if ( btState[VK_MENU] >> 7 )
		nMod = HOTKEYF_ALT ;

	if ( btState[VK_SHIFT] >> 7 )
		nMod += HOTKEYF_SHIFT ;

	if ( btState[VK_CONTROL] >> 7 )
		nMod += HOTKEYF_CONTROL ;

	if ( nMod == 0 )
		return false;

	int nIndex = -1 ;
	for ( int i = 0; i < 8; i++ )
	{
		if ( g_nHotkeyValue[i] == nMod * 100 + nKey )
		{
			nIndex = i ;
			break ;
		}
	}

	switch ( nIndex )
	{
	case 0:
	case 2:
		m_DlgMain.OnMainGood () ;
		break ;
	case 1:
		m_DlgMain.OnMainQuery () ;
		break ;
	case 3:
		m_DlgMain.OnMainAct () ;
		break ;
	case 4:
		m_DlgMain.OnMainFriend () ;
		m_DlgMain.m_DlgContact.OnChkFriend () ;
		break ;
	case 5:
		m_DlgMain.OnMainFriend () ;
		m_DlgMain.m_DlgContact.OnChkKnightage () ;
		break ;
	case 6:
		m_DlgMain.OnMainFriend () ;
		m_DlgMain.m_DlgContact.OnChkTeacher () ;
		break ;
	case 7:
		CMyShellDlg::HideAllDlg () ;
		break ;
	default:
		return false ;
	}
	return true ;
}

void CMyShellDlg::HideAllDlg()
{
	m_DlgMain.m_DlgMipmap.m_bMapHide = true ;
	m_DlgConfirm.OnConfirmBtnCancel () ;
	m_bSysMsg = false ;
	if ( m_DlgMain.m_DlgMsg.m_bShow )
		m_DlgMain.m_DlgMsg.EnableWindow ( false ) ;
	if ( !m_DlgMain.m_bLeftHide )
		m_DlgMain.OnBtnLeftHide () ;
	if ( !m_DlgMain.m_bUpHide )
		m_DlgMain.OnBtnUpHide () ;
	m_DlgMain.CloseCurDlg ( 0 ) ;
	m_DlgMain.CloseCurDlg ( 1 ) ;
	m_DlgMain.CloseCurDlg ( 2 ) ;
}

BOOL CMyShellDlg::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	if ( m_bLogin )
	{
		if ( zDelta > 0 )
		{
			if ( m_dwScale > 128 )
			{
				m_dwScale -= 32 ;
				g_objGameMap.SetScale(m_dwScale);
			}
		}
		else
		{
			if ( m_dwScale < 256 )
			{
				m_dwScale += 32 ;
				g_objGameMap.SetScale(m_dwScale);
			}
		}
	}
	return CDialog::OnMouseWheel(nFlags, zDelta, pt);
}

void CMyShellDlg::ProcessMouseHold()
{
	if ( !m_bLbuttonHold )
	{
		if ( m_dwLastBtnDTime == 0 )
			m_dwLastBtnDTime = TimeGet () ;

		if ( TimeGet () - m_dwLastBtnDTime > 3000 )
		{
			m_dwLastBtnDTime = 0 ;
			m_bLbuttonHold = true ;
		}
	}

	CPoint	MousePnt ;
	CRect	rect ;
	CMyShellDlg::GetWindowRect ( rect ) ;
	::GetCursorPos ( &MousePnt ) ;
	MousePnt.x -= rect.left ;
	MousePnt.y -= rect.top ;

	int nPosX, nPosY ;
	MouseSet ( MousePnt.x, MousePnt.y, 1 ) ;
	g_objGameMap.Mouse2Cell ( MousePnt.x, MousePnt.y, nPosX, nPosY ) ;

	BOOL bRun = true ;
	if ( !m_DlgMain.m_RunChk.GetCheckValue () )
		bRun = false ;
	if ( g_objHero.TestStatus ( USERSTATUS_GHOST ) )
		bRun = false ;
	CMyPos posTarget = { nPosX, nPosY } ;
	if ( bRun )
	{
		if ( g_objHero.GetCommandType () == _COMMAND_RUN )
			g_objHero.AddStep ( posTarget ) ;
		else
			g_objHero.Run ( nPosX, nPosY ) ;
	}
	else
	{
		if ( g_objHero.GetCommandType () == _COMMAND_WALK )
			g_objHero.AddStep ( posTarget ) ;
		else
			g_objHero.Walk ( nPosX, nPosY ) ;
	}
}

void CMyShellDlg::OnBtnSyshide()
{
	m_bSysMsg = !m_bSysMsg ;
}

void CMyShellDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	m_bLbuttonDown = false ;
	m_dwLastBtnDTime = 0 ;
	if ( m_DlgMain.m_DlgMsg.m_bLBtnDown )
		m_DlgMain.m_DlgMsg.OnLButtonUp ( 0, CPoint ( 0, 0 ) ) ;
	CDialog::OnLButtonUp(nFlags, point);
}

void CMyShellDlg::OnRButtonUp(UINT nFlags, CPoint point)
{
	m_bAutoMagicAtk = false ;
	CDialog::OnRButtonUp(nFlags, point);
}

void CMyShellDlg::OnBtnMsghide()
{
	g_objGameMsg.SetMsgToHero ( false ) ;
	if ( m_DlgMain.m_DlgMsg.m_bShow )
		m_DlgMain.m_DlgMsg.EnableWindow ( false ) ;
	else
		m_DlgMain.m_DlgMsg.EnableWindow ( true ) ;
}

void CMyShellDlg::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	CDialog::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CMyShellDlg::ShowNoticeImg()
{
	static DWORD s_dwBeginTime = TimeGet () ;

	if ( m_ImgRequest.IsWindowEnabled () )
	{
		if ( TimeGet () - m_dwRequestTime < 10000 )
		{
			m_ImgRequest.SetCurFrame ( ( ( TimeGet () - s_dwBeginTime ) / 200 ) & 1 ) ;
			m_ImgRequest.Show ( 0, 0 ) ;
		}
		else
		{
			switch ( m_nRequestKind )
			{
			case 0:
				g_objHero.Reject ( 1 ) ;
				break ;
			case 1:
			case 2:
				g_objHero.Reject ( 2 ) ;
				break ;
			case 0x1B:
				g_objHero.Reject ( 0 ) ;
				break ;
			default:
				break ;
			}
			m_nRequestKind = -1 ;
			m_dwRequestTime = 0 ;
			m_ImgRequest.SetTip ( ( char* )"" ) ;
			m_ImgRequest.EnableWindow ( false ) ;
		}
	}

	if ( m_ImgWarn.IsWindowEnabled () )
	{
		m_ImgWarn.SetCurFrame ( ( ( TimeGet () - s_dwBeginTime ) / 200 ) & 1 ) ;
		m_ImgWarn.Show ( 0, 0 ) ;
		if ( !CMyShellDlg::IsEquipmentLow () )
		{
			m_ImgWarn.SetTip ( ( char* )"" ) ;
			m_ImgWarn.EnableWindow ( false ) ;
		}
	}
	else if ( CMyShellDlg::IsEquipmentLow () )
	{
		m_ImgWarn.SetTip ( ( char* )g_objGameDataSet.GetStr ( 10663 ) ) ;
		m_ImgWarn.EnableWindow ( true ) ;
	}

	if ( m_ImgUplev.IsWindowEnabled () )
	{
		if ( TimeGet () - m_dwUplevTime < 30000 )
		{
			m_ImgUplev.SetCurFrame ( ( ( TimeGet () - s_dwBeginTime ) / 200 ) % 3 ) ;
			m_ImgUplev.Show ( 0, 0 ) ;
		}
		else
		{
			m_dwUplevTime = 0 ;
			m_ImgUplev.SetTip ( ( char* )"" ) ;
			m_ImgUplev.EnableWindow ( false ) ;
		}
	}

	if ( m_ImgHelp.IsWindowEnabled () )
	{
		m_ImgHelp.SetCurFrame ( ( ( TimeGet () - s_dwBeginTime ) / 200 ) & 1 ) ;
		m_ImgHelp.Show ( 0, 0 ) ;
	}
}

BOOL CMyShellDlg::IsEquipmentLow()
{
	for ( int i = 1; i <= 9; i++ )
	{
		CItem* pItem = g_objHero.GetEquipment ( i ) ;
		if ( pItem != NULL
			&& pItem->GetTypeID () != 170001
			&& pItem->GetTypeID () != 171001
			&& pItem->GetAmount () <= 1000 )
			return true ;
	}
	return false ;
}

void CMyShellDlg::OnImgRequest()
{
	switch ( m_nRequestKind )
	{
	case 0:
		g_objHero.AcceptTrade () ;
		break ;
	case 1:
		g_objHero.TeamAgreeApply () ;
		break ;
	case 2:
		g_objHero.TeamAcceptInvite () ;
		break ;
	case 3:
		g_objHero.SynDicateAcceptJoin () ;
		break ;
	case 0x1B:
		g_objHero.MakeFriend ( g_objHero.GetIdFriendLastApply () ) ;
	case 0x1F:
		CNetCmd::SynAlly ( g_objPlayerSet.GetSyndicateName ( g_objHero.GetLastSynAlly () ) ) ;
		break ;
	case 0x2A:
		g_objHero.AgreeStudentApply ( g_objHero.GetTeacher () ) ;
		break ;
	default:
		break ;
	}
	m_nRequestKind = -1 ;
	m_dwRequestTime = 0 ;
	m_ImgRequest.SetTip ( ( char* )"" ) ;
	m_ImgRequest.EnableWindow ( false ) ;
}

void CMyShellDlg::OnImgUplev()
{
	if ( !m_DlgMain.m_DlgQuery.m_bShow )
		m_DlgMain.OnMainQuery () ;
	m_DlgMain.m_DlgQuery.OnChkAttr () ;
	m_DlgMain.m_DlgQuery.m_ChkAttr.SetCheckValue ( 1 ) ;
	m_dwUplevTime = 0 ;
	m_ImgUplev.SetTip ( ( char* )"" ) ;
	m_ImgUplev.EnableWindow ( false ) ;
}

void CMyShellDlg::OnImgWarn()
{
	if ( !m_DlgMain.m_DlgMpcGoods.m_bShow )
		m_DlgMain.OnMainGood () ;
}
