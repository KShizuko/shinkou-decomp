#include "stdafx.h"
#include "MyShell.h"
#include "DlgQuery_Medal.h"

#include "Hero.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifdef _SOUND_DISABLE
	#define DXPlaySound
#endif

#define		MEDAL_POS_FIRST		201
#define		MEDAL_POS_SELECT	207

CDlgQuery_Medal::CDlgQuery_Medal(CWnd* pParent )
	: CDialog(CDlgQuery_Medal::IDD, pParent)
{
	m_Pnt = CPoint ( 0, 0 ) ;
	m_btCurPage = 0 ;
	m_nCurMedal = -1 ;
}


void CDlgQuery_Medal::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_UP, m_BtnUp);
	DDX_Control(pDX, IDC_BTN_DOWN, m_BtnDown);
	DDX_Control(pDX, IDC_BTN_CHOOSE, m_BtnChoose);
	DDX_Control(pDX, IDC_IMG_HONOR1, m_ImgHonor1);
	DDX_Control(pDX, IDC_IMG_HONOR2, m_ImgHonor2);
	DDX_Control(pDX, IDC_IMG_HONOR3, m_ImgHonor3);
	DDX_Control(pDX, IDC_IMG_HONOR4, m_ImgHonor4);
	DDX_Control(pDX, IDC_IMG_HONOR5, m_ImgHonor5);
	DDX_Control(pDX, IDC_IMG_HONOR6, m_ImgHonor6);
	DDX_Control(pDX, IDC_IMG_HONORB, m_ImgHonorB);
}

BEGIN_MESSAGE_MAP(CDlgQuery_Medal, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_BTN_CHOOSE, OnBtnChoose)
	ON_BN_CLICKED(IDC_BTN_DOWN, OnBtnDown)
	ON_BN_CLICKED(IDC_BTN_UP, OnBtnUp)
END_MESSAGE_MAP()

HBRUSH CDlgQuery_Medal::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;

	return g_StockBrush ;
}

BOOL CDlgQuery_Medal::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgQuery_Medal::GetWindowRect ( rect ) ;

	m_ImgHonor1.Init ( rect.left, rect.top, NULL, MEDAL_IMAGE ) ;
	m_ImgHonor1.SetItemPos ( MEDAL_POS_FIRST ) ;
	m_ImgHonor2.Init ( rect.left, rect.top, NULL, MEDAL_IMAGE ) ;
	m_ImgHonor2.SetItemPos ( MEDAL_POS_FIRST + 1 ) ;
	m_ImgHonor3.Init ( rect.left, rect.top, NULL, MEDAL_IMAGE ) ;
	m_ImgHonor3.SetItemPos ( MEDAL_POS_FIRST + 2 ) ;
	m_ImgHonor4.Init ( rect.left, rect.top, NULL, MEDAL_IMAGE ) ;
	m_ImgHonor4.SetItemPos ( MEDAL_POS_FIRST + 3 ) ;
	m_ImgHonor5.Init ( rect.left, rect.top, NULL, MEDAL_IMAGE ) ;
	m_ImgHonor5.SetItemPos ( MEDAL_POS_FIRST + 4 ) ;
	m_ImgHonor6.Init ( rect.left, rect.top, NULL, MEDAL_IMAGE ) ;
	m_ImgHonor6.SetItemPos ( MEDAL_POS_FIRST + 5 ) ;
	m_ImgHonorB.Init ( rect.left, rect.top, NULL, MEDAL_IMAGE ) ;
	m_ImgHonorB.SetItemPos ( MEDAL_POS_SELECT ) ;

	m_BtnChoose.Init ( rect.left, rect.top, "Button90" ) ;
	m_BtnUp.Init ( rect.left, rect.top, "Button559" ) ;
	m_BtnDown.Init ( rect.left, rect.top, "Button5510" ) ;

	return TRUE;
}

void CDlgQuery_Medal::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgQuery_Medal::Show(int x, int y)
{
	CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
												  "Dialog9",
												  EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return ;
	ShowAni->Show ( 0, m_Pnt.x + x, m_Pnt.y + y - 33 ) ;

	m_ImgHonor1.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_ImgHonor2.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_ImgHonor3.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_ImgHonor4.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_ImgHonor5.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_ImgHonor6.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_ImgHonorB.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;

	switch ( m_nCurMedal )
	{
	case MEDAL_POS_FIRST:
		m_ImgHonor1.ShowFocus () ;
		break ;
	case MEDAL_POS_FIRST + 1:
		m_ImgHonor2.ShowFocus () ;
		break ;
	case MEDAL_POS_FIRST + 2:
		m_ImgHonor3.ShowFocus () ;
		break ;
	case MEDAL_POS_FIRST + 3:
		m_ImgHonor4.ShowFocus () ;
		break ;
	case MEDAL_POS_FIRST + 4:
		m_ImgHonor5.ShowFocus () ;
		break ;
	case MEDAL_POS_FIRST + 5:
		m_ImgHonor6.ShowFocus () ;
		break ;
	case MEDAL_POS_SELECT:
		m_ImgHonorB.ShowFocus () ;
		break ;
	}

	m_BtnChoose.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnUp.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnDown.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
}

LRESULT CDlgQuery_Medal::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 )
			return true ;
	}
	else if ( message == WM_MY_MESSAGE )
	{
		if ( wParam == WM_LBUTTONDOWN )
			m_nCurMedal = lParam ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

void CDlgQuery_Medal::ShowMedal()
{
	CDlgQuery_Medal::ClearMedal () ;

	int nEnd = ( m_btCurPage + 1 ) * 6 ;
	if ( g_objHero.GetMedalAmount () <= ( DWORD )nEnd )
		nEnd = g_objHero.GetMedalAmount () ;

	for ( int i = m_btCurPage * 6; i < nEnd; i++ )
		CDlgQuery_Medal::SetMedal ( i % 6 + MEDAL_POS_FIRST, g_objHero.GetMedaleIndex ( i ) ) ;

	CDlgQuery_Medal::SetMedal ( MEDAL_POS_SELECT, g_objHero.GetMedalSelect () ) ;
}

void CDlgQuery_Medal::SetMedal(int nPos, DWORD dwMedal)
{
	switch ( nPos )
	{
	case MEDAL_POS_FIRST:
		m_ImgHonor1.InsertImage ( NULL, dwMedal ) ;
		break ;
	case MEDAL_POS_FIRST + 1:
		m_ImgHonor2.InsertImage ( NULL, dwMedal ) ;
		break ;
	case MEDAL_POS_FIRST + 2:
		m_ImgHonor3.InsertImage ( NULL, dwMedal ) ;
		break ;
	case MEDAL_POS_FIRST + 3:
		m_ImgHonor4.InsertImage ( NULL, dwMedal ) ;
		break ;
	case MEDAL_POS_FIRST + 4:
		m_ImgHonor5.InsertImage ( NULL, dwMedal ) ;
		break ;
	case MEDAL_POS_FIRST + 5:
		m_ImgHonor6.InsertImage ( NULL, dwMedal ) ;
		break ;
	case MEDAL_POS_SELECT:
		m_ImgHonorB.InsertImage ( NULL, dwMedal, 0, true ) ;
		break ;
	}
}

void CDlgQuery_Medal::ClearMedal()
{
	m_nCurMedal = -1 ;
	m_ImgHonor1.RemoveImage () ;
	m_ImgHonor2.RemoveImage () ;
	m_ImgHonor3.RemoveImage () ;
	m_ImgHonor4.RemoveImage () ;
	m_ImgHonor5.RemoveImage () ;
	m_ImgHonor6.RemoveImage () ;
	m_ImgHonorB.RemoveImage () ;
}

void CDlgQuery_Medal::OnBtnChoose()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	if ( m_nCurMedal != 1 )
		g_objHero.SelectMedal ( g_objHero.GetMedaleIndex ( m_nCurMedal + m_btCurPage * 6 - MEDAL_POS_FIRST ) ) ;
}

void CDlgQuery_Medal::OnBtnDown()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
	if ( g_objHero.GetMedalAmount () > ( DWORD )( ( m_btCurPage + 1 ) * 6 ) )
	{
		m_btCurPage++ ;
		CDlgQuery_Medal::ShowMedal () ;
	}
}

void CDlgQuery_Medal::OnBtnUp()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
	if ( m_btCurPage > 0 )
	{
		m_btCurPage-- ;
		CDlgQuery_Medal::ShowMedal () ;
	}
}
