#include "stdafx.h"
#include "myshell.h"
#include "DlgMpcBooth.h"

#include "Item.h"
#include "Hero.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgMpcBooth::CDlgMpcBooth(CWnd* pParent )
	: CDialog(CDlgMpcBooth::IDD, pParent)
{
	m_bShow = false ;
	m_nIconRealID = 0 ;
	m_nCurBase = 0 ;
	m_nCurRealID = 0 ;
	m_btMode = 0 ;
}


void CDlgMpcBooth::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MPCBOOTH_BTN_RECALL, m_MpcBoothBtnRecall);
	DDX_Control(pDX, IDC_STA_PRICE1, m_StaPrice1);
	DDX_Control(pDX, IDC_STA_PRICE2, m_StaPrice2);
	DDX_Control(pDX, IDC_STA_PRICE3, m_StaPrice3);
	DDX_Control(pDX, IDC_STA_PRICE4, m_StaPrice4);
	DDX_Control(pDX, IDC_STA_PRICE5, m_StaPrice5);
	DDX_Control(pDX, IDC_STA_PRICE6, m_StaPrice6);
	DDX_Control(pDX, IDC_MPCBOOTH_IMA_GOOD1, m_MpcBoothImaGood1);
	DDX_Control(pDX, IDC_MPCBOOTH_IMA_GOOD2, m_MpcBoothImaGood2);
	DDX_Control(pDX, IDC_MPCBOOTH_IMA_GOOD3, m_MpcBoothImaGood3);
	DDX_Control(pDX, IDC_MPCBOOTH_IMA_GOOD4, m_MpcBoothImaGood4);
	DDX_Control(pDX, IDC_MPCBOOTH_IMA_GOOD5, m_MpcBoothImaGood5);
	DDX_Control(pDX, IDC_MPCBOOTH_IMA_GOOD6, m_MpcBoothImaGood6);
	DDX_Control(pDX, IDC_MPCBOOTH_BTN_GETBACK1, m_BtnGetBack1);
	DDX_Control(pDX, IDC_MPCBOOTH_BTN_GETBACK2, m_BtnGetBack2);
	DDX_Control(pDX, IDC_MPCBOOTH_BTN_GETBACK3, m_BtnGetBack3);
	DDX_Control(pDX, IDC_MPCBOOTH_BTN_GETBACK4, m_BtnGetBack4);
	DDX_Control(pDX, IDC_MPCBOOTH_BTN_GETBACK5, m_BtnGetBack5);
	DDX_Control(pDX, IDC_MPCBOOTH_BTN_GETBACK6, m_BtnGetBack6);
	DDX_Control(pDX, IDC_MPCBOOTH_BTN_UP, m_MpcBoothBtnUp);
	DDX_Control(pDX, IDC_MPCBOOTH_BTN_DOWN, m_MpcBoothBtnDown);
	DDX_Control(pDX, IDC_MPCBOOTH_BTN_CLOSES, m_MpcBoothBtnCloseS);
}

BEGIN_MESSAGE_MAP(CDlgMpcBooth, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_MPCBOOTH_BTN_CLOSES, OnMpcboothBtnCloses)
	ON_BN_CLICKED(IDC_MPCBOOTH_BTN_UP, OnMpcboothBtnUp)
	ON_BN_CLICKED(IDC_MPCBOOTH_BTN_DOWN, OnMpcboothBtnDown)
	ON_BN_CLICKED(IDC_MPCBOOTH_BTN_GETBACK1, OnMpcboothBtnGetback1)
	ON_BN_CLICKED(IDC_MPCBOOTH_BTN_GETBACK2, OnMpcboothBtnGetback2)
	ON_BN_CLICKED(IDC_MPCBOOTH_BTN_GETBACK3, OnMpcboothBtnGetback3)
	ON_BN_CLICKED(IDC_MPCBOOTH_BTN_GETBACK4, OnMpcboothBtnGetback4)
	ON_BN_CLICKED(IDC_MPCBOOTH_BTN_GETBACK5, OnMpcboothBtnGetback5)
	ON_BN_CLICKED(IDC_MPCBOOTH_BTN_GETBACK6, OnMpcboothBtnGetback6)
	ON_BN_CLICKED(IDC_MPCBOOTH_IMA_GOOD1, OnMpcboothImaGood1)
	ON_BN_CLICKED(IDC_MPCBOOTH_IMA_GOOD2, OnMpcboothImaGood2)
	ON_BN_CLICKED(IDC_MPCBOOTH_IMA_GOOD3, OnMpcboothImaGood3)
	ON_BN_CLICKED(IDC_MPCBOOTH_IMA_GOOD4, OnMpcboothImaGood4)
	ON_BN_CLICKED(IDC_MPCBOOTH_IMA_GOOD5, OnMpcboothImaGood5)
	ON_BN_CLICKED(IDC_MPCBOOTH_IMA_GOOD6, OnMpcboothImaGood6)
	ON_BN_CLICKED(IDC_MPCBOOTH_BTN_RECALL, OnMpcboothBtnRecall)
END_MESSAGE_MAP()

LRESULT CDlgMpcBooth::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		m_bShow = wParam ;
		if ( wParam )
			DXPlaySound ( "Sound/open.wav" ) ;
		else
			DXPlaySound ( "Sound/close.wav" ) ;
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

HBRUSH CDlgMpcBooth::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush ;
}

BOOL CDlgMpcBooth::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgMpcBooth::GetWindowRect ( rect ) ;

	m_MpcBoothBtnUp.Init ( rect.left, rect.top, "Button111" ) ;
	m_MpcBoothBtnDown.Init ( rect.left, rect.top, "Button112" ) ;
	m_MpcBoothBtnCloseS.Init ( rect.left, rect.top, "Button540" ) ;
	m_MpcBoothBtnRecall.Init ( rect.left, rect.top, "Button342" ) ;
	m_BtnGetBack1.Init ( rect.left, rect.top, "Button341" ) ;
	m_BtnGetBack2.Init ( rect.left, rect.top, "Button341" ) ;
	m_BtnGetBack3.Init ( rect.left, rect.top, "Button341" ) ;
	m_BtnGetBack4.Init ( rect.left, rect.top, "Button341" ) ;
	m_BtnGetBack5.Init ( rect.left, rect.top, "Button341" ) ;
	m_BtnGetBack6.Init ( rect.left, rect.top, "Button341" ) ;

	m_MpcBoothImaGood1.Init ( rect.left, rect.top, NULL, ITEM_IMAGE, -1 ) ;
	m_MpcBoothImaGood2.Init ( rect.left, rect.top, NULL, ITEM_IMAGE, -1 ) ;
	m_MpcBoothImaGood3.Init ( rect.left, rect.top, NULL, ITEM_IMAGE, -1 ) ;
	m_MpcBoothImaGood4.Init ( rect.left, rect.top, NULL, ITEM_IMAGE, -1 ) ;
	m_MpcBoothImaGood5.Init ( rect.left, rect.top, NULL, ITEM_IMAGE, -1 ) ;
	m_MpcBoothImaGood6.Init ( rect.left, rect.top, NULL, ITEM_IMAGE, -1 ) ;

	m_StaPrice1.Init ( rect.left, rect.top, 0, 0 ) ;
	m_StaPrice2.Init ( rect.left, rect.top, 0, 0 ) ;
	m_StaPrice3.Init ( rect.left, rect.top, 0, 0 ) ;
	m_StaPrice4.Init ( rect.left, rect.top, 0, 0 ) ;
	m_StaPrice5.Init ( rect.left, rect.top, 0, 0 ) ;
	m_StaPrice6.Init ( rect.left, rect.top, 0, 0 ) ;

	return TRUE;
}

void CDlgMpcBooth::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgMpcBooth::Show()
{
	if ( m_bShow )
	{
		CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
													  "Dialog11",
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni == NULL )
			return ;
		ShowAni->Show ( 0, m_Pnt.x - 36, m_Pnt.y ) ;
		ShowAni->Show ( 1, m_Pnt.x, m_Pnt.y + 150 ) ;

		RECT rect = { 0, 0, 128, 128 } ;
		ShowAni->ShowEx ( 3, m_Pnt.x + 20, m_Pnt.y + 72, &rect, 64, 64 ) ;
		ShowAni->ShowEx ( 3, m_Pnt.x + 182, m_Pnt.y + 72, &rect, 64, 64 ) ;
		ShowAni->ShowEx ( 3, m_Pnt.x + 20, m_Pnt.y + 142, &rect, 64, 64 ) ;
		ShowAni->ShowEx ( 3, m_Pnt.x + 182, m_Pnt.y + 142, &rect, 64, 64 ) ;
		ShowAni->ShowEx ( 3, m_Pnt.x + 20, m_Pnt.y + 216, &rect, 64, 64 ) ;
		ShowAni->ShowEx ( 3, m_Pnt.x + 182, m_Pnt.y + 216, &rect, 64, 64 ) ;
		ShowAni->Show ( 6, m_Pnt.x + 90, m_Pnt.y + 72 ) ;
		ShowAni->Show ( 6, m_Pnt.x + 252, m_Pnt.y + 72 ) ;
		ShowAni->Show ( 6, m_Pnt.x + 90, m_Pnt.y + 142 ) ;
		ShowAni->Show ( 6, m_Pnt.x + 252, m_Pnt.y + 142 ) ;
		ShowAni->Show ( 6, m_Pnt.x + 90, m_Pnt.y + 216 ) ;
		ShowAni->Show ( 6, m_Pnt.x + 252, m_Pnt.y + 216 ) ;

		m_MpcBoothBtnUp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MpcBoothBtnDown.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MpcBoothBtnCloseS.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_MpcBoothBtnRecall.IsWindowEnabled () )
			m_MpcBoothBtnRecall.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnGetBack1.IsWindowEnabled () )
			m_BtnGetBack1.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnGetBack2.IsWindowEnabled () )
			m_BtnGetBack2.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnGetBack3.IsWindowEnabled () )
			m_BtnGetBack3.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnGetBack4.IsWindowEnabled () )
			m_BtnGetBack4.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnGetBack5.IsWindowEnabled () )
			m_BtnGetBack5.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnGetBack6.IsWindowEnabled () )
			m_BtnGetBack6.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_MpcBoothImaGood1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MpcBoothImaGood2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MpcBoothImaGood3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MpcBoothImaGood4.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MpcBoothImaGood5.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MpcBoothImaGood6.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_StaPrice1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPrice2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPrice3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPrice4.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPrice5.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPrice6.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
}

void CDlgMpcBooth::OnMpcboothBtnCloses()
{
	CDlgMpcBooth::EnableWindow ( false ) ;
	if ( m_btMode == 2 )
		g_objHero.m_objBooth.Close () ;
}

void CDlgMpcBooth::OnMpcboothBtnUp()
{
	if ( m_nCurBase > 0 )
	{
		CDlgMpcBooth::ClearMpcBooteh () ;
		m_nCurBase -= 6 ;
		CDlgMpcBooth::FillMpcBooth ( m_nCurBase + 6 ) ;
	}
}

void CDlgMpcBooth::OnMpcboothBtnDown()
{
	int nAmount = g_objHero.m_objBoothManager.GetItemAmount () ;
	if ( nAmount >= m_nCurBase + 6 )
	{
		CDlgMpcBooth::ClearMpcBooteh () ;
		m_nCurBase += 6 ;
		if ( nAmount > m_nCurBase + 6 )
			nAmount = m_nCurBase + 6 ;
		CDlgMpcBooth::FillMpcBooth ( nAmount ) ;
	}
}

void CDlgMpcBooth::OnMpcboothBtnGetback1()
{
	CDlgMpcBooth::GetBackItem ( m_nCurBase ) ;
}

void CDlgMpcBooth::OnMpcboothBtnGetback2()
{
	CDlgMpcBooth::GetBackItem ( m_nCurBase + 1 ) ;
}

void CDlgMpcBooth::OnMpcboothBtnGetback3()
{
	CDlgMpcBooth::GetBackItem ( m_nCurBase + 2 ) ;
}

void CDlgMpcBooth::OnMpcboothBtnGetback4()
{
	CDlgMpcBooth::GetBackItem ( m_nCurBase + 3 ) ;
}

void CDlgMpcBooth::OnMpcboothBtnGetback5()
{
	CDlgMpcBooth::GetBackItem ( m_nCurBase + 4 ) ;
}

void CDlgMpcBooth::OnMpcboothBtnGetback6()
{
	CDlgMpcBooth::GetBackItem ( m_nCurBase + 5 ) ;
}

#define SHINKOU_BOOTH_DROP( image )	\
	if ( g_bPickUp && !image.GetImageLoadState () && m_btMode == 1 )	\
	{	\
		m_nCurRealID = m_nIconRealID ;	\
		CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MPCBOOTH_ADDITEM ) ;	\
		CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_ICON_DROP, DLG_ALL ) ;	\
		CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_1003 ) ;	\
	}

void CDlgMpcBooth::OnMpcboothImaGood1()
{
	SHINKOU_BOOTH_DROP ( m_MpcBoothImaGood1 ) ;
}

void CDlgMpcBooth::OnMpcboothImaGood2()
{
	SHINKOU_BOOTH_DROP ( m_MpcBoothImaGood2 ) ;
}

void CDlgMpcBooth::OnMpcboothImaGood3()
{
	SHINKOU_BOOTH_DROP ( m_MpcBoothImaGood3 ) ;
}

void CDlgMpcBooth::OnMpcboothImaGood4()
{
	SHINKOU_BOOTH_DROP ( m_MpcBoothImaGood4 ) ;
}

void CDlgMpcBooth::OnMpcboothImaGood5()
{
	SHINKOU_BOOTH_DROP ( m_MpcBoothImaGood5 ) ;
}

void CDlgMpcBooth::OnMpcboothImaGood6()
{
	SHINKOU_BOOTH_DROP ( m_MpcBoothImaGood6 ) ;
}

void CDlgMpcBooth::OnMpcboothBtnRecall()
{
	g_objHero.m_objBoothManager.Close () ;
}

void CDlgMpcBooth::SetPickUpState( OBJID nIconRealID )
{
	m_nIconRealID = nIconRealID ;
}

void CDlgMpcBooth::SetMpcBooth()
{
	CDlgMpcBooth::ClearMpcBooteh () ;
	int nAmount = g_objHero.m_objBoothManager.GetItemAmount () ;
	if ( nAmount > m_nCurBase + 6 )
		nAmount = m_nCurBase + 6 ;
	CDlgMpcBooth::FillMpcBooth ( nAmount ) ;
}

void CDlgMpcBooth::ClearMpcBooteh()
{
	m_MpcBoothImaGood1.RemoveImage () ;
	m_MpcBoothImaGood2.RemoveImage () ;
	m_MpcBoothImaGood3.RemoveImage () ;
	m_MpcBoothImaGood4.RemoveImage () ;
	m_MpcBoothImaGood5.RemoveImage () ;
	m_MpcBoothImaGood6.RemoveImage () ;
	m_StaPrice1.SetWindowText ( NULL ) ;
	m_StaPrice2.SetWindowText ( NULL ) ;
	m_StaPrice3.SetWindowText ( NULL ) ;
	m_StaPrice4.SetWindowText ( NULL ) ;
	m_StaPrice5.SetWindowText ( NULL ) ;
	m_StaPrice6.SetWindowText ( NULL ) ;
	m_BtnGetBack1.EnableWindow ( false ) ;
	m_BtnGetBack2.EnableWindow ( false ) ;
	m_BtnGetBack3.EnableWindow ( false ) ;
	m_BtnGetBack4.EnableWindow ( false ) ;
	m_BtnGetBack5.EnableWindow ( false ) ;
	m_BtnGetBack6.EnableWindow ( false ) ;
}

int CDlgMpcBooth::GetMouseMoveIndex()
{
	if ( m_MpcBoothImaGood1.m_bMouseMove )
		return m_nCurBase ;
	if ( m_MpcBoothImaGood2.m_bMouseMove )
		return m_nCurBase + 1 ;
	if ( m_MpcBoothImaGood3.m_bMouseMove )
		return m_nCurBase + 2 ;
	if ( m_MpcBoothImaGood4.m_bMouseMove )
		return m_nCurBase + 3 ;
	if ( m_MpcBoothImaGood5.m_bMouseMove )
		return m_nCurBase + 4 ;
	if ( m_MpcBoothImaGood6.m_bMouseMove )
		return m_nCurBase + 5 ;
	return -1 ;
}

void CDlgMpcBooth::FillMpcBooth( int nEnd )
{
	for ( int i = m_nCurBase; i < nEnd; i++ )
	{
		if ( m_btMode == 1 )
			g_objHero.m_objBoothManager.GetItemByIndex ( i ) ;
		else if ( m_btMode == 2 )
			g_objHero.m_objBooth.GetItemByIndex ( i ) ;
	}
}

void CDlgMpcBooth::GetBackItem( int nIndex )
{
	if ( m_btMode == 1 )
	{
		CItem* pItem = g_objHero.m_objBoothManager.GetItemByIndex ( nIndex ) ;
		if ( pItem )
			g_objHero.m_objBoothManager.DelItem ( pItem->GetID (), true ) ;
	}
	else if ( m_btMode == 2 )
	{
		CItem* pItem = g_objHero.m_objBooth.GetItemByIndex ( nIndex ) ;
		if ( pItem )
			g_objHero.m_objBooth.BuyItem ( pItem->GetID () ) ;
	}
}
