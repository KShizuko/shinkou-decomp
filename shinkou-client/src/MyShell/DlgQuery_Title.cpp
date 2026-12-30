#include "stdafx.h"
#include "MyShell.h"
#include "DlgQuery_Title.h"

#include "Hero.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgQuery_Title::CDlgQuery_Title(CWnd* pParent )
	: CDialog(CDlgQuery_Title::IDD, pParent)
{
	m_Pnt = CPoint ( 0, 0 ) ;
	m_nCurTitle = -1 ;
}


void CDlgQuery_Title::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_QTITLE_STA_TITLE, m_StaTitle);
	DDX_Control(pDX, IDC_QTITLE_LST_TITLE, m_LstTitle);
	DDX_Control(pDX, IDC_BTN_SHOW, m_BtnShow);
}

BEGIN_MESSAGE_MAP(CDlgQuery_Title, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_BTN_SHOW, OnBtnShow)
END_MESSAGE_MAP()

HBRUSH CDlgQuery_Title::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;

	return g_StockBrush ;
}

LRESULT CDlgQuery_Title::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_COMMAND:
		if ( wParam == 1 || wParam == 2 )
			return true ;
		break ;
	case CB_GETITEMDATA:
		m_nCurTitle = lParam ;
		break ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgQuery_Title::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgQuery_Title::GetWindowRect ( rect ) ;

	m_BtnShow.Init ( rect.left, rect.top, "Button90" ) ;
	m_StaTitle.Init ( rect.left, rect.top ) ;
	m_LstTitle.Init ( rect.left, rect.top, NULL, SIMPLE_LIST ) ;
	m_LstTitle.SetFontColor ( 0xFFFF00 ) ;

	return TRUE;
}

void CDlgQuery_Title::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgQuery_Title::Show(int x, int y)
{
	CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
												  "Dialog6",
												  EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return ;
	ShowAni->Show ( 0, m_Pnt.x + x, m_Pnt.y + y - 33 ) ;

	m_BtnShow.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaTitle.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_LstTitle.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
}

void CDlgQuery_Title::OnBtnShow()
{
	if ( m_nCurTitle != -1 )
		g_objHero.SelectHonorTitle ( g_objHero.GetHororTitleIndex ( m_nCurTitle ) ) ;
}
