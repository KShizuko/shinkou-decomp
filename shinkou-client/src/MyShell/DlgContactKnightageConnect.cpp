#include "stdafx.h"
#include "MyShell.h"
#include "DlgContactKnightageConnect.h"

#include "GamePlayerSet.h"
#include "NetCmd.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifdef _SOUND_DISABLE
	#define DXPlaySound
#endif

CDlgContactKnightageConnect::CDlgContactKnightageConnect(CWnd* pParent )
	: CDialog(CDlgContactKnightageConnect::IDD, pParent)
{
	m_Pnt = CPoint ( 0, 0 ) ;
	m_nCurFriend = -1 ;
	m_nCurEnemy = -1 ;
}


void CDlgContactKnightageConnect::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LST_FRIEND, m_LstFriend);
	DDX_Control(pDX, IDC_LST_ENEMY, m_LstEnemy);
	DDX_Control(pDX, IDC_BTN_DELFRD, m_BtnDelFrd);
	DDX_Control(pDX, IDC_BTN_DELENM, m_BtnDelEnm);
	DDX_Control(pDX, IDC_BTN_ADDFRD, m_BtnAddFrd);
	DDX_Control(pDX, IDC_BTN_ADDENM, m_BtnAddEnm);
}

BEGIN_MESSAGE_MAP(CDlgContactKnightageConnect, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_BTN_ADDFRD, OnBtnAddFrd)
	ON_BN_CLICKED(IDC_BTN_DELFRD, OnBtnDelFrd)
	ON_BN_CLICKED(IDC_BTN_DELENM, OnBtnDelEnm)
	ON_BN_CLICKED(IDC_BTN_ADDENM, OnBtnAddEnm)
END_MESSAGE_MAP()

LRESULT CDlgContactKnightageConnect::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_COMMAND:
		if ( wParam == 1 || wParam == 2 )
			return true ;
		break ;
	case WM_ENABLE:
		break ;
	case CB_GETITEMDATA:
		if ( CDlgContactKnightageConnect::GetFocus ()->m_hWnd == m_LstFriend.m_hWnd )
			m_nCurFriend = lParam ;
		else if ( CDlgContactKnightageConnect::GetFocus ()->m_hWnd == m_LstEnemy.m_hWnd )
			m_nCurEnemy = lParam ;
		break ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgContactKnightageConnect::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;

	return g_StockBrush ;
}

BOOL CDlgContactKnightageConnect::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgContactKnightageConnect::GetWindowRect ( rect ) ;

	m_BtnDelFrd.Init ( rect.left, rect.top, "Button810" ) ;
	m_BtnDelEnm.Init ( rect.left, rect.top, "Button811" ) ;
	m_BtnAddFrd.Init ( rect.left, rect.top, "Button89" ) ;
	m_BtnAddEnm.Init ( rect.left, rect.top, "Button812" ) ;

	m_LstFriend.Init ( rect.left, rect.top, NULL, 1 ) ;
	m_LstFriend.SetFontColor ( 0xFFFFFF ) ;
	m_LstFriend.SetParentCob ( this ) ;

	m_LstEnemy.Init ( rect.left, rect.top, NULL, 1 ) ;
	m_LstEnemy.SetFontColor ( 0xFFFFFF ) ;
	m_LstEnemy.SetParentCob ( this ) ;

	return TRUE;
}

void CDlgContactKnightageConnect::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgContactKnightageConnect::Show(int x, int y)
{
	CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
												  "Dialog8",
												  EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return ;
	ShowAni->Show ( 2, m_Pnt.x + x - 14, m_Pnt.y + y - 32 ) ;

	if ( m_BtnDelFrd.IsWindowEnabled () )
	{
		m_BtnDelFrd.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_BtnDelEnm.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_BtnAddFrd.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_BtnAddEnm.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	}
	m_LstFriend.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_LstEnemy.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
}

void CDlgContactKnightageConnect::FlashList()
{
	m_LstFriend.ResetContent () ;
	int nAmount = g_objPlayerSet.GetAllySyndicateAmount () ;
	int i ;
	for ( i = 0; i < nAmount; i++ )
		m_LstFriend.AddString ( g_objPlayerSet.GetAllySyndicateNameByIndex ( i ) ) ;

	m_LstEnemy.ResetContent () ;
	nAmount = g_objPlayerSet.GetAntagonizeSyndicateAmount () ;
	for ( i = 0; i < nAmount; i++ )
		m_LstEnemy.AddString ( g_objPlayerSet.GetAntagonizeNameByIndex ( i ) ) ;
}

void CDlgContactKnightageConnect::OnBtnAddFrd()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	CDlgContactKnightageConnect::GetParent ()->GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_118 ) ;
}

void CDlgContactKnightageConnect::OnBtnDelFrd()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	if ( m_nCurFriend != -1 )
	{
		char strName[32] ;
		m_LstFriend.GetText ( m_nCurFriend, strName ) ;
		if ( strlen ( strName ) != 0 )
			CNetCmd::SynUnAlly ( strName ) ;
	}
}

void CDlgContactKnightageConnect::OnBtnDelEnm()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	if ( m_nCurEnemy != -1 )
	{
		char strName[32] ;
		m_LstEnemy.GetText ( m_nCurEnemy, strName ) ;
		if ( strlen ( strName ) != 0 )
			CNetCmd::SynUnAntagonize ( strName ) ;
	}
}

void CDlgContactKnightageConnect::OnBtnAddEnm()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	CDlgContactKnightageConnect::GetParent ()->GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_119 ) ;
}
