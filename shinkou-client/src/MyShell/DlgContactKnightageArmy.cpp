#include "stdafx.h"
#include "MyShell.h"
#include "DlgContactKnightageArmy.h"

#include "Hero.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifdef _SOUND_DISABLE
	#define DXPlaySound
#endif

CDlgContactKnightageArmy::CDlgContactKnightageArmy(CWnd* pParent )
	: CDialog(CDlgContactKnightageArmy::IDD, pParent)
{
	m_Pnt = CPoint ( 0, 0 ) ;
}


void CDlgContactKnightageArmy::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDT_2, m_Edt2);
	DDX_Control(pDX, IDC_EDT_1, m_Edt1);
	DDX_Control(pDX, IDC_BTN_CHNAGE1, m_BtnChange1);
	DDX_Control(pDX, IDC_BTN_CHANGE2, m_BtnChange2);
}

BEGIN_MESSAGE_MAP(CDlgContactKnightageArmy, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_BTN_CHANGE2, OnBtnChange2)
	ON_BN_CLICKED(IDC_BTN_CHNAGE1, OnBtnChange1)
END_MESSAGE_MAP()

LRESULT CDlgContactKnightageArmy::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 )
			return true ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgContactKnightageArmy::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;

	return g_StockBrush ;
}

BOOL CDlgContactKnightageArmy::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgContactKnightageArmy::GetWindowRect ( rect ) ;

	m_BtnChange1.Init ( rect.left, rect.top, "Button817" ) ;
	m_BtnChange2.Init ( rect.left, rect.top, "Button817" ) ;

	m_Edt1.Init ( rect.left, rect.top, NULL, 0, 0xFFFFFF ) ;
	m_Edt1.SetMultiLine ( true ) ;
	::SendMessage ( m_Edt1.m_hWnd, EM_LIMITTEXT, 256, 0 ) ;

	m_Edt2.Init ( rect.left, rect.top, NULL, 0, 0xFFFFFF ) ;
	m_Edt2.SetMultiLine ( true ) ;
	::SendMessage ( m_Edt2.m_hWnd, EM_LIMITTEXT, 256, 0 ) ;

	return TRUE;
}

void CDlgContactKnightageArmy::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgContactKnightageArmy::Show(int x, int y)
{
	CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
												  "Dialog8",
												  EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return ;
	ShowAni->Show ( 4, m_Pnt.x + x - 14, m_Pnt.y + y - 32 ) ;

	if ( m_BtnChange1.IsWindowEnabled () )
		m_BtnChange1.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	if ( m_BtnChange2.IsWindowEnabled () )
		m_BtnChange2.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_Edt1.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_Edt2.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
}

void CDlgContactKnightageArmy::FlashWord()
{
	m_Edt2.SetWindowText ( g_objHero.GetSyndicateAnnounce () ) ;
	m_Edt1.SetWindowText ( g_objHero.GetSyndicateAnnounceLogin () ) ;
}

void CDlgContactKnightageArmy::OnBtnChange2()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	char strWord[256] ;
	m_Edt2.GetWindowText ( strWord, 256 ) ;
	if ( strlen ( strWord ) != 0 )
		g_objHero.SetSyndicateAnnounce ( strWord, true ) ;
}

void CDlgContactKnightageArmy::OnBtnChange1()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	char strWord[256] ;
	m_Edt1.GetWindowText ( strWord, 256 ) ;
	if ( strlen ( strWord ) != 0 )
		g_objHero.SetSyndicateAnnounceLogin ( strWord, true ) ;
}
