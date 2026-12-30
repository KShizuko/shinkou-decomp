#include "stdafx.h"
#include "MyShell.h"
#include "DlgContactKnightageSub.h"

#include "Hero.h"
#include "GameMsg.h"
#include "shinkou_runtime.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifdef _SOUND_DISABLE
	#define DXPlaySound
#endif

CDlgContactKnightageSub::CDlgContactKnightageSub(CWnd* pParent )
	: CDialog(CDlgContactKnightageSub::IDD, pParent)
{
	m_Pnt = CPoint ( 0, 0 ) ;
}


void CDlgContactKnightageSub::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STA_JOB, m_StaJob);
	DDX_Control(pDX, IDC_STA_MONEY, m_StaMoney);
	DDX_Control(pDX, IDC_IMG_HEADS, m_ImgHead);
	DDX_Control(pDX, IDC_EDT_MONEY, m_EdtMoney);
	DDX_Control(pDX, IDC_BTN_SUB, m_BtnSub);
}

BEGIN_MESSAGE_MAP(CDlgContactKnightageSub, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_BTN_SUB, OnBtnSub)
END_MESSAGE_MAP()

LRESULT CDlgContactKnightageSub::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 )
			return true ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgContactKnightageSub::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;

	return g_StockBrush ;
}

BOOL CDlgContactKnightageSub::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgContactKnightageSub::GetWindowRect ( rect ) ;

	m_ImgHead.Init ( rect.left, rect.top, NULL, FACE_IMAGE ) ;

	m_StaJob.Init ( rect.left, rect.top ) ;
	m_StaMoney.Init ( rect.left, rect.top ) ;

	m_EdtMoney.Init ( rect.left, rect.top, NULL, 0xFFFF, 0xFFFFFF ) ;
	::SendMessage ( m_EdtMoney.m_hWnd, EM_LIMITTEXT, 15, 0 ) ;

	m_BtnSub.Init ( rect.left, rect.top, "Button88" ) ;

	return TRUE;
}

void CDlgContactKnightageSub::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgContactKnightageSub::Show(int x, int y)
{
	CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
												  "Dialog8",
												  EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return ;
	ShowAni->Show ( 1, m_Pnt.x + x - 14, m_Pnt.y + y - 32 ) ;

	if ( !m_ImgHead.GetImageLoadState () )
		m_ImgHead.InsertImage ( NULL, g_objHero.GetFace (), g_objHero.GetLook (), false, 1 ) ;
	m_ImgHead.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaJob.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaMoney.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_EdtMoney.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnSub.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
}

void CDlgContactKnightageSub::FlashInfo()
{
	m_ImgHead.InsertImage ( NULL, g_objHero.GetFace (), g_objHero.GetLook (), false, 1 ) ;
	char strText[32] ;
	_itoa ( g_objHero.GetSyndicateProffer (), strText, 10 ) ;
	m_StaJob.SetWindowText ( strText ) ;
	_itoa ( g_objHero.GetSyndicateFund (), strText, 10 ) ;
	m_StaMoney.SetWindowText ( strText ) ;
}

void CDlgContactKnightageSub::OnBtnSub()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	if ( g_objHero.GetSyndicateRank () == 0 )
		return ;
	char strMoney[32] ;
	m_EdtMoney.GetWindowText ( strMoney, 32 ) ;
	if ( strlen ( strMoney ) == 0 )
		return ;
	int nMoney = ShinkouAtoi ( strMoney ) ;
	if ( ( DWORD )nMoney < g_objHero.GetMoney () && nMoney > 0 )
	{
		g_objHero.SynContribute ( nMoney ) ;
		m_EdtMoney.SetWindowText ( "" ) ;
		CDlgContactKnightageSub::GetParent ()->GetParent ()->EnableWindow ( false ) ;
		g_objHero.QuerySynicateInfo () ;
	}
	else
		g_objGameMsg.AddMsg ( g_objGameDataSet.GetStr ( 10028 ), 2005, 0xFF0000, 0, false ) ;
}
