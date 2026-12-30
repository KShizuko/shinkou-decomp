#include "stdafx.h"
#include "MyShell.h"
#include "DlgContact.h"

#include "Hero.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifdef _SOUND_DISABLE
	#define DXPlaySound
#endif

CDlgContact::CDlgContact(CWnd* pParent )
	: CDialog(CDlgContact::IDD, pParent)
{
	m_Pnt.x = 0 ;
	m_bShow = false ;
	m_Pnt.y = 0 ;
	m_fFrameStep = 0 ;
	m_nFrameMode = 0 ;
	m_nPntX = 0 ;
	m_btCurPage = 0xFF ;
}


void CDlgContact::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CONTACT_CHK_ENEMY, m_ChkEnemy);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
	DDX_Control(pDX, IDC_CHK_TEACHER, m_ChkTeacher);
	DDX_Control(pDX, IDC_CHK_KNIGHTAGE, m_ChkKnightage);
	DDX_Control(pDX, IDC_CHK_FRIEND, m_ChkFriend);
}

BEGIN_MESSAGE_MAP(CDlgContact, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_CHK_KNIGHTAGE, OnChkKnightage)
	ON_BN_CLICKED(IDC_CHK_TEACHER, OnChkTeacher)
	ON_BN_CLICKED(IDC_CHK_FRIEND, OnChkFriend)
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
	ON_BN_CLICKED(IDC_CONTACT_CHK_ENEMY, OnChkEnemy)
END_MESSAGE_MAP()

LRESULT CDlgContact::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		m_bShow = wParam ;
		if ( wParam == 0 )
		{
			DXPlaySound ( "Sound/close.wav" ) ;
			CDlgContact::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_RSIDEDLG_CLOSE ) ;
			if ( m_btCurPage == 2 )
				m_DlgFriend.m_nCurIndex = -1 ;
			else if ( m_btCurPage == 3 )
				m_DlgEnemy.m_nCurIndex = -1 ;
		}
		else
		{
			DXPlaySound ( "Sound/open.wav" ) ;
			m_dwLastShowTime = TimeGet () ;
			m_nFrameMode = 1 ;
			CRect rect ;
			CDlgContact::GetWindowRect ( rect ) ;
			m_nPntX = _SCR_WIDTH ;
			CDlgContact::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_RSIDEDLG_OPEN ) ;
		}
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 )
			return true ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgContact::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;

	return g_StockBrush ;
}

BOOL CDlgContact::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgContact::GetWindowRect ( rect ) ;

	m_fFrameStep = rect.Width () * 0.05f ;

	m_ChkTeacher.Init ( rect.left, rect.top, "Check80", 2 ) ;
	m_ChkKnightage.Init ( rect.left, rect.top, "Check81", 2 ) ;
	m_ChkFriend.Init ( rect.left, rect.top, "Check82", 2 ) ;
	m_ChkEnemy.Init ( rect.left, rect.top, "Check83", 2 ) ;

	m_BtnClose.Init ( rect.left, rect.top, "Button540" ) ;

	m_DlgKnightage.Create ( IDD_DIALOG_CONTACT_KNIGHTAGE, this ) ;
	m_DlgKnightage.GetWindowRect ( rect ) ;
	m_DlgKnightage.MoveWindow ( 0, 22, rect.Width (), rect.Height () ) ;
	m_DlgKnightage.ShowWindow ( SW_SHOW ) ;
	m_DlgKnightage.EnableWindow ( false ) ;

	m_DlgTeacher.Create ( IDD_DIALOG_CONTACT_TEACHER, this ) ;
	m_DlgTeacher.GetWindowRect ( rect ) ;
	m_DlgTeacher.MoveWindow ( 0, 22, rect.Width (), rect.Height () ) ;
	m_DlgTeacher.ShowWindow ( SW_SHOW ) ;
	m_DlgTeacher.EnableWindow ( false ) ;

	m_DlgFriend.Create ( IDD_DIALOG_CONTACT_FRIEND, this ) ;
	m_DlgFriend.GetWindowRect ( rect ) ;
	m_DlgFriend.MoveWindow ( 0, 22, rect.Width (), rect.Height () ) ;
	m_DlgFriend.ShowWindow ( SW_SHOW ) ;
	m_DlgFriend.EnableWindow ( false ) ;

	m_DlgEnemy.Create ( IDD_DIALOG_QGOOD, this ) ;
	m_DlgEnemy.GetWindowRect ( rect ) ;
	m_DlgEnemy.MoveWindow ( 0, 22, rect.Width (), rect.Height () ) ;
	m_DlgEnemy.ShowWindow ( SW_SHOW ) ;
	m_DlgEnemy.EnableWindow ( false ) ;

	CDlgContact::OnChkFriend () ;

	return TRUE;
}

void CDlgContact::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_nPntX = x ;
	m_Pnt.y = y ;
}

void CDlgContact::Show()
{
	if ( m_bShow )
	{
		if ( m_nFrameMode != 0 )
		{
			if ( TimeGet() - m_dwLastShowTime <= 300 )
			{
				m_Pnt.x = m_nPntX - ( TimeGet() - m_dwLastShowTime ) / 15 * m_fFrameStep ;
			}
			else
			{
				CRect rect ;
				CDlgContact::GetWindowRect ( rect ) ;
				m_Pnt.x = _SCR_WIDTH - rect.right + rect.left ;
				m_nFrameMode = 0 ;
			}
		}

		switch ( m_btCurPage )
		{
		case 0:
			m_DlgKnightage.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		case 1:
			m_DlgTeacher.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		case 2:
			m_DlgFriend.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		case 3:
			m_DlgEnemy.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		}

		m_ChkTeacher.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkKnightage.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkFriend.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkEnemy.Show ( m_Pnt.x, m_Pnt.y - 1 ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
}

void CDlgContact::OnBtnClose()
{
	DXPlaySound ( "Sound/delete.wav" ) ;
	CDlgContact::EnableWindow ( false ) ;
}

void CDlgContact::OnChkKnightage()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
	if ( m_btCurPage != 0 )
	{
		CDlgContact::HidePage ( m_btCurPage ) ;
		CDlgContact::ShowPage ( 0 ) ;
	}
	m_ChkKnightage.SetCheckValue ( 1 ) ;
	g_objHero.QuerySynicateInfo () ;
}

void CDlgContact::OnChkTeacher()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
	if ( m_btCurPage != 1 )
	{
		CDlgContact::HidePage ( m_btCurPage ) ;
		CDlgContact::ShowPage ( 1 ) ;
	}
	m_ChkTeacher.SetCheckValue ( 1 ) ;
}

void CDlgContact::OnChkFriend()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
	if ( m_btCurPage != 2 )
	{
		CDlgContact::HidePage ( m_btCurPage ) ;
		CDlgContact::ShowPage ( 2 ) ;
	}
	m_ChkFriend.SetCheckValue ( 1 ) ;
}

void CDlgContact::OnChkEnemy()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
	if ( m_btCurPage != 3 )
	{
		CDlgContact::HidePage ( m_btCurPage ) ;
		CDlgContact::ShowPage ( 3 ) ;
	}
	m_ChkEnemy.SetCheckValue ( 1 ) ;
}

void CDlgContact::HidePage(BYTE btPage)
{
	switch ( btPage )
	{
	case 0:
		m_ChkKnightage.SetCheckValue ( 0 ) ;
		m_DlgKnightage.EnableWindow ( false ) ;
		break ;
	case 1:
		m_ChkTeacher.SetCheckValue ( 0 ) ;
		m_DlgTeacher.EnableWindow ( false ) ;
		break ;
	case 2:
		m_ChkFriend.SetCheckValue ( 0 ) ;
		m_DlgFriend.EnableWindow ( false ) ;
		break ;
	case 3:
		m_ChkEnemy.SetCheckValue ( 0 ) ;
		m_DlgEnemy.EnableWindow ( false ) ;
		break ;
	}
}

void CDlgContact::ShowPage(BYTE btPage)
{
	m_btCurPage = btPage ;
	switch ( btPage )
	{
	case 0:
		m_DlgKnightage.EnableWindow ( true ) ;
		break ;
	case 1:
		m_DlgTeacher.EnableWindow ( true ) ;
		break ;
	case 2:
		m_DlgFriend.EnableWindow ( true ) ;
		break ;
	case 3:
		m_DlgEnemy.EnableWindow ( true ) ;
		break ;
	}
}
