#include "stdafx.h"
#include "myshell.h"
#include "DlgIdentify.h"

#include "Hero.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgIdentify::CDlgIdentify(CWnd* pParent )
	: CDialog(CDlgIdentify::IDD, pParent)
{
	m_bShow = false ;
	m_nPickUpItemID = -1 ;
}


void CDlgIdentify::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_IMG_GOOD, m_ImgGood);
	DDX_Control(pDX, IDC_BTN_OK, m_BtnOk);
	DDX_Control(pDX, IDC_BTN_CANCEL, m_BtnCancel);
	DDX_Control(pDX, IDC_STA_IDENTMONEY, m_StaIdentMoney);
}


BEGIN_MESSAGE_MAP(CDlgIdentify, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_BTN_CANCEL, OnBtnCancel)
	ON_BN_CLICKED(IDC_BTN_OK, OnBtnOk)
END_MESSAGE_MAP()

LRESULT CDlgIdentify::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		m_bShow = wParam ;
		if (wParam)
		{
			DXPlaySound ( "Sound/open.wav" ) ;
			m_StaIdentMoney.SetWindowText( "0" ) ;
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
		if ( m_nPickUpItemID != -1 && !m_ImgGood.GetImageLoadState() )
		{
			if ( g_objHero.GetMoney() < 50 )
			{
				CDlgIdentify::GetParent()->PostMessage( WM_MY_MESSAGE, ON_MSG_109, 10024 ) ;
				CDlgIdentify::GetParent()->PostMessage( WM_MY_MESSAGE, ON_ICON_DROP, DLG_ALL ) ;
				return true ;
			}

			CItem *pItem = g_objHero.GetItem( m_nPickUpItemID ) ;
			if ( pItem !=NULL && pItem->TestStatus( _ITEM_STATUS_NOT_IDENT ) )
			{
				m_ImgGood.InsertImage( NULL, m_nPickUpItemID, 0, true ) ;
				CDlgIdentify::GetParent()->PostMessage( WM_MY_MESSAGE, ON_ICON_DROP, DLG_ALL ) ;
				char szMoney[16] ;
				_itoa( pItem->GetIdentCost(), szMoney, 10 ) ;
				m_StaIdentMoney.SetWindowText( szMoney ) ;
			}
			else
			{
				CDlgIdentify::GetParent()->PostMessage( WM_MY_MESSAGE, ON_MSG_109, 10025 ) ;
				CDlgIdentify::GetParent()->PostMessage( WM_MY_MESSAGE, ON_ICON_DROP, DLG_ALL ) ;
			}
		}
	}

	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgIdentify::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush;
}

BOOL CDlgIdentify::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgIdentify::GetWindowRect ( rect ) ;

	m_BtnOk.Init( rect.left, rect.top, "Button560" ) ;
	m_BtnCancel.Init( rect.left, rect.top, "Button540" ) ;

	m_ImgGood.Init( rect.left, rect.top, NULL, ITEM_IMAGE );
	m_ImgGood.InsertImage( NULL, 0, 0, true ) ;
	m_ImgGood.RemoveImage() ;
	m_StaIdentMoney.Init(rect.left,rect.top);

	return TRUE;
}

void CDlgIdentify::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgIdentify::Show()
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
			ShowAni->Show( 3,
						   m_Pnt.x + 104,
						   m_Pnt.y + 98 );
		}
		else
			return ;

		ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
												"Image560",
												EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			ShowAni->Show( 1,
						   m_Pnt.x + 104,
						   m_Pnt.y + 245 );
			ShowAni->Show( 0,
						   m_Pnt.x + 104,
						   m_Pnt.y + 245 );
		}

		m_BtnOk.Show( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel.Show( m_Pnt.x, m_Pnt.y ) ;

		m_ImgGood.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaIdentMoney.Show(m_Pnt.x, m_Pnt.y);
	}
}

void CDlgIdentify::SetPickUpItemID(int nID)
{
	m_nPickUpItemID = nID ;
}

void CDlgIdentify::OnBtnCancel()
{
	DXPlaySound ( "Sound/delete.wav" ) ;
	m_nPickUpItemID = -1 ;
	m_ImgGood.RemoveImage() ;
	CDlgIdentify::EnableWindow( false ) ;
	CDlgIdentify::GetParent()->PostMessage( WM_MY_MESSAGE, ON_EMBED_CLOSE, 0 ) ;
}

void CDlgIdentify::OnBtnOk()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	if ( m_ImgGood.GetImageLoadState() && m_nPickUpItemID != -1 )
	{
		g_objHero.IdentItem( m_nPickUpItemID ) ;
		m_nPickUpItemID = -1 ;
		m_ImgGood.RemoveImage() ;
	}
}
