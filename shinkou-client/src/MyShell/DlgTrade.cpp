#include "stdafx.h"
#include "MyShell.h"
#include "DlgTrade.h"
#include "gameplayerset.h"

#include "Hero.h"
#include "GameMsg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgTrade::CDlgTrade(CWnd* pParent )
	: CDialog(CDlgTrade::IDD, pParent)
{
	m_bShow = false ;
	m_Pnt = CPoint ( 0, 0 ) ;
	m_bMoneyAdd = false ;
	m_nNpcPage = 0 ;
	m_nMpcPage = 0 ;
}


void CDlgTrade::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TRADE_STA_HERONAME, m_TradeStaMpcName);
	DDX_Control(pDX, IDC_TRADE_BTN_MONEYNPCOK, m_TradeBtnMoneyNpcOk);
	DDX_Control(pDX, IDC_TRADE_CLOSEB, m_TradeCloseB);
	DDX_Control(pDX, IDC_TRADE_GRI_NPC, m_TradeGriNpc);
	DDX_Control(pDX, IDC_TRADE_GRI_MPC, m_TradeGriMpc);
	DDX_Control(pDX, IDC_TRADE_STA_NPCNAME, m_TradeStaNpcName);
	DDX_Control(pDX, IDC_TRADE_STA_NPCMONEY, m_TradeStaNpcMoney);
	DDX_Control(pDX, IDC_TRADE_EDT_MPCMONEY, m_TradeEdtMpcMoney);
	DDX_Control(pDX, IDC_TRADE_STA_NPCAGREE, m_TradeStaNpcAgree);
	DDX_Control(pDX, IDC_TRADE_BTN_MPCAGREE, m_TradeBtnMpcAgree);
	DDX_Control(pDX, IDC_TRADE_BTN_MONEYMPCOK, m_TradeBtnMoneyMpcOk);
	DDX_Control(pDX, IDC_TRADE_IMG_MPCFACE, m_TradeImgMpcFace);
	DDX_Control(pDX, IDC_TRADE_IMG_NPCFACE, m_TradeImgNpcFace);
}

BEGIN_MESSAGE_MAP(CDlgTrade, CDialog)
	ON_BN_CLICKED(IDC_TRADE_BTN_CLOSE, OnTradeBtnClose)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_TRADE_BTN_MONEYMPCOK, OnTradeBtnMoneympcok)
	ON_BN_CLICKED(IDC_TRADE_BTN_MPCAGREE, OnTradeBtnMpcagree)
	ON_BN_CLICKED(IDC_BTN_HELP, OnBtnHelp)
	ON_BN_CLICKED(IDC_TRADE_CLOSEB, OnTradeCloseb)
END_MESSAGE_MAP()

LRESULT CDlgTrade::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( !wParam )
		{
			m_bShow = wParam ;
			CDlgTrade::ResetTrade () ;
			CDlgTrade::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_TRADE_CLOSE ) ;
			DXPlaySound ( "Sound/close.wav" ) ;
		}
		else
		{
			m_bShow = true ;
			char strName[16] ;
			strcpy ( strName, g_objHero.GetPlayerTradeName () ) ;
			m_TradeStaNpcName.SetWindowText ( strName ) ;
			m_TradeStaMpcName.SetWindowText ( g_objHero.GetName () ) ;
			m_TradeImgMpcFace.InsertImage ( NULL, g_objHero.GetFace (), g_objHero.GetLook (), false, 2 ) ;
			DXPlaySound ( "Sound/open.wav" ) ;
		}
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
			return wParam ;
		else if ( wParam == 2 )
			return true ;
	}

	return CDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgTrade::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgTrade::GetWindowRect ( rect ) ;

	m_TradeGriNpc.MoveWindow ( 56, 54, 169, 169, true ) ;
	m_TradeGriNpc.Init ( rect.left, rect.top, 5, 5, DLG_TRADENPC ) ;
	m_TradeGriNpc.SetEnable ( false ) ;
	m_TradeGriMpc.MoveWindow ( 56, 310, 169, 169, true ) ;
	m_TradeGriMpc.Init ( rect.left, rect.top, 5, 5, DLG_TRADEMPC ) ;
	m_TradeGriMpc.SetPickEnable ( false ) ;

	m_TradeEdtMpcMoney.Init ( rect.left, rect.top, NULL, 0x000000, 0xffffff ) ;
	m_TradeEdtMpcMoney.SetOffset ( CPoint ( 1, 0 ) ) ;
	m_TradeEdtMpcMoney.SetLimitText ( 8 ) ;

	m_TradeStaMpcName.Init ( rect.left, rect.top ) ;
	m_TradeStaMpcName.SetFontColor ( 0xffffff ) ;
	m_TradeStaNpcName.Init ( rect.left, rect.top ) ;
	m_TradeStaNpcName.SetFontColor ( 0xffffff ) ;
	m_TradeStaNpcMoney.Init ( rect.left, rect.top ) ;
	m_TradeStaNpcMoney.SetFontColor ( 0xffffff ) ;
	m_TradeStaNpcAgree.Init ( rect.left, rect.top, 1, "Button140" ) ;

	m_TradeBtnMpcAgree.Init ( rect.left, rect.top, "Button140" ) ;
	m_TradeBtnMoneyMpcOk.Init ( rect.left, rect.top, "Button8" ) ;
	m_TradeBtnMoneyNpcOk.Init ( rect.left, rect.top, "Button8" ) ;
	m_TradeCloseB.Init ( rect.left, rect.top, "Button540" ) ;

	m_TradeImgNpcFace.Init ( rect.left, rect.top, NULL, FACE_IMAGE, -1 ) ;
	m_TradeImgMpcFace.Init ( rect.left, rect.top, NULL, FACE_IMAGE, -1 ) ;

	return TRUE;
}

void CDlgTrade::Show()
{
	if ( m_bShow )
	{
		CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
													  "Dialog14",
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni == NULL )
			return ;
		ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y + 256 ) ;
		m_TradeGriNpc.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_TradeGriMpc.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_TradeEdtMpcMoney.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_TradeStaNpcName.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_TradeStaMpcName.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_TradeStaNpcMoney.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_TradeStaNpcAgree.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_TradeBtnMpcAgree.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_TradeBtnMoneyMpcOk.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_TradeBtnMoneyNpcOk.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_TradeCloseB.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_TradeImgNpcFace.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_TradeImgMpcFace.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
}

void CDlgTrade::OnTradeBtnClose()
{
	g_objHero.QuitTrade () ;
}

void CDlgTrade::SetMpcGridContain()
{
	m_TradeGriMpc.RemoveIcon ( 0, 0, true ) ;
	int nAmount = g_objHero.GetHeroTradeItemAmount () ;
	if ( nAmount == 25 )
	{
		g_objGameMsg.AddMsg ( g_objGameDataSet.GetStr ( 10390 ), 2005, 0xFF0000, 0, false ) ;
		m_TradeGriMpc.SetEnable ( false ) ;
	}
	for ( int i = m_nMpcPage; i < nAmount; i++ )
		m_TradeGriMpc.InsertIcon ( 1, 1, g_objHero.GetHeroTradeItemByIndex ( i )->GetTypeID (), i - m_nMpcPage, ICON_TYPE_TRADE, true ) ;
}

void CDlgTrade::SetNpcGridContain()
{
	m_TradeGriNpc.RemoveIcon ( 0, 0, true ) ;
	int nAmount = g_objHero.GetPlayerTradeItemAmount () ;
	for ( int i = m_nNpcPage; i < nAmount; i++ )
		m_TradeGriNpc.InsertIcon ( 1, 1, g_objHero.GetPlayerTradeItemByIndex ( i )->GetTypeID (), i - m_nNpcPage, ICON_TYPE_TRADE, true ) ;
}

HBRUSH CDlgTrade::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush ;
}

void CDlgTrade::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgTrade::SetNpcMoney()
{
	char strText[16] ;
	itoa ( g_objHero.GetPlayerTradeMoney (), strText, 10 ) ;
	m_TradeStaNpcMoney.SetWindowText ( strText ) ;
	m_TradeBtnMoneyNpcOk.SetCurFrame ( 1 ) ;
}

void CDlgTrade::SetMpcMoney()
{
	char strText[16] ;
	itoa ( g_objHero.GetHeroTradeMoney (), strText, 10 ) ;
	m_TradeEdtMpcMoney.SetWindowText ( strText ) ;
}

void CDlgTrade::OnTradeBtnMpcagree()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	if ( !m_bMoneyAdd && m_TradeEdtMpcMoney.GetWindowTextLength () != 0 )
	{
		g_objGameMsg.AddMsg ( g_objGameDataSet.GetStr ( 10046 ), 2005, 0xFF0000, 0, false ) ;
		return ;
	}
	g_objHero.AgreeTrade () ;
	m_TradeBtnMpcAgree.EnableWindow ( false ) ;
	m_TradeBtnMpcAgree.SetCurFrame ( 1 ) ;
	m_TradeGriMpc.SetEnable ( false ) ;
	m_TradeEdtMpcMoney.EnableWindow ( false ) ;
	m_TradeBtnMoneyMpcOk.EnableWindow ( false ) ;
}

void CDlgTrade::ResetTrade()
{
	m_nNpcPage = 0 ;
	m_nMpcPage = 0 ;
	m_TradeStaNpcAgree.RemoveImage () ;
	m_TradeGriNpc.RemoveIcon ( 0, 0, true ) ;
	m_TradeGriMpc.RemoveIcon ( 0, 0, true ) ;
	m_TradeGriMpc.SetEnable ( true ) ;
	m_TradeBtnMpcAgree.EnableWindow ( true ) ;
	m_TradeBtnMpcAgree.SetCurFrame ( 0 ) ;
	m_TradeBtnMoneyMpcOk.EnableWindow ( true ) ;
	m_TradeBtnMoneyMpcOk.SetCurFrame ( 0 ) ;
	m_TradeBtnMoneyNpcOk.SetCurFrame ( 0 ) ;
	m_TradeEdtMpcMoney.EnableWindow ( true ) ;
	m_TradeEdtMpcMoney.SetWindowText ( NULL ) ;
	m_TradeStaNpcMoney.SetWindowText ( NULL ) ;
	m_bMoneyAdd = false ;
}

void CDlgTrade::OnTradeCloseb()
{
	DXPlaySound ( "Sound/delete.wav" ) ;
	CDlgTrade::OnTradeBtnClose () ;
}

void CDlgTrade::OnBtnHelp()
{
	CDlgTrade::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_HELPDLG_SHOW, DLG_TRADE ) ;
}

void CDlgTrade::OnTradeBtnMoneympcok()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	char strMpcMoney[16] ;
	m_TradeEdtMpcMoney.GetWindowText ( strMpcMoney, 16 ) ;
	int nMoney = atoi ( strMpcMoney ) ;
	if ( nMoney > 0 && ( DWORD )nMoney <= g_objHero.GetMoney () )
	{
		m_TradeEdtMpcMoney.EnableWindow ( false ) ;
		m_TradeBtnMoneyMpcOk.EnableWindow ( false ) ;
		m_TradeBtnMoneyMpcOk.SetCurFrame ( 1 ) ;
		g_objHero.AddHeroTradeMoney ( nMoney ) ;
		m_bMoneyAdd = true ;
	}
	else
	{
		m_TradeEdtMpcMoney.SetWindowText ( "" ) ;
		g_objGameMsg.AddMsg ( g_objGameDataSet.GetStr ( 10045 ), 2005, 0xFF0000, 0, false ) ;
	}
}
