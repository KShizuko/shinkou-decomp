#include "stdafx.h"
#include "MyShell.h"
#include "DlgContactKnightageBasic.h"

#include "Hero.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgContactKnightageBasic::CDlgContactKnightageBasic(CWnd* pParent )
	: CDialog(CDlgContactKnightageBasic::IDD, pParent)
{
	m_Pnt = CPoint ( 0, 0 ) ;
}


void CDlgContactKnightageBasic::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STA_KNIGHTAGE, m_StaKnightage);
	DDX_Control(pDX, IDC_STA_MONEY, m_StaMoney);
	DDX_Control(pDX, IDC_STA_MEMNUM, m_StaMemNum);
	DDX_Control(pDX, IDC_STA_JOB, m_StaJob);
	DDX_Control(pDX, IDC_STA_EXPLOIT, m_StaExploit);
	DDX_Control(pDX, IDC_STA_COLONEL, m_StaColonel);
	DDX_Control(pDX, IDC_IMG_HEADS, m_ImgHead);
}

BEGIN_MESSAGE_MAP(CDlgContactKnightageBasic, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
END_MESSAGE_MAP()

LRESULT CDlgContactKnightageBasic::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 )
			return true ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgContactKnightageBasic::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;

	return g_StockBrush ;
}

BOOL CDlgContactKnightageBasic::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgContactKnightageBasic::GetWindowRect ( rect ) ;

	m_ImgHead.Init ( rect.left, rect.top, NULL, FACE_IMAGE ) ;

	m_StaKnightage.Init ( rect.left, rect.top ) ;
	m_StaMoney.Init ( rect.left, rect.top ) ;
	m_StaMemNum.Init ( rect.left, rect.top ) ;
	m_StaJob.Init ( rect.left, rect.top ) ;
	m_StaExploit.Init ( rect.left, rect.top ) ;
	m_StaColonel.Init ( rect.left, rect.top ) ;

	return TRUE;
}

void CDlgContactKnightageBasic::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgContactKnightageBasic::Show(int x, int y)
{
	CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
												  "Dialog8",
												  EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return ;
	ShowAni->Show ( 0, m_Pnt.x + x - 14, m_Pnt.y + y - 32 ) ;

	m_ImgHead.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaKnightage.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaMoney.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaMemNum.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaJob.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaExploit.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaColonel.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
}

void CDlgContactKnightageBasic::FlashInfo()
{
	m_ImgHead.InsertImage ( NULL, g_objHero.GetFace (), g_objHero.GetLook (), false, 1 ) ;
	m_StaKnightage.SetWindowText ( g_objHero.GetSyndicate () ) ;
	char strText[32] ;
	_itoa ( g_objHero.GetSyndicateFund (), strText, 10 ) ;
	m_StaMoney.SetWindowText ( strText ) ;
	_itoa ( g_objHero.GetSyndicatePopulation (), strText, 10 ) ;
	m_StaMemNum.SetWindowText ( strText ) ;
	m_StaJob.SetWindowText ( g_objHero.GetSyndicateTitle () ) ;
	_itoa ( g_objHero.GetSyndicateRank (), strText, 10 ) ;
	m_StaExploit.SetWindowText ( strText ) ;
	m_StaColonel.SetWindowText ( g_objHero.GetSyndicateLeaderName () ) ;
}
