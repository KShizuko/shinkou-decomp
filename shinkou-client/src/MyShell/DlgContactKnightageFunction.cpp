#include "stdafx.h"
#include "MyShell.h"
#include "DlgContactKnightageFunction.h"

#include "GamePlayerSet.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifdef _SOUND_DISABLE
	#define DXPlaySound
#endif

CDlgContactKnightageFunction::CDlgContactKnightageFunction(CWnd* pParent )
	: CDialog(CDlgContactKnightageFunction::IDD, pParent)
{
	m_Pnt = CPoint ( 0, 0 ) ;
	m_btReserved = 0 ;
	m_nCurIndex = -1 ;
}


void CDlgContactKnightageFunction::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STA_MEMNUM, m_StaMemNum);
	DDX_Control(pDX, IDC_KNIGHTFUNC_STA_LEADER, m_StaLeader);
	DDX_Control(pDX, IDC_KNIGHTFUNC_LST_SUB, m_LstSub);
	DDX_Control(pDX, IDC_BTN_APPSUB, m_BtnAppSub);
	DDX_Control(pDX, IDC_BTN_APPNEAR, m_BtnAppNear);
	DDX_Control(pDX, IDC_BTN_REMOVE, m_BtnRemove);
	DDX_Control(pDX, IDC_BTN_BUILD, m_BtnBuild);
}

BEGIN_MESSAGE_MAP(CDlgContactKnightageFunction, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_BTN_APPSUB, OnBtnAppSub)
	ON_BN_CLICKED(IDC_BTN_BUILD, OnBtnBuild)
	ON_BN_CLICKED(IDC_BTN_REMOVE, OnBtnRemove)
	ON_BN_CLICKED(IDC_BTN_APPNEAR, OnBtnAppNear)
END_MESSAGE_MAP()

LRESULT CDlgContactKnightageFunction::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_COMMAND:
		if ( wParam == 1 || wParam == 2 )
			return true ;
		break ;
	case WM_ENABLE:
		break ;
	case CB_GETITEMDATA:
		m_nCurIndex = lParam ;
		break ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgContactKnightageFunction::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;

	return g_StockBrush ;
}

BOOL CDlgContactKnightageFunction::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgContactKnightageFunction::GetWindowRect ( rect ) ;

	m_BtnRemove.Init ( rect.left, rect.top, "Button819" ) ;
	m_BtnBuild.Init ( rect.left, rect.top, "Button818" ) ;
	m_BtnAppSub.Init ( rect.left, rect.top, "Button834" ) ;
	m_BtnAppNear.Init ( rect.left, rect.top, "Button835" ) ;

	m_StaLeader.Init ( rect.left, rect.top ) ;
	m_StaMemNum.Init ( rect.left, rect.top ) ;

	m_LstSub.Init ( rect.left, rect.top, NULL, 1 ) ;
	m_LstSub.SetFontColor ( 0xFFFFFF ) ;
	m_LstSub.SetParentCob ( this ) ;

	strcpy ( m_strCurName, "" ) ;

	return TRUE;
}

void CDlgContactKnightageFunction::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgContactKnightageFunction::Show(int x, int y)
{
	CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
												  "Dialog8",
												  EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return ;
	ShowAni->Show ( 9, m_Pnt.x + x - 14, m_Pnt.y + y - 32 ) ;

	m_BtnRemove.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnBuild.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnAppSub.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnAppNear.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaLeader.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaMemNum.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_LstSub.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
}

void CDlgContactKnightageFunction::OnBtnAppSub()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	CDlgContactKnightageFunction::GetParent ()->GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_130 ) ;
}

void CDlgContactKnightageFunction::OnBtnBuild()
{
}

void CDlgContactKnightageFunction::OnBtnRemove()
{
	CDlgContactKnightageFunction::GetParent ()->PostMessage ( WM_MY_MESSAGE, 1 ) ;
}

void CDlgContactKnightageFunction::FlashSubList()
{
	m_LstSub.ResetContent () ;
	for ( DWORD i = 0; i < g_objPlayerSet.GetSelfSyndicateAmount (); i++ )
	{
		for ( int j = 0; j < 10; j++ )
			m_LstSub.AddString ( g_objPlayerSet.GetSelfSyndicateNameByIndex ( i ) ) ;
	}
}

void CDlgContactKnightageFunction::OnBtnAppNear()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	if ( m_nCurIndex != -1 && strlen ( m_strCurName ) == 0 )
	{
		m_LstSub.GetText ( m_nCurIndex, m_strCurName ) ;
		CDlgContactKnightageFunction::GetParent ()->GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_132 ) ;
	}
}
