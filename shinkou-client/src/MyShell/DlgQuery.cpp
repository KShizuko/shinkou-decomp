#include "stdafx.h"
#include "MyShell.h"
#include "DlgQuery.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define		MY_QUERY_ROLE		1
#define		MY_QUERY_WEAPON		2
#define		MY_QUERY_MISSION	3
#define		MY_QUERY_SKILL		4
#define		MY_QUERY_TITLE		5

#ifdef _SOUND_DISABLE
	#define DXPlaySound
#endif

CDlgQuery::CDlgQuery(CWnd* pParent )
	: CDialog(CDlgQuery::IDD, pParent)
{
	m_bLoad = false ;
	m_bShow = false ;
	m_Pnt = CPoint ( 0, 0 ) ;
	m_dwLastShowTime = 0 ;
	m_fFrameStep = 0.0f ;
	m_nFrameMode = 0 ;
	m_nPntX = 0 ;
	m_btCurChildDlgID = 1 ;
}


void CDlgQuery::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_HELP, m_BtnHelp);
	DDX_Control(pDX, IDC_QUERY_TITLE, m_ChkTitle);
	DDX_Control(pDX, IDC_QUERY_SKILL, m_ChkHead);
	DDX_Control(pDX, IDC_QUERY_CLOSE, m_QueryCloseBtn);
	DDX_Control(pDX, IDC_QUERY_ROLE, m_ChkRole);
	DDX_Control(pDX, IDC_QUERY_WEAPON, m_ChkMedal);
	DDX_Control(pDX, IDC_QUERY_MISSION, m_ChkAttr);
}

BEGIN_MESSAGE_MAP(CDlgQuery, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_QUERY_CLOSE, OnQueryClose)
	ON_BN_CLICKED(IDC_QUERY_MISSION, OnChkAttr)
	ON_BN_CLICKED(IDC_QUERY_WEAPON, OnChkMedal)
	ON_BN_CLICKED(IDC_QUERY_ROLE, OnChkRole)
	ON_BN_CLICKED(IDC_QUERY_SKILL, OnChkHead)
	ON_BN_CLICKED(IDC_QUERY_TITLE, OnChkTitle)
	ON_BN_CLICKED(IDC_BTN_HELP, OnBtnHelp)
END_MESSAGE_MAP()

void CDlgQuery::Show()
{
	if ( m_bLoad && m_bShow )
	{
		if ( m_nFrameMode != 0 )
		{
			if ( TimeGet() - m_dwLastShowTime <= 300 )
			{
				m_Pnt.x = m_nPntX + ( TimeGet() - m_dwLastShowTime ) / 15 * m_fFrameStep ;
			}
			else
			{
				m_Pnt.x = 0 ;
				m_nFrameMode = 0 ;
			}
		}

		ShowChildDlg () ;

		m_QueryCloseBtn.Show( m_Pnt.x, m_Pnt.y ) ;
		m_ChkRole.Show(m_Pnt.x, m_Pnt.y);
		m_ChkMedal.Show(m_Pnt.x, m_Pnt.y);
		m_ChkAttr.Show(m_Pnt.x, m_Pnt.y);
		m_ChkHead.Show(m_Pnt.x, m_Pnt.y);
		m_ChkTitle.Show(m_Pnt.x, m_Pnt.y);
		m_BtnHelp.Show( m_Pnt.x, m_Pnt.y ) ;
	}
}

HBRUSH CDlgQuery::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush ;
}

BOOL CDlgQuery::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgQuery::GetWindowRect ( rect ) ;
	m_Height = rect.Height() ;
	m_Width = rect.Width() ;
	m_fFrameStep = ( float ) rect.Width () * 0.05f ;

	m_QueryCloseBtn.Init ( rect.left, rect.top, "Button540" ) ;

	m_ChkRole.Init(rect.left,rect.top,"Check61",2) ;
	m_ChkMedal.Init(rect.left,rect.top,"Check63",2) ;
	m_ChkAttr.Init(rect.left,rect.top,"Check64",2) ;
	m_ChkHead.Init(rect.left,rect.top,"Check65",2) ;
	m_ChkTitle.Init(rect.left,rect.top,"Check66",2) ;

	m_BtnHelp.Init ( rect.left, rect.top, "Button4" ) ;

	CRect childRect ;
	m_DlgRole.Create(IDD_DIALOG_QUERY_ROLE,this);
	m_DlgRole.GetWindowRect ( childRect ) ;
	m_DlgRole.MoveWindow ( 0, 33, childRect.Width (), childRect.Height (), true ) ;
	m_DlgRole.ShowWindow ( SW_SHOW ) ;
	m_DlgRole.EnableWindow ( false ) ;

	m_DlgMedal.Create(IDD_DIALOG_QUERY_WEAPON,this);
	m_DlgMedal.GetWindowRect ( childRect ) ;
	m_DlgMedal.MoveWindow ( 0, 33, childRect.Width (), childRect.Height (), true ) ;
	m_DlgMedal.ShowWindow ( SW_SHOW ) ;
	m_DlgMedal.EnableWindow ( false ) ;

	m_DlgAttr.Create(IDD_DIALOG_QUERY_MISSION,this);
	m_DlgAttr.GetWindowRect ( childRect ) ;
	m_DlgAttr.MoveWindow ( 0, 33, childRect.Width (), childRect.Height (), true ) ;
	m_DlgAttr.ShowWindow ( SW_SHOW ) ;
	m_DlgAttr.EnableWindow ( false ) ;

	m_DlgHead.Create(IDD_DIALOG_QUERY_SKILL,this);
	m_DlgHead.GetWindowRect ( childRect ) ;
	m_DlgHead.MoveWindow ( 0, 33, childRect.Width (), childRect.Height (), true ) ;
	m_DlgHead.ShowWindow ( SW_SHOW ) ;
	m_DlgHead.EnableWindow ( false ) ;

	m_DlgTitle.Create(IDD_DIALOG_QUERY_TITLE,this);
	m_DlgTitle.GetWindowRect ( childRect ) ;
	m_DlgTitle.MoveWindow ( 0, 33, childRect.Width (), childRect.Height (), true ) ;
	m_DlgTitle.ShowWindow ( SW_SHOW ) ;
	m_DlgTitle.EnableWindow ( false ) ;

	m_bLoad = true ;
	m_ChkRole.SetCheckValue ( 1 ) ;

	return TRUE;
}

void CDlgQuery::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_nPntX = x ;
	m_Pnt.y = y ;
}

void CDlgQuery::OnQueryClose()
{
	DXPlaySound( "Sound/delete.wav" ) ;
	CDlgQuery::EnableWindow( false ) ;
}



LRESULT CDlgQuery::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		{
			m_bShow = wParam ;
			if ( wParam == false )
			{
				DXPlaySound( "Sound/close.wav" ) ;
				CDlgQuery::HideCurDlg( m_btCurChildDlgID ) ;
			}
			else
			{
				DXPlaySound("Sound/open.wav");
				m_dwLastShowTime = TimeGet() ;
				m_nFrameMode = 1 ;
				CRect rect ;
				CDlgQuery::GetWindowRect( rect ) ;
				m_nPntX = rect.left - rect.right ;
				CDlgQuery::ShowCurDlg( m_btCurChildDlgID ) ;
			}
			if ( !m_bShow )
				CDlgQuery::SetAddPoint () ;
		}
		break ;
	case WM_COMMAND:
		{
			if ( wParam == 1 )
				return true ;
			else if ( wParam == 2 )
			{
				CDlgQuery::OnQueryClose () ;
				return true ;
			}
		}
		break ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

void CDlgQuery::ShowCurDlg(BYTE btCurDlgID)
{
	switch(btCurDlgID)
	{
	case 1:
		m_DlgRole.EnableWindow ( true ) ;
		break;
	case 2:
		m_DlgMedal.EnableWindow ( true ) ;
		break;
	case 3:
		m_DlgAttr.EnableWindow ( true ) ;
		break;
	case 4:
		m_DlgHead.EnableWindow ( true ) ;
		break;
	case 5:
		m_DlgTitle.EnableWindow ( true ) ;
		break;
	default:
		break;
	}
}

void CDlgQuery::HideCurDlg(BYTE btCurDlgID)
{
	switch(btCurDlgID)
	{
	case 1:
		m_DlgRole.EnableWindow ( false ) ;
		break;
	case 2:
		m_DlgMedal.EnableWindow ( false ) ;
		break;
	case 3:
		m_DlgAttr.EnableWindow ( false ) ;
		break;
	case 4:
		m_DlgHead.EnableWindow ( false ) ;
		break;
	case 5:
		m_DlgTitle.EnableWindow ( false ) ;
		break;
	default:
		break;
	}
}

void CDlgQuery::ShowChildDlg()
{
	switch( m_btCurChildDlgID )
	{
	case 1:
		m_DlgRole.Show(m_Pnt.x,m_Pnt.y);
		break;
	case 2:
		m_DlgMedal.Show(m_Pnt.x,m_Pnt.y);
		break;
	case 3:
		m_DlgAttr.Show(m_Pnt.x,m_Pnt.y);
		break;
	case 4:
		m_DlgHead.Show(m_Pnt.x,m_Pnt.y);
		break;
	case 5:
		m_DlgTitle.Show(m_Pnt.x,m_Pnt.y);
		break;
	default:
		break;
	}
}

void CDlgQuery::PopupCurChk(BYTE btCurDlgID)
{
	switch(btCurDlgID)
	{
	case 1:
		m_ChkRole.SetCheckValue(0);
		break;
	case 2:
		m_ChkMedal.SetCheckValue(0);
		break;
	case 3:
		m_ChkAttr.SetCheckValue(0);
		break;
	case 4:
		m_ChkHead.SetCheckValue(0);
		break;
	case 5:
		m_ChkTitle.SetCheckValue(0);
		break;
	default:
		break;
	}
}

void CDlgQuery::SetAddPoint()
{
}

void CDlgQuery::OnChkAttr()
{
	DXPlaySound( "Sound/pagelayout.wav" ) ;
	if ( m_btCurChildDlgID != MY_QUERY_MISSION )
	{
		PopupCurChk(m_btCurChildDlgID);
		HideCurDlg(m_btCurChildDlgID);
		m_btCurChildDlgID = MY_QUERY_MISSION;
		ShowCurDlg(m_btCurChildDlgID);
	}
	else
		m_ChkAttr.SetCheckValue(1);
}

void CDlgQuery::OnChkMedal()
{
	DXPlaySound( "Sound/pagelayout.wav" ) ;
	if ( m_btCurChildDlgID != MY_QUERY_WEAPON )
	{
		PopupCurChk(m_btCurChildDlgID);
		HideCurDlg(m_btCurChildDlgID);
		m_btCurChildDlgID = MY_QUERY_WEAPON;
		ShowCurDlg(m_btCurChildDlgID);
	}
	else
		m_ChkMedal.SetCheckValue(1);
}

void CDlgQuery::OnChkRole()
{
	DXPlaySound( "Sound/pagelayout.wav" ) ;
	if ( m_btCurChildDlgID != MY_QUERY_ROLE )
	{
		PopupCurChk(m_btCurChildDlgID);
		HideCurDlg(m_btCurChildDlgID);
		m_btCurChildDlgID = MY_QUERY_ROLE;
		ShowCurDlg(m_btCurChildDlgID);
	}
	else
		m_ChkRole.SetCheckValue(1);
}

void CDlgQuery::OnChkHead()
{
	DXPlaySound( "Sound/pagelayout.wav" ) ;
	if ( m_btCurChildDlgID != MY_QUERY_SKILL )
	{
		PopupCurChk(m_btCurChildDlgID);
		HideCurDlg(m_btCurChildDlgID);
		m_btCurChildDlgID = MY_QUERY_SKILL;
		ShowCurDlg(m_btCurChildDlgID);
	}
	else
		m_ChkHead.SetCheckValue(1);
}

void CDlgQuery::OnChkTitle()
{
	DXPlaySound( "Sound/pagelayout.wav" ) ;
	if ( m_btCurChildDlgID != MY_QUERY_TITLE )
	{
		PopupCurChk(m_btCurChildDlgID);
		HideCurDlg(m_btCurChildDlgID);
		m_btCurChildDlgID = MY_QUERY_TITLE;
		ShowCurDlg(m_btCurChildDlgID);
	}
	else
		m_ChkTitle.SetCheckValue(1);
}

void CDlgQuery::OnBtnHelp()
{
	CDlgQuery::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_HELPDLG_SHOW, DLG_QUERY ) ;
}
