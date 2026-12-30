#include "stdafx.h"
#include "MyShell.h"
#include "DlgNpcBuy.h"

#include "Hero.h"
#include "Shop.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgNpcBuy::CDlgNpcBuy(CWnd* pParent )
	: CDialog(CDlgNpcBuy::IDD, pParent)
{
	m_bShow = false ;
	m_Pnt = CPoint ( 0, 0 ) ;
	m_nCurrentAmount = SHOP_AMOUNT ;
}


void CDlgNpcBuy::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_NPCBUY_GRI_SALE, m_NpcBuySaleGri);
	DDX_Control(pDX, IDC_NPCBUY_BTN_CLOSE, m_NpcBuyCloseBtn);
	DDX_Control(pDX, IDC_NPCBUY_BTN_FIX, m_NpcBuyFixBtn);
	DDX_Control(pDX, IDC_NPCBUY_BTN_UP, m_NpcButUpBtn );
	DDX_Control(pDX, IDC_NPCBUY_BTN_DOWN,m_NpcButDownBtn ) ;
}


BEGIN_MESSAGE_MAP(CDlgNpcBuy, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_NPCBUY_BTN_CLOSE, OnNpcbuyBtnClose)
	ON_BN_DOUBLECLICKED(IDC_NPCBUY_GRI_SALE, OnDoubleclickedNpcbuyGriSale)
	ON_BN_CLICKED(IDC_NPCBUY_BTN_FIX, OnNpcbuyBtnFix)
	ON_BN_CLICKED(IDC_NPCBUY_BTN_UP, OnNpcbuyBtnUp)
	ON_BN_CLICKED(IDC_NPCBUY_BTN_DOWN, OnNpcbuyBtnDown)
	ON_BN_CLICKED(IDC_BTN_HELP, OnBtnHelp)
END_MESSAGE_MAP()

BOOL CDlgNpcBuy::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgNpcBuy::GetWindowRect ( rect ) ;

	m_NpcBuySaleGri.MoveWindow ( 32, 90, 237, 179, true ) ;
	m_NpcBuySaleGri.Init ( rect.left, rect.top, 5, 7, DLG_NPCBUY ) ;

	m_NpcBuyCloseBtn.Init ( rect.left, rect.top, "Button540" ) ;
	m_NpcBuyFixBtn.Init ( rect.left, rect.top, "Button110" ) ;
	m_NpcButUpBtn.Init ( rect.left, rect.top, "Button111" ) ;
	m_NpcButDownBtn.Init ( rect.left, rect.top, "Button112" ) ;

	return TRUE;
}

HBRUSH CDlgNpcBuy::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush ;
}

void CDlgNpcBuy::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

LRESULT CDlgNpcBuy::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		m_bShow = wParam ;
		if ( m_bShow )
			DXPlaySound ( "Sound/open.wav" ) ;
		else
			DXPlaySound ( "Sound/close.wav" ) ;
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
			return true ;
		else if ( wParam == 2 )
		{
			CDlgNpcBuy::OnNpcbuyBtnClose () ;
			return true ;
		}
	}

	return CDialog::WindowProc(message, wParam, lParam);
}

void CDlgNpcBuy::Show()
{
	if ( m_bShow )
	{
		CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
													  "Dialog11",
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			ShowAni->Show( 0,
						   m_Pnt.x - 36,
						   m_Pnt.y );
			ShowAni->Show( 1,
						   m_Pnt.x,
						   m_Pnt.y + 150 );
			ShowAni->Show( 5,
						   m_Pnt.x + 32,
						   m_Pnt.y + 90 );
		}
		else
			return ;

		m_NpcBuySaleGri.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_NpcBuyCloseBtn.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_NpcBuyFixBtn.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_NpcButUpBtn.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_NpcButDownBtn.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
}

void CDlgNpcBuy::OnNpcbuyBtnClose()
{
	DXPlaySound ( "Sound/delete.wav" ) ;
	CDlgNpcBuy::EnableWindow ( false ) ;
	CloseShop() ;
	CDlgNpcBuy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_NPCBUY_CLOSE ) ;
}

int CDlgNpcBuy::OpenShop(OBJID idNpc)
{
	if ( !g_objShop.Open( idNpc ) )
		return 0 ;
	DWORD dwItemAmount = g_objShop.GetItemAmount () ;
	int nRealAmount = ( dwItemAmount > SHOP_AMOUNT ) ? SHOP_AMOUNT : dwItemAmount ;
	for ( int i = 0; i < nRealAmount; i++ )
	{
		CItem *pItem = g_objShop.GetItem( i ) ;
		if ( pItem != NULL )
		{
			OBJID ItemTypeID = pItem->GetTypeID() ;
			int nIndex = m_NpcBuySaleGri.InsertIcon ( 1, 1, ItemTypeID, i, ICON_TYPE_SHOP ) ;
			m_NpcBuySaleGri.SetIconRealID( nIndex, pItem->GetID() ) ;
		}
	}
	return 1 ;
}

void CDlgNpcBuy::CloseShop()
{
	g_objShop.Close() ;
	m_NpcBuySaleGri.RemoveIcon ( 0, 0, true ) ;
	m_nCurrentAmount = SHOP_AMOUNT ;
}

void CDlgNpcBuy::OnDoubleclickedNpcbuyGriSale()
{
}

void CDlgNpcBuy::OnNpcbuyBtnFix()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	CDlgNpcBuy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_NPCBUY_FIX ) ;
}

void CDlgNpcBuy::OnNpcbuyBtnUp()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
	if ( m_nCurrentAmount > SHOP_AMOUNT )
	{
		m_NpcBuySaleGri.RemoveIcon ( 0, 0, true ) ;
		m_nCurrentAmount -= SHOP_AMOUNT ;
		for ( int i = m_nCurrentAmount - SHOP_AMOUNT; i < m_nCurrentAmount; i++ )
		{
			CItem *pItem = g_objShop.GetItem( i ) ;
			if ( pItem != NULL )
			{
				OBJID ItemTypeID = pItem->GetTypeID() ;
				int nIndex = m_NpcBuySaleGri.InsertIcon ( 1, 1, ItemTypeID, i, ICON_TYPE_SHOP ) ;
				m_NpcBuySaleGri.SetIconRealID( nIndex, pItem->GetID() ) ;
			}
		}
	}
}

void CDlgNpcBuy::OnNpcbuyBtnDown()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
	DWORD dwAmount = g_objShop.GetItemAmount () ;
	if ( dwAmount > m_nCurrentAmount )
	{
		m_NpcBuySaleGri.RemoveIcon ( 0, 0, true ) ;
		m_nCurrentAmount += SHOP_AMOUNT ;
		int nNextAmount = ( dwAmount > m_nCurrentAmount ) ? m_nCurrentAmount : dwAmount ;
		for ( int i = m_nCurrentAmount - SHOP_AMOUNT; i < nNextAmount; i++ )
		{
			CItem *pItem = g_objShop.GetItem( i ) ;
			if ( pItem != NULL )
			{
				OBJID ItemTypeID = pItem->GetTypeID() ;
				int nIndex = m_NpcBuySaleGri.InsertIcon ( 1, 1, ItemTypeID, i, ICON_TYPE_SHOP ) ;
				m_NpcBuySaleGri.SetIconRealID( nIndex, pItem->GetID() ) ;
			}
		}
	}
}

void CDlgNpcBuy::OnBtnHelp()
{
	CDlgNpcBuy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_HELPDLG_SHOW, DLG_NPCBUY ) ;
}