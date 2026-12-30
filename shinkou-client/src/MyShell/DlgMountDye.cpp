#include "stdafx.h"
#include "myshell.h"
#include "DlgMountDye.h"

#include "Hero.h"
#include "NetCmd.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int MOUNTDYE_POS_DYE		= 301 ;
const int MOUNTDYE_POS_MOUNT	= 9 ;
const int MOUNTDYE_CASE_MOUNT	= 300 ;

CDlgMountDye::CDlgMountDye(CWnd* pParent )
	: CDialog(CDlgMountDye::IDD, pParent)
{
	m_bShow = false ;
	m_nPickUpItemID = -1 ;
}


void CDlgMountDye::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MOUNTDYE_IMG_DYE, m_ImgDye);
	DDX_Control(pDX, IDC_MOUNTDYE_IMG_MOUNT, m_ImgMount);
	DDX_Control(pDX, IDC_BTN_OK, m_BtnOk);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgMountDye, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_BTN_OK, OnBtnOk)
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
END_MESSAGE_MAP()

LRESULT CDlgMountDye::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		m_bShow = wParam ;
		if (wParam)
		{
			DXPlaySound ( "Sound/open.wav" ) ;
			CDlgMountDye::Reset() ;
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
			case MOUNTDYE_CASE_MOUNT:
				if ( pItem->GetTypeID() == 699101 )
				{
					m_ImgMount.InsertImage( NULL, m_nPickUpItemID, 0, true ) ;
					CDlgMountDye::GetParent()->PostMessage( WM_MY_MESSAGE, ON_ICON_DROP, DLG_ALL ) ;
					m_nPickUpItemID = -1 ;
				}
				break ;
			case MOUNTDYE_POS_DYE:
				if ( pItem->GetTypeID() / 10000 == 300 )
				{
					m_ImgDye.InsertImage( NULL, m_nPickUpItemID, 0, true ) ;
					CDlgMountDye::GetParent()->PostMessage( WM_MY_MESSAGE, ON_ICON_DROP, DLG_ALL ) ;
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

HBRUSH CDlgMountDye::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush;
}

BOOL CDlgMountDye::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgMountDye::GetWindowRect ( rect ) ;

	m_ImgDye.Init( rect.left, rect.top, NULL, ITEM_IMAGE ) ;
	m_ImgDye.SetItemPos( MOUNTDYE_POS_DYE ) ;
	m_ImgMount.Init( rect.left, rect.top, NULL, ITEM_IMAGE ) ;
	m_ImgMount.SetItemPos( MOUNTDYE_POS_MOUNT ) ;

	m_BtnOk.Init( rect.left, rect.top, "Button150" ) ;
	m_BtnClose.Init( rect.left, rect.top, "Button151" ) ;

	return TRUE;
}

void CDlgMountDye::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgMountDye::Show()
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

		m_ImgDye.Show( m_Pnt.x, m_Pnt.y ) ;
		m_ImgMount.Show( m_Pnt.x, m_Pnt.y ) ;

		m_BtnOk.Show( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show( m_Pnt.x, m_Pnt.y ) ;
	}
}

void CDlgMountDye::Reset()
{
	m_ImgMount.RemoveImage() ;
	m_ImgDye.RemoveImage() ;
	m_nPickUpItemID = -1 ;
}

void CDlgMountDye::OnBtnOk()
{
	if ( m_ImgMount.GetImageLoadState() && m_ImgDye.GetImageLoadState() )
	{
		CNetCmd::Cmd101( m_ImgMount.GetImageRealID(), m_ImgDye.GetImageRealID() ) ;
	}
}

void CDlgMountDye::OnBtnClose()
{
	CDlgMountDye::EnableWindow( false ) ;
}
