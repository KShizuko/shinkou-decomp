#include "stdafx.h"
#include "MyShell.h"
#include "DlgQGood.h"

#include "Hero.h"
#include "Enemy.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifdef _SOUND_DISABLE
	#define DXPlaySound
#endif

CDlgQGood::CDlgQGood(CWnd* pParent )
	: CDialog(CDlgQGood::IDD, pParent)
{
	m_Pnt = CPoint ( 0, 0 ) ;
	m_nCurIndex = -1 ;
}


void CDlgQGood::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_HELP, m_BtnHelp);
	DDX_Control(pDX, IDC_STA_WORK, m_StaWork);
	DDX_Control(pDX, IDC_STA_STIRPS, m_StaStirps);
	DDX_Control(pDX, IDC_STA_MERLEV, m_StaMerLev);
	DDX_Control(pDX, IDC_STA_MEREXP, m_StaMerExp);
	DDX_Control(pDX, IDC_STA_LEV, m_StaLev);
	DDX_Control(pDX, IDC_STA_KNIGHT, m_StaKnight);
	DDX_Control(pDX, IDC_STA_FERE, m_StaFere);
	DDX_Control(pDX, IDC_STA_DUKE, m_StaDuke);
	DDX_Control(pDX, IDC_LST_ENEMY, m_LstEnemy);
	DDX_Control(pDX, IDC_IMG_HEADS, m_ImgHead);
	DDX_Control(pDX, IDC_BTN_DEL, m_BtnDel);
}

BEGIN_MESSAGE_MAP(CDlgQGood, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_BTN_DEL, OnBtnDel)
	ON_BN_CLICKED(IDC_BTN_HELP, OnBtnHelp)
END_MESSAGE_MAP()

LRESULT CDlgQGood::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 )
			return true ;
	}
	else if ( message == LB_SETSEL )
	{
		if ( wParam == 0 )
		{
			m_nCurIndex = lParam ;
			char strName[16] ;
			m_LstEnemy.GetText ( lParam, strName ) ;
			CEnemy* pEnemy = g_objHero.GetEnemyByName ( strName ) ;
			if ( pEnemy != NULL )
				g_objHero.QueryEnemy ( pEnemy->GetID () ) ;
		}
		else if ( ( int )wParam == -1 )
		{
			m_nCurIndex = lParam ;
			CDlgQGood::ClearEnemyInfo () ;
		}
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgQGood::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;

	return g_StockBrush ;
}

BOOL CDlgQGood::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgQGood::GetWindowRect ( rect ) ;

	m_ImgHead.Init ( rect.left, rect.top, NULL, FACE_IMAGE ) ;

	m_BtnDel.Init ( rect.left, rect.top, "Button838" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "Button4" ) ;

	m_StaWork.Init ( rect.left, rect.top ) ;
	m_StaStirps.Init ( rect.left, rect.top ) ;
	m_StaMerLev.Init ( rect.left, rect.top ) ;
	m_StaMerExp.Init ( rect.left, rect.top ) ;
	m_StaLev.Init ( rect.left, rect.top ) ;
	m_StaKnight.Init ( rect.left, rect.top ) ;
	m_StaFere.Init ( rect.left, rect.top ) ;
	m_StaDuke.Init ( rect.left, rect.top ) ;

	m_LstEnemy.Init ( rect.left, rect.top, NULL, 2 ) ;
	m_LstEnemy.SetFontColor ( 0xFFFFFF ) ;
	m_LstEnemy.SetParentCob ( this ) ;

	return TRUE;
}

void CDlgQGood::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgQGood::Show(int x, int y)
{
	CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
												  "Dialog8",
												  EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return ;
	ShowAni->Show ( 8, m_Pnt.x + x, m_Pnt.y + y - 22 ) ;

	m_BtnDel.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnHelp.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaWork.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaStirps.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaMerLev.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaMerExp.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaLev.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaKnight.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaFere.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaDuke.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_LstEnemy.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
}

void CDlgQGood::SetEnemyList()
{
	CDlgQGood::ClearEnemyInfo () ;
	m_LstEnemy.ResetContent () ;
	int nAmount = g_objHero.GetEnemyAmount () ;

	int nOnline = 0 ;
	int i ;
	for ( i = 0; i < nAmount; i++ )
	{
		CEnemy* pEnemy = g_objHero.GetEnemyByIndex ( i ) ;
		if ( pEnemy && pEnemy->IsOnline () )
			nOnline++ ;
	}
	int nOffLine = nOnline ;

	for ( i = 0; i < nAmount; i++ )
	{
		CEnemy* pEnemy = g_objHero.GetEnemyByIndex ( i ) ;
		if ( pEnemy )
		{
			char strListData[64] ;
			strcpy ( strListData, pEnemy->GetName () ) ;
			if ( pEnemy->IsOnline () )
			{
				m_LstEnemy.InsertString ( 0, strListData ) ;
				m_LstEnemy.SetListRealIndex ( nOnline - 1, 1 ) ;
				nOnline-- ;
			}
			else
			{
				m_LstEnemy.AddString ( strListData ) ;
				m_LstEnemy.SetListRealIndex ( nOffLine, -1 ) ;
				nOffLine++ ;
			}
		}
	}
}

void CDlgQGood::SetEnemyInfo()
{
	char strName[16] ;
	m_LstEnemy.GetText ( m_nCurIndex, strName ) ;
	if ( strlen ( strName ) == 0 )
		return ;
	CEnemy* pEnemy = g_objHero.GetEnemyByName ( strName ) ;
	if ( pEnemy == NULL )
		return ;

	m_ImgHead.InsertImage ( NULL, pEnemy->GetFace (), pEnemy->GetLook (), false, 1 ) ;
	m_StaWork.SetWindowText ( pEnemy->GetProfessionalName () ) ;
	char strText[32] ;
	strncpy ( strText, g_objGameDataSet.GetStr ( 10519 + pEnemy->GetRace () ), sizeof ( strText ) - 1 ) ;
	strText[sizeof ( strText ) - 1] = 0 ;
	m_StaStirps.SetWindowText ( strText ) ;
	_itoa ( pEnemy->GetLevel (), strText, 10 ) ;
	m_StaLev.SetWindowText ( strText ) ;
	m_StaKnight.SetWindowText ( pEnemy->GetSyndicateName () ) ;
	m_StaFere.SetWindowText ( pEnemy->GetMate () ) ;
	m_StaDuke.SetWindowText ( pEnemy->GetRankName () ) ;
	_itoa ( pEnemy->GetInfo1 (), strText, 10 ) ;
	m_StaMerLev.SetWindowText ( strText ) ;
	_itoa ( pEnemy->GetInfo0 (), strText, 10 ) ;
	m_StaMerExp.SetWindowText ( strText ) ;
}

void CDlgQGood::ClearEnemyInfo()
{
	m_ImgHead.RemoveImage () ;
	m_StaWork.SetWindowText ( NULL ) ;
	m_StaStirps.SetWindowText ( NULL ) ;
	m_StaMerLev.SetWindowText ( NULL ) ;
	m_StaMerExp.SetWindowText ( NULL ) ;
	m_StaLev.SetWindowText ( NULL ) ;
	m_StaKnight.SetWindowText ( NULL ) ;
	m_StaFere.SetWindowText ( NULL ) ;
	m_StaDuke.SetWindowText ( NULL ) ;
}

void CDlgQGood::OnBtnDel()
{
	if ( m_nCurIndex == -1 )
		return ;
	char strName[32] ;
	m_LstEnemy.GetText ( m_nCurIndex, strName ) ;
	CEnemy* pEnemy = g_objHero.GetEnemyByName ( strName ) ;
	if ( pEnemy != NULL )
		g_objHero.DelEnemy ( pEnemy->GetID (), true ) ;
}

void CDlgQGood::OnBtnHelp()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	CDlgQGood::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_HELPDLG_SHOW, 8 ) ;
}
