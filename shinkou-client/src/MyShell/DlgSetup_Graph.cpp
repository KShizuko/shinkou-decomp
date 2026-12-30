#include "stdafx.h"
#include "myshell.h"
#include "DlgSetup_Graph.h"

#include "hero.h"
#include "Role.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgSetup_Graph::CDlgSetup_Graph(CWnd* pParent )
	: CDialog(CDlgSetup_Graph::IDD, pParent)
{
	m_Pnt = CPoint ( 0, 0 ) ;
}


void CDlgSetup_Graph::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_GRAPH_CHK_ITEMON, m_ChkItemOn);
	DDX_Control(pDX, IDC_GRAPH_CHK_ITEMOFF, m_ChkItemOff);
	DDX_Control(pDX, IDC_GRAPH_CHK_ON, m_ChkOn);
	DDX_Control(pDX, IDC_GRAPH_CHK_OFF, m_ChkOff);
	DDX_Control(pDX, IDC_GRAPH_CHK_SHADOWREAL, m_ChkShadowReal);
	DDX_Control(pDX, IDC_GRAPH_CHK_SHADOWSIMPLE, m_ChkShadowSimple);
	DDX_Control(pDX, IDC_GRAPH_CHK_PLAYERON, m_ChkPlayerOn);
	DDX_Control(pDX, IDC_GRAPH_CHK_HPBARON, m_ChkHpBarOn);
	DDX_Control(pDX, IDC_GRAPH_CHK_PLAYEROFF, m_ChkPlayerOff);
	DDX_Control(pDX, IDC_GRAPH_CHK_HPBAROFF, m_ChkHpBarOff);
}


BEGIN_MESSAGE_MAP(CDlgSetup_Graph, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_GRAPH_CHK_SHADOWREAL, OnChkShadowReal)
	ON_BN_CLICKED(IDC_GRAPH_CHK_SHADOWSIMPLE, OnChkShadowSimple)
	ON_BN_CLICKED(IDC_GRAPH_CHK_PLAYERON, OnChkPlayerOn)
	ON_BN_CLICKED(IDC_GRAPH_CHK_PLAYEROFF, OnChkPlayerOff)
	ON_BN_CLICKED(IDC_GRAPH_CHK_HPBARON, OnChkHpBarOn)
	ON_BN_CLICKED(IDC_GRAPH_CHK_HPBAROFF, OnChkHpBarOff)
	ON_BN_CLICKED(IDC_GRAPH_CHK_ON, OnChkOn)
	ON_BN_CLICKED(IDC_GRAPH_CHK_OFF, OnChkOff)
	ON_BN_CLICKED(IDC_GRAPH_CHK_ITEMON, OnChkItemOn)
	ON_BN_CLICKED(IDC_GRAPH_CHK_ITEMOFF, OnChkItemOff)
END_MESSAGE_MAP()

LRESULT CDlgSetup_Graph::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 )
		{
			return true ;
		}
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgSetup_Graph::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush;
}

BOOL CDlgSetup_Graph::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgSetup_Graph::GetWindowRect ( rect ) ;

	m_ChkShadowSimple.Init ( rect.left, rect.top, "Check100", 2 ) ;
	m_ChkPlayerOn.Init ( rect.left, rect.top, "Check100", 2 ) ;
	m_ChkHpBarOn.Init ( rect.left, rect.top, "Check100", 2 ) ;
	m_ChkOn.Init ( rect.left, rect.top, "Check100", 2 ) ;
	m_ChkItemOn.Init ( rect.left, rect.top, "Check100", 2 ) ;
	m_ChkShadowReal.Init ( rect.left, rect.top, "Check100", 2 ) ;
	m_ChkPlayerOff.Init ( rect.left, rect.top, "Check100", 2 ) ;
	m_ChkHpBarOff.Init ( rect.left, rect.top, "Check100", 2 ) ;
	m_ChkOff.Init ( rect.left, rect.top, "Check100", 2 ) ;
	m_ChkItemOff.Init ( rect.left, rect.top, "Check100", 2 ) ;

	CDlgSetup_Graph::OnChkShadowSimple () ;
	CDlgSetup_Graph::OnChkPlayerOff () ;
	CDlgSetup_Graph::OnChkHpBarOn () ;
	CDlgSetup_Graph::OnChkItemOff () ;

	return TRUE;
}

void CDlgSetup_Graph::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgSetup_Graph::Show(int x, int y)
{
	m_ChkShadowSimple.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	m_ChkPlayerOn.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	m_ChkHpBarOn.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	m_ChkShadowReal.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	m_ChkPlayerOff.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	m_ChkHpBarOff.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	m_ChkOff.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	m_ChkOn.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	m_ChkItemOn.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	m_ChkItemOff.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
}

void CDlgSetup_Graph::OnChkShadowReal()
{
	m_ChkShadowReal.SetCheckValue ( 1 ) ;
	m_ChkShadowSimple.SetCheckValue ( 0 ) ;
	CRole::s_nShadowType = CRole::SHADOW_REAL ;
}

void CDlgSetup_Graph::OnChkShadowSimple()
{
	m_ChkShadowReal.SetCheckValue ( 0 ) ;
	m_ChkShadowSimple.SetCheckValue ( 1 ) ;
	CRole::s_nShadowType = CRole::SHADOW_SIMPLE ;
}

void CDlgSetup_Graph::OnChkPlayerOn()
{
	m_ChkPlayerOn.SetCheckValue ( 1 ) ;
	m_ChkPlayerOff.SetCheckValue ( 0 ) ;
	CDlgSetup_Graph::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_SETUP_SHIFT, 1 ) ;
}

void CDlgSetup_Graph::OnChkPlayerOff()
{
	m_ChkPlayerOn.SetCheckValue ( 0 ) ;
	m_ChkPlayerOff.SetCheckValue ( 1 ) ;
	CDlgSetup_Graph::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_SETUP_SHIFT, 0 ) ;
}

void CDlgSetup_Graph::OnChkHpBarOn()
{
	m_ChkHpBarOn.SetCheckValue ( 1 ) ;
	m_ChkHpBarOff.SetCheckValue ( 0 ) ;
	g_objHero.OpenHpBar () ;
}

void CDlgSetup_Graph::OnChkHpBarOff()
{
	m_ChkHpBarOn.SetCheckValue ( 0 ) ;
	m_ChkHpBarOff.SetCheckValue ( 1 ) ;
	g_objHero.CloseHpBar () ;
}

void CDlgSetup_Graph::OnChkOn()
{
	m_ChkOn.SetCheckValue ( 1 ) ;
	m_ChkOff.SetCheckValue ( 0 ) ;
}

void CDlgSetup_Graph::OnChkOff()
{
	m_ChkOn.SetCheckValue ( 0 ) ;
	m_ChkOff.SetCheckValue ( 1 ) ;
}

void CDlgSetup_Graph::OnChkItemOn()
{
	m_ChkItemOn.SetCheckValue ( 1 ) ;
	m_ChkItemOff.SetCheckValue ( 0 ) ;
	CDlgSetup_Graph::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_90, 1 ) ;
}

void CDlgSetup_Graph::OnChkItemOff()
{
	m_ChkItemOn.SetCheckValue ( 0 ) ;
	m_ChkItemOff.SetCheckValue ( 1 ) ;
	CDlgSetup_Graph::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_90, 0 ) ;
}
