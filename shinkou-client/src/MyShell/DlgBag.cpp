#include "stdafx.h"
#include "myshell.h"
#include "DlgBag.h"

#include "Hero.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgBag::CDlgBag(CWnd* pParent )
	: CDialog(CDlgBag::IDD, pParent)
{
	m_bShow = false ;
	m_nPage = 0 ;
}


void CDlgBag::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
	DDX_Control(pDX, IDC_PROGRESS_HP4, m_Grid);
}


BEGIN_MESSAGE_MAP(CDlgBag, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
END_MESSAGE_MAP()

LRESULT CDlgBag::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( m_bShow && !wParam )
			g_objHero.ResetPackage () ;
		m_bShow = wParam ;
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 )
			return true ;
	}

	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgBag::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush ;
}

BOOL CDlgBag::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgBag::GetWindowRect ( rect ) ;

	m_BtnClose.Init ( rect.left, rect.top, "Button540" ) ;

	return TRUE;
}

void CDlgBag::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgBag::Show()
{
	if ( m_bShow )
	{
		CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
													  "Dialog61",
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni == NULL )
			return ;
		ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		if ( m_nPage )
		{
			for ( int i = 0; i < m_nPage; i++ )
				ShowAni->Show ( 1, m_Pnt.x, m_Pnt.y + 30 + i * 34 ) ;
			m_Grid.Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
}

void CDlgBag::OnBtnClose()
{
	CDlgBag::EnableWindow ( false ) ;
}

void CDlgBag::SetPage( int nPage )
{
	CRect rect ;
	CDlgBag::GetWindowRect ( rect ) ;
	m_nPage = nPage ;

	m_Grid.MoveWindow ( 4, 32, 104, 34 * nPage - 1, true ) ;
	m_Grid.Init ( rect.left, rect.top, nPage, 3, DLG_BAG ) ;
}

void CDlgBag::SetPackage()
{
	m_Grid.RemoveIcon ( 0, 0, true ) ;
	for ( int i = 0; i < g_objHero.GetPackageItemAmount (); i++ )
	{
		CItem* pItem = g_objHero.GetPackageItemByIndex ( i ) ;
		if ( pItem )
			m_Grid.InsertIcon ( 1, 1, pItem->GetTypeID (), i, ICON_TYPE_DEPOT, true ) ;
	}
}
