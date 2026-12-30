#include "stdafx.h"
#include "myshell.h"
#include "DlgGemRepair.h"

#include "Hero.h"
#include "NetCmd.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int GEMREPAIR_POS_ITEM	= 400 ;
const int GEMREPAIR_POS_GEM		= 401 ;

CDlgGemRepair::CDlgGemRepair(CWnd* pParent )
	: CDialog(CDlgGemRepair::IDD, pParent)
{
	m_bShow = false ;
	m_nPickUpItemID = -1 ;
}


void CDlgGemRepair::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_IMG_GOOD, m_ImgItem);
	DDX_Control(pDX, IDC_GEMREPAIR_IMG_GEM, m_ImgGem);
	DDX_Control(pDX, IDC_GEMREPAIR_BTN_REPAIR, m_BtnRepair);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgGemRepair, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_GEMREPAIR_BTN_REPAIR, OnBtnRepair)
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
END_MESSAGE_MAP()

LRESULT CDlgGemRepair::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		m_bShow = wParam ;
		if (wParam)
		{
			DXPlaySound ( "Sound/open.wav" ) ;
			CDlgGemRepair::ResetPickUpItem() ;
		}
		else
			DXPlaySound ( "Sound/close.wav" ) ;
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
		{
			return true ;
		}
		else if ( wParam == 2 )
		{
			return true ;
		}
	}
	else if ( message == WM_MY_MESSAGE )
	{
		if ( wParam == WM_LBUTTONDOWN && m_nPickUpItemID != -1 )
		{
			CItem* pItem = g_objHero.GetItem( m_nPickUpItemID ) ;
			if ( pItem == NULL )
				return true ;

			switch ( lParam )
			{
			case GEMREPAIR_POS_ITEM:
				if ( pItem->GetTypeID() / 10000 == 205 )
				{
					m_ImgItem.InsertImage( NULL, m_nPickUpItemID, 0, true ) ;
					CDlgGemRepair::GetParent()->PostMessage( WM_MY_MESSAGE, ON_ICON_DROP, DLG_ALL ) ;
					m_nPickUpItemID = -1 ;
				}
				break ;
			case GEMREPAIR_POS_GEM:
				if ( pItem->GetTypeID() == 2020011 || pItem->GetTypeID() == 2020002 || pItem->GetTypeID() == 2020014 )
				{
					m_ImgGem.InsertImage( NULL, m_nPickUpItemID, 0, true ) ;
					CDlgGemRepair::GetParent()->PostMessage( WM_MY_MESSAGE, ON_ICON_DROP, DLG_ALL ) ;
					m_nPickUpItemID = -1 ;
				}
				break ;
			default:
				break ;
			}
		}
	}

	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgGemRepair::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush;
}

BOOL CDlgGemRepair::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgGemRepair::GetWindowRect ( rect ) ;

	m_ImgItem.Init( rect.left, rect.top, NULL, ITEM_IMAGE ) ;
	m_ImgItem.SetItemPos( GEMREPAIR_POS_ITEM ) ;
	m_ImgGem.Init( rect.left, rect.top, NULL, ITEM_IMAGE ) ;
	m_ImgGem.SetItemPos( GEMREPAIR_POS_GEM ) ;

	m_BtnRepair.Init( rect.left, rect.top, "Button110" ) ;
	m_BtnClose.Init( rect.left, rect.top, "Button151" ) ;

	return TRUE;
}

void CDlgGemRepair::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgGemRepair::Show()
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
						   m_Pnt.y  );
			ShowAni->Show( 1,
						   m_Pnt.x,
						   m_Pnt.y + 150 );
			RECT rect = { 0, 0, 128, 128 } ;
			ShowAni->ShowEx( 3,
							 m_Pnt.x + 228,
							 m_Pnt.y + 130,
							 &rect,
							 64,
							 64 ) ;
			ShowAni->Show( 3,
						   m_Pnt.x + 50,
						   m_Pnt.y + 98 );
		}
		else
			return ;

		m_ImgItem.Show( m_Pnt.x, m_Pnt.y ) ;
		m_ImgGem.Show( m_Pnt.x, m_Pnt.y ) ;

		m_BtnRepair.Show( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show( m_Pnt.x, m_Pnt.y ) ;
	}
}

void CDlgGemRepair::ResetPickUpItem()
{
	m_nPickUpItemID = -1 ;
}

void CDlgGemRepair::OnBtnRepair()
{
	if ( m_ImgItem.GetImageLoadState() && m_ImgGem.GetImageLoadState() )
	{
		CNetCmd::Cmd100( m_ImgItem.GetImageRealID(), m_ImgGem.GetImageRealID() ) ;
	}
}

void CDlgGemRepair::OnBtnClose()
{
	CDlgGemRepair::EnableWindow( false ) ;
}
