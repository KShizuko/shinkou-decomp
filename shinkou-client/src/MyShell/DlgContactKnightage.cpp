#include "stdafx.h"
#include "MyShell.h"
#include "DlgContactKnightage.h"

#include "Hero.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifdef _SOUND_DISABLE
	#define DXPlaySound
#endif

CDlgContactKnightage::CDlgContactKnightage(CWnd* pParent )
	: CDialog(CDlgContactKnightage::IDD, pParent)
{
	m_Pnt = CPoint ( 0, 0 ) ;
	m_btCurPage = 0xFF ;
}


void CDlgContactKnightage::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_HELP, m_BtnHelp);
	DDX_Control(pDX, IDC_BTN_SUB, m_BtnSub);
	DDX_Control(pDX, IDC_BTN_RANDOM, m_BtnRandom);
	DDX_Control(pDX, IDC_BTN_MEMBER, m_BtnMember);
	DDX_Control(pDX, IDC_BTN_CONNECT, m_BtnConnect);
	DDX_Control(pDX, IDC_BTN_BASIC, m_BtnBasic);
	DDX_Control(pDX, IDC_BTN_ARMY, m_BtnArmy);
}

BEGIN_MESSAGE_MAP(CDlgContactKnightage, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_BTN_BASIC, OnBtnBasic)
	ON_BN_CLICKED(IDC_BTN_SUB, OnBtnSub)
	ON_BN_CLICKED(IDC_BTN_CONNECT, OnBtnConnect)
	ON_BN_CLICKED(IDC_BTN_MEMBER, OnBtnMember)
	ON_BN_CLICKED(IDC_BTN_ARMY, OnBtnArmy)
	ON_BN_CLICKED(IDC_BTN_RANDOM, OnBtnRandom)
	ON_BN_CLICKED(IDC_BTN_HELP, OnBtnHelp)
END_MESSAGE_MAP()

LRESULT CDlgContactKnightage::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_COMMAND:
		if ( wParam == 1 || wParam == 2 )
			return true ;
		break ;
	case WM_ENABLE:
		break ;
	case WM_MY_MESSAGE:
		if ( wParam == 1 )
			CDlgContactKnightage::OnBtnRandom () ;
		else if ( wParam == 2 )
		{
			CDlgContactKnightage::HidePage ( m_btCurPage ) ;
			CDlgContactKnightage::ShowPage ( 5 ) ;
			m_DlgFunction.FlashSubList () ;
		}
		break ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgContactKnightage::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;

	return g_StockBrush ;
}

BOOL CDlgContactKnightage::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgContactKnightage::GetWindowRect ( rect ) ;

	m_BtnSub.Init ( rect.left, rect.top, "Button81" ) ;
	m_BtnRandom.Init ( rect.left, rect.top, "Button85" ) ;
	m_BtnMember.Init ( rect.left, rect.top, "Button83" ) ;
	m_BtnConnect.Init ( rect.left, rect.top, "Button82" ) ;
	m_BtnBasic.Init ( rect.left, rect.top, "Button80" ) ;
	m_BtnArmy.Init ( rect.left, rect.top, "Button84" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "Button4" ) ;

	m_DlgBasic.Create ( IDD_DIALOG_CONTACT_KNIGHTAGE_BASIC, this ) ;
	m_DlgBasic.GetWindowRect ( rect ) ;
	m_DlgBasic.MoveWindow ( 14, 10, rect.Width (), rect.Height () ) ;
	m_DlgBasic.ShowWindow ( SW_SHOW ) ;
	m_DlgBasic.EnableWindow ( false ) ;

	m_DlgSub.Create ( IDD_DIALOG_CONTACT_KNIGHTAGE_SUB, this ) ;
	m_DlgSub.GetWindowRect ( rect ) ;
	m_DlgSub.MoveWindow ( 14, 10, rect.Width (), rect.Height () ) ;
	m_DlgSub.ShowWindow ( SW_SHOW ) ;
	m_DlgSub.EnableWindow ( false ) ;

	m_DlgConnect.Create ( IDD_DIALOG_CONTACT_KNIGHTAGE_CONNECT, this ) ;
	m_DlgConnect.GetWindowRect ( rect ) ;
	m_DlgConnect.MoveWindow ( 14, 10, rect.Width (), rect.Height () ) ;
	m_DlgConnect.ShowWindow ( SW_SHOW ) ;
	m_DlgConnect.EnableWindow ( false ) ;

	m_DlgMember.Create ( IDD_DIALOG_CONTACT_KNIGHTAGE_MEMBER, this ) ;
	m_DlgMember.GetWindowRect ( rect ) ;
	m_DlgMember.MoveWindow ( 14, 10, rect.Width (), rect.Height () ) ;
	m_DlgMember.ShowWindow ( SW_SHOW ) ;
	m_DlgMember.EnableWindow ( false ) ;

	m_DlgArmy.Create ( IDD_DIALOG_CONTACT_KNIGHTAGE_ARMY, this ) ;
	m_DlgArmy.GetWindowRect ( rect ) ;
	m_DlgArmy.MoveWindow ( 14, 10, rect.Width (), rect.Height () ) ;
	m_DlgArmy.ShowWindow ( SW_SHOW ) ;
	m_DlgArmy.EnableWindow ( false ) ;

	m_DlgFunction.Create ( IDD_DIALOG_CONTACT_KNIGHTAGE_FUNCTION, this ) ;
	m_DlgFunction.GetWindowRect ( rect ) ;
	m_DlgFunction.MoveWindow ( 14, 10, rect.Width (), rect.Height () ) ;
	m_DlgFunction.ShowWindow ( SW_SHOW ) ;
	m_DlgFunction.EnableWindow ( false ) ;

	CDlgContactKnightage::OnBtnBasic () ;

	return TRUE;
}

void CDlgContactKnightage::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgContactKnightage::Show(int x, int y)
{
	switch ( m_btCurPage )
	{
	case 0:
		m_DlgBasic.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		break ;
	case 1:
		m_DlgSub.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		break ;
	case 2:
		m_DlgConnect.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		break ;
	case 3:
		m_DlgMember.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		break ;
	case 4:
		m_DlgArmy.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		break ;
	case 5:
		m_DlgFunction.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		break ;
	}

	if ( m_BtnSub.IsWindowEnabled () )
		m_BtnSub.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	if ( m_BtnMember.IsWindowEnabled () )
		m_BtnMember.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	if ( m_BtnConnect.IsWindowEnabled () )
		m_BtnConnect.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	if ( m_BtnBasic.IsWindowEnabled () )
		m_BtnBasic.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	if ( m_BtnArmy.IsWindowEnabled () )
		m_BtnArmy.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnRandom.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnHelp.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
}

void CDlgContactKnightage::OnBtnBasic()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
	if ( m_btCurPage != 0 )
	{
		CDlgContactKnightage::HidePage ( m_btCurPage ) ;
		CDlgContactKnightage::ShowPage ( 0 ) ;
	}
}

void CDlgContactKnightage::OnBtnSub()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
	if ( m_btCurPage != 1 )
	{
		CDlgContactKnightage::HidePage ( m_btCurPage ) ;
		CDlgContactKnightage::ShowPage ( 1 ) ;
	}
}

void CDlgContactKnightage::OnBtnConnect()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
	if ( m_btCurPage != 2 )
	{
		CDlgContactKnightage::HidePage ( m_btCurPage ) ;
		CDlgContactKnightage::ShowPage ( 2 ) ;
		m_DlgConnect.FlashList () ;
	}
}

void CDlgContactKnightage::OnBtnMember()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
	if ( m_btCurPage != 3 || m_DlgMember.m_btMode != 0 )
	{
		CDlgContactKnightage::HidePage ( m_btCurPage ) ;
		CDlgContactKnightage::ShowPage ( 3 ) ;
		g_objHero.QuerySynMemberList ( 0 ) ;
		m_DlgMember.m_nCurPage = 0 ;
		m_DlgMember.SetMode ( 0 ) ;
	}
}

void CDlgContactKnightage::OnBtnArmy()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
	if ( m_btCurPage != 4 )
	{
		CDlgContactKnightage::HidePage ( m_btCurPage ) ;
		CDlgContactKnightage::ShowPage ( 4 ) ;
	}
}

void CDlgContactKnightage::OnBtnRandom()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
	DWORD dwRank = g_objHero.GetSyndicateRank () ;
	if ( dwRank == 0 )
		CDlgContactKnightage::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_FACTION_JOIN ) ;
	else if ( dwRank != 100 )
		CDlgContactKnightage::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_FACTION_OUT ) ;
	else if ( m_btCurPage != 3 || m_DlgMember.m_btMode != 1 )
	{
		CDlgContactKnightage::HidePage ( m_btCurPage ) ;
		CDlgContactKnightage::ShowPage ( 3 ) ;
		g_objHero.QuerySynMemberList ( 0 ) ;
		m_DlgMember.m_nCurPage = 0 ;
		m_DlgMember.SetMode ( 1 ) ;
	}
}

void CDlgContactKnightage::HidePage(BYTE btPage)
{
	switch ( btPage )
	{
	case 0:
		m_DlgBasic.EnableWindow ( false ) ;
		break ;
	case 1:
		m_DlgSub.EnableWindow ( false ) ;
		break ;
	case 2:
		m_DlgConnect.EnableWindow ( false ) ;
		break ;
	case 3:
		m_DlgMember.EnableWindow ( false ) ;
		break ;
	case 4:
		m_DlgArmy.EnableWindow ( false ) ;
		break ;
	case 5:
		m_DlgFunction.EnableWindow ( false ) ;
		break ;
	}
}

void CDlgContactKnightage::ShowPage(BYTE btPage)
{
	m_btCurPage = btPage ;
	switch ( btPage )
	{
	case 0:
		m_DlgBasic.EnableWindow ( true ) ;
		break ;
	case 1:
		m_DlgSub.EnableWindow ( true ) ;
		break ;
	case 2:
		m_DlgConnect.EnableWindow ( true ) ;
		break ;
	case 3:
		m_DlgMember.EnableWindow ( true ) ;
		break ;
	case 4:
		m_DlgArmy.EnableWindow ( true ) ;
		break ;
	case 5:
		m_DlgFunction.EnableWindow ( true ) ;
		break ;
	}
}

void CDlgContactKnightage::FlashKnightage()
{
	m_BtnSub.EnableWindow ( true ) ;
	m_BtnMember.EnableWindow ( true ) ;
	m_BtnConnect.EnableWindow ( true ) ;
	m_BtnBasic.EnableWindow ( true ) ;
	m_BtnArmy.EnableWindow ( true ) ;
	m_BtnRandom.ChangeImage ( "Button85" ) ;

	m_DlgMember.m_BtnDelMem.EnableWindow ( false ) ;
	m_DlgMember.m_BtnMedal.EnableWindow ( false ) ;
	m_DlgArmy.m_BtnChange1.EnableWindow ( false ) ;
	m_DlgArmy.m_BtnChange2.EnableWindow ( false ) ;
	m_DlgArmy.m_Edt1.EnableWindow ( false ) ;
	m_DlgArmy.m_Edt2.EnableWindow ( false ) ;
	m_DlgConnect.m_BtnAddEnm.EnableWindow ( false ) ;
	m_DlgConnect.m_BtnAddFrd.EnableWindow ( false ) ;
	m_DlgConnect.m_BtnDelEnm.EnableWindow ( false ) ;
	m_DlgConnect.m_BtnDelFrd.EnableWindow ( false ) ;

	switch ( g_objHero.GetSyndicateRank () )
	{
	case 0:
		m_BtnSub.EnableWindow ( false ) ;
		m_BtnMember.EnableWindow ( false ) ;
		m_BtnConnect.EnableWindow ( false ) ;
		m_BtnBasic.EnableWindow ( false ) ;
		m_BtnArmy.EnableWindow ( false ) ;
		m_BtnRandom.ChangeImage ( "Button833" ) ;
		break ;
	case 60:
	case 70:
	case 80:
		m_DlgMember.m_BtnDelMem.EnableWindow ( true ) ;
		m_DlgMember.m_BtnMedal.EnableWindow ( true ) ;
		break ;
	case 90:
		m_DlgMember.m_BtnDelMem.EnableWindow ( true ) ;
		m_DlgMember.m_BtnMedal.EnableWindow ( true ) ;
		m_DlgArmy.m_BtnChange2.EnableWindow ( true ) ;
		break ;
	case 100:
		m_BtnRandom.ChangeImage ( "Button86" ) ;
		m_DlgMember.m_BtnDelMem.EnableWindow ( true ) ;
		m_DlgMember.m_BtnMedal.EnableWindow ( true ) ;
		m_DlgArmy.m_BtnChange1.EnableWindow ( true ) ;
		m_DlgArmy.m_BtnChange2.EnableWindow ( true ) ;
		m_DlgArmy.m_Edt1.EnableWindow ( true ) ;
		m_DlgArmy.m_Edt2.EnableWindow ( true ) ;
		m_DlgConnect.m_BtnAddEnm.EnableWindow ( true ) ;
		m_DlgConnect.m_BtnAddFrd.EnableWindow ( true ) ;
		m_DlgConnect.m_BtnDelEnm.EnableWindow ( true ) ;
		m_DlgConnect.m_BtnDelFrd.EnableWindow ( true ) ;
		break ;
	}
}

void CDlgContactKnightage::OnBtnHelp()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	CDlgContactKnightage::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_HELPDLG_SHOW, 8 ) ;
}
