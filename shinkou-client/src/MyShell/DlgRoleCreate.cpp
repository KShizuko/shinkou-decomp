#include "stdafx.h"
#include "MyShell.h"
#include "DlgRoleCreate.h"

#include "AllMsg.h"
#include "Hero.h"
#include "BaseFunc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern UINT g_uStatus ;

static const char s_ucDescLines[3][2] = { { 7, 6 }, { 7, 5 }, { 7, 6 } } ;

CDlgRoleCreate::CDlgRoleCreate(CWnd* pParent )
	: CDialog(CDlgRoleCreate::IDD, pParent)
{
	m_bShow = false ;
	m_dwReserved = 0 ;
	m_btSex = 0 ;
	m_btRace = 0 ;
	m_btPro = 0 ;
	memset ( m_ucStat, 0, sizeof ( m_ucStat ) ) ;
	m_ucRefuse = 0 ;
	m_ucSlide = 0 ;
	m_nSlideOffset = 0 ;
	m_ucSlideRace = 0 ;
	m_ucScheme = 0 ;
	static const BYTE ucBase[3][4] = { { 2, 3, 0, 10 }, { 10, 3, 2, 0 }, { 2, 3, 10, 0 } } ;
	static const BYTE ucScheme[2][3][4] = { { { 2, 3, 0, 10 }, { 10, 3, 2, 0 }, { 2, 3, 10, 0 } },
											{ { 6, 6, 0, 3 }, { 3, 10, 2, 0 }, { 2, 3, 0, 10 } } } ;
	memcpy ( m_ucStatBase, ucBase, sizeof ( m_ucStatBase ) ) ;
	memcpy ( m_ucStatScheme, ucScheme, sizeof ( m_ucStatScheme ) ) ;
}


void CDlgRoleCreate::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_IMG_STIRPS, m_ImgRace);
	DDX_Control(pDX, IDC_STA_2, m_StaEndurance);
	DDX_Control(pDX, IDC_STA_FORCE, m_StaStrength);
	DDX_Control(pDX, IDC_STA_ENERGY, m_StaSpirit);
	DDX_Control(pDX, IDC_STA_3, m_StaAgility);
	DDX_Control(pDX, IDC_IMG_PRO, m_ImgPro);
	DDX_Control(pDX, IDC_BTN_RIGHT2, m_BtnRight);
	DDX_Control(pDX, IDC_BTN_MALE, m_ChkMale);
	DDX_Control(pDX, IDC_BTN_LEFT, m_BtnLeft);
	DDX_Control(pDX, IDC_BTN_FEMALE, m_ChkFemale);
	DDX_Control(pDX, IDC_IMG_BK, m_ImgBk);
	DDX_Control(pDX, IDC_ROLECHOOSE_MIMG2, m_Img2);
	DDX_Control(pDX, IDC_ROLECHOOSE_MIMG1, m_Img1);
	DDX_Control(pDX, IDC_ROLECREATE_BTN_EXIT, m_RoleCreateExitBtn);
	DDX_Control(pDX, IDC_ROLECREATE_STA_DATA, m_RoleCreateDataSta);
	DDX_Control(pDX, IDC_ROLECREATE_EDT_NAME, m_RoleCreateNameEdt);
	DDX_Control(pDX, IDC_ROLECREATE_BTN_OK, m_RoleCreateOkBtn);
	DDX_Control(pDX, IDC_ROLECREATE_BTN_RESET, m_BtnScheme2);
	DDX_Control(pDX, IDC_BTN_HELP1, m_BtnScheme1);
}


BEGIN_MESSAGE_MAP(CDlgRoleCreate, CDialog)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_ROLECREATE_BTN_RESET, OnBtnScheme2)
	ON_BN_CLICKED(IDC_ROLECREATE_BTN_OK, OnRolecreateBtnOk)
	ON_BN_CLICKED(IDC_BTN_HELP1, OnBtnScheme1)
	ON_BN_CLICKED(IDC_ROLECREATE_BTN_EXIT, OnRolecreateBtnExit)
	ON_BN_CLICKED(IDC_ROLECHOOSE_MIMG1, OnRolechooseMimg1)
	ON_BN_CLICKED(IDC_ROLECHOOSE_MIMG2, OnRolechooseMimg1)
	ON_BN_CLICKED(IDC_BTN_MALE, OnBtnMale)
	ON_BN_CLICKED(IDC_BTN_FEMALE, OnBtnFemale)
	ON_BN_CLICKED(IDC_BTN_LEFT, OnBtnLeft)
	ON_BN_CLICKED(IDC_BTN_RIGHT2, OnBtnRight)
END_MESSAGE_MAP()

LRESULT CDlgRoleCreate::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_SHOWWINDOW )
	{
		m_bShow = wParam ;
		if ( wParam )
		{
			CDlgRoleCreate::ShowStat () ;
			m_RoleCreateNameEdt.SetFocus () ;
			m_ucSlide = 0 ;
		}
		m_ShowRoleA.Reset () ;
		m_ShowRoleB.Reset () ;
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
			return wParam ;
		else if ( wParam == 2 )
			return 1 ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgRoleCreate::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;

	return g_StockBrush ;
}

BOOL CDlgRoleCreate::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_ImgBk.Init ( 0, 0, "Image33", 2 ) ;
	m_ImgPro.Init ( 0, 0, "Image30", 2 ) ;
	m_ImgRace.Init ( 0, 0, "Image34", 2 ) ;
	m_RoleCreateNameEdt.Init ( 0, 0, NULL, 0x000000, 0xffffff ) ;
	m_RoleCreateNameEdt.SetLimitText ( 15 ) ;
	m_RoleCreateNameEdt.SetOffset ( CPoint ( 4, 6 ) ) ;
	m_RoleCreateOkBtn.Init ( 0, 0, "Button13" ) ;
	m_RoleCreateExitBtn.Init ( 0, 0, "Button14" ) ;
	m_BtnScheme2.Init ( 0, 0, "Button33" ) ;
	m_BtnScheme1.Init ( 0, 0, "Button32" ) ;
	m_BtnRight.Init ( 0, 0, "Button61" ) ;
	m_BtnLeft.Init ( 0, 0, "Button60" ) ;
	m_ChkMale.Init ( 0, 0, "Check30", 2 ) ;
	m_ChkFemale.Init ( 0, 0, "Check30", 2 ) ;
	m_ChkMale.SetCheckValue ( 1 ) ;
	m_StaEndurance.Init ( 0, 0 ) ;
	m_StaStrength.Init ( 0, 0 ) ;
	m_StaSpirit.Init ( 0, 0 ) ;
	m_StaAgility.Init ( 0, 0 ) ;
	CDlgRoleCreate::ShowStat () ;
	m_objWeather.Add ( "Snow-A" ) ;
	m_objWeather.Add ( "Snow-B" ) ;
	m_BtnScheme1.SetCurFrame ( 1 ) ;

	return TRUE;
}

void CDlgRoleCreate::Show()
{
	if ( !m_bShow )
		return ;
	CAni* pBkAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni, "Dialog2", EXIGENCE_IMMEDIATE ) ;
	if ( pBkAni == NULL )
		return ;
	int nRow, nCol ;
	if ( m_ucSlide == 0 )
	{
		for ( nRow = 0; nRow < 3; nRow++ )
			for ( nCol = 0; nCol < 4; nCol++ )
				pBkAni->Show ( m_btRace * 12 + nRow * 4 + nCol, nCol * 0x100, nRow * 0x100 ) ;
		CMySize sizeScr = { _SCR_WIDTH, _SCR_HEIGHT } ;
		CMyBitmap::GameCameraBuild ( sizeScr ) ;
		CMyBitmap::GameCameraSet ( (float)( _SCR_WIDTH / 2 ), (float)( _SCR_HEIGHT / 2 ) ) ;
		m_objWeather.Process () ;
		CMyPos posWeather = { 0x200, 0x180 } ;
		m_objWeather.Show ( posWeather ) ;
		CMyPos posRole = { 300, 650 } ;
		m_ShowRoleC.Show ( m_btRace + m_btSex * 10, posRole, 200 ) ;
	}
	else
	{
		CAni* pPanelAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni, "Dialog3", EXIGENCE_IMMEDIATE ) ;
		if ( pPanelAni == NULL )
			return ;
		BOOL bFromLeft = ( m_ucSlide % 2 == 1 ) ;
		int nPanel = ( bFromLeft ? m_ucSlide / 2 : m_ucSlide / 3 ) * 18 ;
		int nLeftRace = bFromLeft ? m_btRace : m_ucSlideRace ;
		int nRightRace = bFromLeft ? m_ucSlideRace : m_btRace ;
		for ( nRow = 0; nRow < 3; nRow++ )
			for ( nCol = 0; nCol < 4; nCol++ )
				pBkAni->Show ( nLeftRace * 12 + nRow * 4 + nCol, m_nSlideOffset + nCol * 0x100, nRow * 0x100 ) ;
		for ( nRow = 0; nRow < 6; nRow++ )
			for ( nCol = 0; nCol < 3; nCol++ )
				pPanelAni->Show ( nPanel + nRow * 3 + nCol, m_nSlideOffset + 0x400 + nCol * 0x80, nRow * 0x80 ) ;
		for ( nRow = 0; nRow < 3; nRow++ )
			for ( nCol = 0; nCol < 4; nCol++ )
				pBkAni->Show ( nRightRace * 12 + nRow * 4 + nCol, m_nSlideOffset + 0x580 + nCol * 0x100, nRow * 0x100 ) ;
		BOOL bDone ;
		if ( bFromLeft )
		{
			m_nSlideOffset += 0x40 ;
			bDone = ( m_nSlideOffset == 0 ) ;
		}
		else
		{
			m_nSlideOffset -= 0x40 ;
			bDone = ( m_nSlideOffset == -0x580 ) ;
		}
		if ( bDone )
		{
			static const char* pszWeather[3][2] = { { "Snow-A", "Snow-B" }, { "Leaf-A", "Leaf-B" }, { "FireBug-A", "FireBug-B" } } ;
			if ( m_btRace < 3 )
			{
				m_objWeather.Clear () ;
				m_objWeather.Add ( (char*)pszWeather[m_btRace][0] ) ;
				m_objWeather.Add ( (char*)pszWeather[m_btRace][1] ) ;
				m_objWeather.Advance ( ::RandGet ( 2000 ) + 2000 ) ;
			}
			m_ucSlide = 0 ;
		}
	}

	m_ImgBk.Show ( 0, 0 ) ;
	m_ImgPro.Show ( 0, 0 ) ;
	m_ImgRace.Show ( 0, 0 ) ;
	m_RoleCreateNameEdt.Show ( -1, -3 ) ;
	m_RoleCreateOkBtn.Show ( 0, 0 ) ;
	m_BtnScheme2.Show ( 0, 0 ) ;
	m_RoleCreateExitBtn.Show ( 0, 0 ) ;
	m_BtnScheme1.Show ( 0, 0 ) ;
	m_BtnRight.Show ( 0, 0 ) ;
	m_BtnLeft.Show ( 0, 0 ) ;
	m_ChkMale.Show ( 0, 0 ) ;
	m_ChkFemale.Show ( 0, 0 ) ;
	m_StaEndurance.Show ( 0, 0 ) ;
	m_StaStrength.Show ( 0, 0 ) ;
	m_StaSpirit.Show ( 0, 0 ) ;
	m_StaAgility.Show ( 0, 0 ) ;
	for ( int i = 0; i < s_ucDescLines[m_btRace][m_ucScheme]; i++ )
		CMyBitmap::ShowString ( 750, 380 + 12 * i, 0xffff00,
								g_objGameDataSet.GetStr ( 10600 + ( m_btRace * 2 + m_ucScheme ) * 10 + i ) ) ;
}

void CDlgRoleCreate::OnBtnScheme2()
{
	CDlgRoleCreate::SetScheme ( 1 ) ;
	m_BtnScheme2.SetCurFrame ( 1 ) ;
	m_BtnScheme1.SetCurFrame ( 0 ) ;
}

void CDlgRoleCreate::OnBtnScheme1()
{
	CDlgRoleCreate::SetScheme ( 0 ) ;
	m_BtnScheme1.SetCurFrame ( 1 ) ;
	m_BtnScheme2.SetCurFrame ( 0 ) ;
}

void CDlgRoleCreate::OnRolecreateBtnOk()
{
	if ( m_ucRefuse > 0 )
	{
		CDlgRoleCreate::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_109, 10516 ) ;
		return ;
	}
	if ( m_strAccount[0] == 0 )
	{
		CDlgRoleCreate::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_109, 10035 ) ;
		return ;
	}
	if ( m_strPassword[0] == 0 )
	{
		CDlgRoleCreate::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_109, 10036 ) ;
		return ;
	}
	m_RoleCreateNameEdt.GetWindowText ( m_strRoleName, 16 ) ;
	if ( m_strRoleName[0] == 0 || strlen ( m_strRoleName ) < 4 )
	{
		CDlgRoleCreate::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_109, 10037 ) ;
		return ;
	}
	if ( strcmp ( g_objGameDataSet.GetStr ( 10657 ), "English" ) == 0 && strlen ( m_strRoleName ) )
	{
		for ( UINT i = 0; i < strlen ( m_strRoleName ); i++ )
		{
			if ( m_strRoleName[i] > 0x7e || m_strRoleName[i] < 0x21 )
			{
				::MessageBox ( NULL, g_objGameDataSet.GetStr ( 10059 ), g_objGameDataSet.GetStr ( 10050 ), MB_ICONERROR ) ;
				m_RoleCreateNameEdt.SetWindowText ( "" ) ;
				m_RoleCreateNameEdt.SetFocus () ;
				return ;
			}
		}
	}
	CDlgRoleCreate::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_ROLECREATE_RETURN, 0 ) ;
}

void CDlgRoleCreate::SetAcnAndPsw(const char *strAccount, const char *strPassword)
{
	strcpy ( m_strAccount, strAccount ) ;
	strcpy ( m_strPassword, strPassword ) ;
}

void CDlgRoleCreate::OnRolecreateBtnExit()
{
	CDlgRoleCreate::ShowWindow ( SW_HIDE ) ;
	CDlgRoleCreate::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_ROLECHOOSE_RETURN, 0 ) ;
}

void CDlgRoleCreate::OnRolechooseMimg1()
{
}

void CDlgRoleCreate::OnBtnMale()
{
	m_ChkMale.SetCheckValue ( 1 ) ;
	if ( m_btSex == 1 )
		m_ChkFemale.SetCheckValue ( 0 ) ;
	m_btSex = 0 ;
}

void CDlgRoleCreate::OnBtnFemale()
{
	m_ChkFemale.SetCheckValue ( 1 ) ;
	if ( m_btSex == 0 )
		m_ChkMale.SetCheckValue ( 0 ) ;
	m_btSex = 1 ;
}

void CDlgRoleCreate::OnBtnLeft()
{
	if ( m_btRace == 0 || m_ucSlide != 0 )
		return ;
	if ( m_btRace == 2 )
	{
		m_ucSlideRace = 2 ;
		m_btRace = 0 ;
		m_btPro = 0 ;
		m_ucSlide = 1 ;
		m_nSlideOffset = -0x580 ;
	}
	else if ( m_btRace == 1 )
	{
		m_ucSlideRace = 1 ;
		m_btRace = 2 ;
		m_btPro = 2 ;
		m_ucSlide = 3 ;
		m_nSlideOffset = -0x580 ;
	}
	CDlgRoleCreate::SetRaceImage () ;
}

void CDlgRoleCreate::OnBtnRight()
{
	if ( m_btRace == 1 || m_ucSlide != 0 )
		return ;
	if ( m_btRace == 0 )
	{
		m_ucSlideRace = 0 ;
		m_btRace = 2 ;
		m_btPro = 2 ;
		m_ucSlide = 2 ;
		m_nSlideOffset = 0 ;
	}
	else if ( m_btRace == 2 )
	{
		m_ucSlideRace = 2 ;
		m_btRace = 1 ;
		m_btPro = 1 ;
		m_ucSlide = 4 ;
		m_nSlideOffset = 0 ;
	}
	CDlgRoleCreate::SetRaceImage () ;
}

void CDlgRoleCreate::SetRaceImage()
{
	char szText[16] ;
	sprintf ( szText, "Image3%d", m_btRace ) ;
	m_ImgPro.InsertImage ( szText ) ;
	sprintf ( szText, "Image3%d", m_btPro + 4 ) ;
	m_ImgRace.InsertImage ( szText ) ;
	sprintf ( szText, "Button3%d", m_btRace * 2 + 2 ) ;
	m_BtnScheme1.ChangeImage ( szText ) ;
	sprintf ( szText, "Button3%d", m_btRace * 2 + 3 ) ;
	m_BtnScheme2.ChangeImage ( szText ) ;
	m_BtnScheme2.SetCurFrame ( 0 ) ;
	m_BtnScheme1.SetCurFrame ( 1 ) ;
	CDlgRoleCreate::ShowStat () ;
}

void CDlgRoleCreate::ShowStat()
{
	CMyStatic* pSta[4] = { &m_StaStrength, &m_StaEndurance, &m_StaAgility, &m_StaSpirit } ;
	for ( int i = 0; i < 4; i++ )
	{
		m_ucStat[i] = m_ucStatBase[m_btRace][i] ;
		char szText[16] ;
		itoa ( m_ucStat[i], szText, 10 ) ;
		pSta[i]->SetWindowText ( szText ) ;
	}
}

void CDlgRoleCreate::SetScheme(BYTE ucScheme)
{
	m_ucScheme = ucScheme ;
	CMyStatic* pSta[4] = { &m_StaStrength, &m_StaEndurance, &m_StaAgility, &m_StaSpirit } ;
	for ( int i = 0; i < 4; i++ )
	{
		m_ucStat[i] = m_ucStatScheme[ucScheme][m_btRace][i] ;
		char szText[16] ;
		itoa ( m_ucStat[i], szText, 10 ) ;
		pSta[i]->SetWindowText ( szText ) ;
	}
}

void CDlgRoleCreate::CreateRole()
{
	g_uStatus	= _STATUS_REGISTER ;

	USHORT unLook = m_btSex + 1 ;
	if ( m_btPro == 0 )
		unLook += 4 ;
	else if ( m_btPro == 2 )
		unLook += 2 ;
	USHORT unPro = ( m_btRace + 1 ) * 10 ;

	CMsgRegister msg;
	if ( msg.Create( m_strAccount,
					 m_strRoleName,
					 m_strPassword,
					 unLook,
					 unPro,
					 g_objHero.m_idAccount,
					 m_ucStat[0], m_ucStat[1], m_ucStat[2], m_ucStat[3] ) )
		msg.Send();

	CDlgRoleCreate::ShowWindow ( SW_HIDE ) ;
	m_RoleCreateNameEdt.SetWindowText ( NULL ) ;
}
