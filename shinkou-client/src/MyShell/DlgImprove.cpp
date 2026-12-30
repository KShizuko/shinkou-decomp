#include "stdafx.h"
#include "myshell.h"
#include "DlgImprove.h"

#include "Hero.h"
#include "Item.h"
#include "GameMsg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgImprove::CDlgImprove(CWnd* pParent )
	: CDialog(CDlgImprove::IDD, pParent)
{
	m_bShow = false ;
	m_nIconRealID = 0 ;
	m_GoodID = 0 ;
	m_GemID[0] = 0 ;
	m_GemID[1] = 0 ;
	m_GemID[2] = 0 ;
	m_GemID[3] = 0 ;
}


void CDlgImprove::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_IMPROVE_IMA_GEM4, m_ImproveImaGem4);
	DDX_Control(pDX, IDC_IMPROVE_IMA_GEM3, m_ImproveImaGem3);
	DDX_Control(pDX, IDC_IMPROVE_IMA_GEM2, m_ImproveImaGem2);
	DDX_Control(pDX, IDC_IMPROVE_IMA_GEM, m_ImproveImaGem);
	DDX_Control(pDX, IDC_IMPROVE_BTN_CLOSEB, m_ImproveBtnCloseB);
	DDX_Control(pDX, IDC_IMPROVE_IMA_GOOD, m_ImproveImaGood);
	DDX_Control(pDX, IDC_IMPROVE_BTN_IMP, m_ImproveBtnImp);
}


BEGIN_MESSAGE_MAP(CDlgImprove, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_IMPROVE_BTN_CLOSEB, OnImproveBtnCloseb)
	ON_BN_CLICKED(IDC_IMPROVE_BTN_IMP, OnImproveBtnImp)
END_MESSAGE_MAP()

LRESULT CDlgImprove::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		m_bShow = wParam ;
		if ( wParam )
			DXPlaySound ( "Sound/open.wav" ) ;
		else
			DXPlaySound ( "Sound/close.wav" ) ;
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
	case WM_MY_MESSAGE:
		if ( wParam == WM_LBUTTONDOWN )
		{
			CItem* pItem = g_objHero.GetItem ( m_nIconRealID, true ) ;
			if ( pItem == NULL )
				return true ;
			switch ( lParam )
			{
			case 100:
				if ( pItem->GetSort() >= 1 && pItem->GetSort() <= 8 )
				{
					if ( pItem->GetAmount() != pItem->GetAmountLimit () )
					{
						g_objGameMsg.AddMsg ( g_objGameDataSet.GetStr ( 10373 ), 2005, 0xFF0000, 0, false ) ;
						return true ;
					}
					m_ImproveImaGood.InsertImage ( NULL, m_nIconRealID, 0, true ) ;
					m_GoodID = m_nIconRealID ;
					CDlgImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_ICON_DROP, DLG_ALL ) ;
				}
				break ;
			case 101:
				if ( CDlgImprove::TestGem ( pItem->GetTypeID (), pItem->GetID () ) )
				{
					m_ImproveImaGem.InsertImage ( NULL, m_nIconRealID, 0, true ) ;
					m_GemID[0] = m_nIconRealID ;
					CDlgImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_ICON_DROP, DLG_ALL ) ;
				}
				break ;
			case 102:
				if ( CDlgImprove::TestGem ( pItem->GetTypeID (), pItem->GetID () ) )
				{
					m_ImproveImaGem2.InsertImage ( NULL, m_nIconRealID, 0, true ) ;
					m_GemID[1] = m_nIconRealID ;
					CDlgImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_ICON_DROP, DLG_ALL ) ;
				}
				break ;
			case 103:
				if ( CDlgImprove::TestGem ( pItem->GetTypeID (), pItem->GetID () ) )
				{
					m_ImproveImaGem3.InsertImage ( NULL, m_nIconRealID, 0, true ) ;
					m_GemID[2] = m_nIconRealID ;
					CDlgImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_ICON_DROP, DLG_ALL ) ;
				}
				break ;
			case 104:
				if ( CDlgImprove::TestGem ( pItem->GetTypeID (), pItem->GetID () ) )
				{
					m_ImproveImaGem4.InsertImage ( NULL, m_nIconRealID, 0, true ) ;
					m_GemID[3] = m_nIconRealID ;
					CDlgImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_ICON_DROP, DLG_ALL ) ;
				}
				break ;
			}
		}
		break ;
	}

	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgImprove::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush;
}

BOOL CDlgImprove::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgImprove::GetWindowRect ( rect ) ;

	m_ImproveImaGood.Init ( rect.left, rect.top, NULL, ITEM_IMAGE ) ;
	m_ImproveImaGood.SetItemPos ( 100 ) ;
	m_ImproveImaGem.Init ( rect.left, rect.top, NULL, ITEM_IMAGE ) ;
	m_ImproveImaGem.SetItemPos ( 101 ) ;
	m_ImproveImaGem2.Init ( rect.left, rect.top, NULL, ITEM_IMAGE ) ;
	m_ImproveImaGem2.SetItemPos ( 102 ) ;
	m_ImproveImaGem3.Init ( rect.left, rect.top, NULL, ITEM_IMAGE ) ;
	m_ImproveImaGem3.SetItemPos ( 103 ) ;
	m_ImproveImaGem4.Init ( rect.left, rect.top, NULL, ITEM_IMAGE ) ;
	m_ImproveImaGem4.SetItemPos ( 104 ) ;

	m_ImproveBtnImp.Init ( rect.left, rect.top, "Button150" ) ;
	m_ImproveBtnCloseB.Init ( rect.left, rect.top, "Button151" ) ;

	return TRUE;
}

void CDlgImprove::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgImprove::Show()
{
	if ( m_bShow )
	{
		CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
														  "Dialog11",
														  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->Show ( 0, m_Pnt.x - 36, m_Pnt.y ) ;
		else
			return ;

		ShowAni->Show ( 1, m_Pnt.x, m_Pnt.y + 150 ) ;
		ShowAni->Show ( 3, m_Pnt.x + 32, m_Pnt.y + 100 ) ;
		RECT rect ;
		rect.left = 0 ;
		rect.top = 0 ;
		rect.right = 128 ;
		rect.bottom = 128 ;
		ShowAni->ShowEx ( 3, m_Pnt.x + 184, m_Pnt.y + 98, &rect, 64, 64 ) ;
		ShowAni->ShowEx ( 3, m_Pnt.x + 254, m_Pnt.y + 98, &rect, 64, 64 ) ;
		ShowAni->ShowEx ( 3, m_Pnt.x + 184, m_Pnt.y + 168, &rect, 64, 64 ) ;
		ShowAni->ShowEx ( 3, m_Pnt.x + 254, m_Pnt.y + 168, &rect, 64, 64 ) ;

		m_ImproveImaGem.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImproveImaGem2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImproveImaGem3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImproveImaGem4.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImproveImaGood.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_ImproveBtnImp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImproveBtnCloseB.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
}

BOOL CDlgImprove::TestGem(OBJID idType, OBJID idItem)
{
	if ( idItem == 0 || idItem == m_GemID[0] || idItem == m_GemID[1] || idItem == m_GemID[2] || idItem == m_GemID[3] )
	{
		g_objGameMsg.AddMsg ( g_objGameDataSet.GetStr ( 10060 ), 2005, 0xFF0000, 0, false ) ;
		return false ;
	}
	if ( idType == 2020013 || idType == 2020003 || idType == 2020011 ||
		 idType == 2020001 || idType == 2020002 || idType == 2020014 )
		return true ;
	return false ;
}

void CDlgImprove::ResetImproveDlg()
{
	m_ImproveImaGem4.RemoveImage () ;
	m_ImproveImaGem3.RemoveImage () ;
	m_ImproveImaGem2.RemoveImage () ;
	m_ImproveImaGem.RemoveImage () ;
	m_ImproveImaGood.RemoveImage () ;
	m_GoodID = 0 ;
	m_GemID[0] = 0 ;
	m_GemID[1] = 0 ;
	m_GemID[2] = 0 ;
	m_GemID[3] = 0 ;
}

void CDlgImprove::OnImproveBtnImp()
{
	if ( m_GoodID != 0 && ( m_GemID[0] != 0 || m_GemID[1] != 0 || m_GemID[2] != 0 || m_GemID[3] != 0 ) )
	{
		g_objHero.SendDataArray ( m_GoodID, m_GemID[0], m_GemID[1], m_GemID[2], m_GemID[3] ) ;
		CDlgImprove::ResetImproveDlg () ;
		CDlgImprove::EnableWindow ( false ) ;
	}
}

void CDlgImprove::OnImproveBtnCloseb()
{
	CDlgImprove::ResetImproveDlg () ;
	CDlgImprove::EnableWindow ( false ) ;
}

void CDlgImprove::SetPickUpState( OBJID nIconRealID )
{
	m_nIconRealID = nIconRealID ;
}

DWORD CDlgImprove::GetMouseMoveId()
{
	return 0 ;
}
