#include "stdafx.h"
#include "MyShell.h"
#include "DlgContactKnightageMember.h"

#include "Hero.h"
#include "NetCmd.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifdef _SOUND_DISABLE
	#define DXPlaySound
#endif

CDlgContactKnightageMember::CDlgContactKnightageMember(CWnd* pParent )
	: CDialog(CDlgContactKnightageMember::IDD, pParent)
{
	m_Pnt = CPoint ( 0, 0 ) ;
	m_nCurIndex = -1 ;
	m_nMemberAmount = 0 ;
	m_nCurPage = 0 ;
	m_btAppoint = 0 ;
	m_btMode = 0 ;
}


void CDlgContactKnightageMember::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_REMOVEFUN, m_BtnRemoveFun);
	DDX_Control(pDX, IDC_BTN_FUNMOVE, m_BtnFunMove);
	DDX_Control(pDX, IDC_BTN_APPSUB, m_BtnAppSub);
	DDX_Control(pDX, IDC_BTN_APPNEAR, m_BtnAppNear);
	DDX_Control(pDX, IDC_BTN_UP, m_BtnUp);
	DDX_Control(pDX, IDC_BTN_DOWN, m_BtnDown);
	DDX_Control(pDX, IDC_LST_MEMBER, m_LstMember);
	DDX_Control(pDX, IDC_STA_WORK, m_StaWork);
	DDX_Control(pDX, IDC_STA_STIRPS, m_StaStirps);
	DDX_Control(pDX, IDC_STA_MEDAL, m_StaMedal);
	DDX_Control(pDX, IDC_STA_LEV, m_StaLev);
	DDX_Control(pDX, IDC_STA_JOB, m_StaJob);
	DDX_Control(pDX, IDC_STA_EXPLOIT, m_StaExploit);
	DDX_Control(pDX, IDC_IMG_HEADS, m_ImgHead);
	DDX_Control(pDX, IDC_BTN_MEDAL, m_BtnMedal);
	DDX_Control(pDX, IDC_BTN_DELMEM, m_BtnDelMem);
}

BEGIN_MESSAGE_MAP(CDlgContactKnightageMember, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_BTN_DELMEM, OnBtnDelMem)
	ON_BN_CLICKED(IDC_BTN_MEDAL, OnBtnMedal)
	ON_BN_CLICKED(IDC_BTN_DOWN, OnBtnDown)
	ON_BN_CLICKED(IDC_BTN_UP, OnBtnUp)
	ON_BN_CLICKED(IDC_BTN_APPNEAR, OnBtnAppNear)
	ON_BN_CLICKED(IDC_BTN_APPSUB, OnBtnAppSub)
	ON_BN_CLICKED(IDC_BTN_FUNMOVE, OnBtnFunMove)
	ON_BN_CLICKED(IDC_BTN_REMOVEFUN, OnBtnRemoveFun)
END_MESSAGE_MAP()

LRESULT CDlgContactKnightageMember::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 )
			return true ;
	}
	else if ( message == LB_SETSEL )
	{
		m_nCurIndex = lParam ;
		if ( wParam == 0 )
		{
			char strName[32] ;
			m_LstMember.GetText ( lParam, strName ) ;
			if ( strlen ( strName ) != 0 )
				g_objHero.QuerySynMember ( strName ) ;
		}
		else if ( ( int )wParam == -1 )
			CDlgContactKnightageMember::ClearMemberInfo () ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgContactKnightageMember::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;

	return g_StockBrush ;
}

BOOL CDlgContactKnightageMember::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgContactKnightageMember::GetWindowRect ( rect ) ;

	m_ImgHead.Init ( rect.left, rect.top, NULL, FACE_IMAGE ) ;

	m_BtnMedal.Init ( rect.left, rect.top, "Button814" ) ;
	m_BtnDelMem.Init ( rect.left, rect.top, "Button813" ) ;
	m_BtnUp.Init ( rect.left, rect.top, "Button111" ) ;
	m_BtnDown.Init ( rect.left, rect.top, "Button112" ) ;
	m_BtnFunMove.Init ( rect.left, rect.top, "Button825" ) ;
	m_BtnRemoveFun.Init ( rect.left, rect.top, "Button824" ) ;
	m_BtnAppSub.Init ( rect.left, rect.top, "Button822" ) ;
	m_BtnAppNear.Init ( rect.left, rect.top, "Button823" ) ;

	m_StaWork.Init ( rect.left, rect.top ) ;
	m_StaStirps.Init ( rect.left, rect.top ) ;
	m_StaMedal.Init ( rect.left, rect.top ) ;
	m_StaLev.Init ( rect.left, rect.top ) ;
	m_StaJob.Init ( rect.left, rect.top ) ;
	m_StaExploit.Init ( rect.left, rect.top ) ;

	m_LstMember.Init ( rect.left, rect.top, NULL, 2 ) ;
	m_LstMember.SetFontColor ( 0xFFFFFF ) ;
	m_LstMember.SetParentCob ( this ) ;

	strcpy ( m_strCurName, "" ) ;

	return TRUE;
}

void CDlgContactKnightageMember::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgContactKnightageMember::Show(int x, int y)
{
	CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
												  "Dialog8",
												  EXIGENCE_IMMEDIATE ) ;
	if ( m_btMode == 0 )
	{
		if ( ShowAni == NULL )
			return ;
		ShowAni->Show ( 3, m_Pnt.x + x - 14, m_Pnt.y + y - 32 ) ;

		m_ImgHead.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		if ( m_BtnMedal.IsWindowEnabled () )
		{
			m_BtnMedal.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
			m_BtnDelMem.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		}
	}
	else
	{
		if ( ShowAni == NULL )
			return ;
		ShowAni->Show ( 5, m_Pnt.x + x - 14, m_Pnt.y + y - 32 ) ;

		m_BtnFunMove.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_BtnRemoveFun.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_BtnAppSub.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_BtnAppNear.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_BtnMedal.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_BtnDelMem.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	}

	m_BtnUp.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnDown.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaWork.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaStirps.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaMedal.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaLev.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaJob.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaExploit.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_LstMember.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
}

void CDlgContactKnightageMember::SetMemberList()
{
	m_nCurPage++ ;
	m_LstMember.ResetContent () ;
	int nAmount = g_objHero.GetSynMemberAmount () ;
	for ( int i = 0; i < nAmount; i++ )
	{
		SynMemberInfo* pInfo = g_objHero.GetSynMemberByIndex ( i ) ;
		if ( pInfo != NULL )
		{
			if ( i < KNIGHTAGE_MEMBER_PAGE )
				m_LstMember.AddString ( pInfo->szName ) ;
			strcpy ( m_strMember[m_nMemberAmount + i], pInfo->szName ) ;
			if ( pInfo->bOnLine )
			{
				m_LstMember.SetListRealIndex ( i, 1 ) ;
				m_nMemberState[m_nMemberAmount + i] = 1 ;
			}
			else
			{
				m_LstMember.SetListRealIndex ( i, -1 ) ;
				m_nMemberState[m_nMemberAmount + i] = -1 ;
			}
		}
	}
	m_nMemberAmount += nAmount ;
	m_nCurIndex = -1 ;
}

void CDlgContactKnightageMember::OnBtnDelMem()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	if ( m_btMode == 0 && m_btAppoint == 0 && m_nCurIndex != -1 && strlen ( m_strCurName ) == 0 )
	{
		m_LstMember.GetText ( m_nCurIndex, m_strCurName ) ;
		CDlgContactKnightageMember::GetParent ()->GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_FACTION_KICK ) ;
	}
}

void CDlgContactKnightageMember::OnBtnMedal()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	if ( m_btMode != 0 )
	{
		CDlgContactKnightageMember::GetParent ()->PostMessage ( WM_MY_MESSAGE, 2 ) ;
		return ;
	}
	if ( m_nCurIndex == -1 || strlen ( m_strCurName ) != 0 || m_btAppoint == 1 )
		return ;

	m_btAppoint = 1 ;
	m_LstMember.GetText ( m_nCurIndex, m_strCurName ) ;
	m_LstMember.ResetContent () ;
	for ( int i = 0; i < 5; i++ )
	{
		m_LstMember.AddString ( g_objGameDataSet.GetStr ( 10593 + i ) ) ;
		m_LstMember.SetListRealIndex ( i, 1 ) ;
	}
	m_BtnUp.ChangeImage ( "Button150" ) ;
	m_BtnDown.ChangeImage ( "Button151" ) ;
	m_nCurIndex = -1 ;
}

void CDlgContactKnightageMember::SetMemberInfo()
{
	SynMemberInfo* pInfo = g_objHero.GetReturnSynMemberInfo () ;
	char strText[32] ;
	_itoa ( pInfo->ucRank, strText, 10 ) ;
	m_StaLev.SetWindowText ( strText ) ;
	m_StaJob.SetWindowText ( pInfo->szRank ) ;
}

void CDlgContactKnightageMember::OnBtnDown()
{
	if ( m_btAppoint == 0 )
	{
		if ( m_LstMember.GetCount () == KNIGHTAGE_MEMBER_PAGE )
		{
			if ( m_nMemberAmount > m_nCurPage * 5 )
			{
				m_nCurPage++ ;
				int nEnd = m_nCurPage * 5 ;
				if ( m_nMemberAmount < nEnd )
					nEnd = m_nMemberAmount ;
				m_LstMember.ResetContent () ;
				for ( int i = m_nCurPage * 5 - 5; i < nEnd; i++ )
				{
					m_LstMember.AddString ( m_strMember[i] ) ;
					m_LstMember.SetListRealIndex ( i - m_nCurPage * 5 + 5, m_nMemberState[i] ) ;
				}
			}
			else
				g_objHero.QuerySynMemberList ( m_nCurPage * 5 ) ;
		}
	}
	else
	{
		m_btAppoint = 0 ;
		strcpy ( m_strCurName, "" ) ;
		m_BtnUp.ChangeImage ( "Button111" ) ;
		m_BtnDown.ChangeImage ( "Button112" ) ;
		g_objHero.QuerySynMemberList ( 0 ) ;
	}
}

void CDlgContactKnightageMember::OnBtnUp()
{
	if ( m_btAppoint == 0 )
	{
		if ( m_nCurPage > 1 )
		{
			m_nCurPage-- ;
			m_LstMember.ResetContent () ;
			for ( int i = m_nCurPage * 5 - 5; i < m_nCurPage * 5; i++ )
			{
				m_LstMember.AddString ( m_strMember[i] ) ;
				m_LstMember.SetListRealIndex ( i - m_nCurPage * 5 + 5, m_nMemberState[i] ) ;
			}
		}
	}
	else if ( m_nCurIndex != -1 )
	{
		DWORD dwRank ;
		switch ( m_nCurIndex )
		{
		case 0:
			dwRank = 50 ;
			break ;
		case 1:
			dwRank = 40 ;
			break ;
		case 2:
			dwRank = 30 ;
			break ;
		case 3:
			dwRank = 20 ;
			break ;
		case 4:
			dwRank = 10 ;
			break ;
		default:
			dwRank = 0 ;
			break ;
		}
		CNetCmd::SynAppoint ( dwRank, m_strCurName ) ;
		m_btAppoint = 0 ;
		strcpy ( m_strCurName, "" ) ;
		m_BtnUp.ChangeImage ( "Button111" ) ;
		m_BtnDown.ChangeImage ( "Button112" ) ;
		g_objHero.QuerySynMemberList ( 0 ) ;
	}
}

void CDlgContactKnightageMember::ClearMemberInfo()
{
	m_StaWork.SetWindowText ( NULL ) ;
	m_StaStirps.SetWindowText ( NULL ) ;
	m_StaMedal.SetWindowText ( NULL ) ;
	m_StaLev.SetWindowText ( NULL ) ;
	m_StaJob.SetWindowText ( NULL ) ;
	m_StaExploit.SetWindowText ( NULL ) ;
}

void CDlgContactKnightageMember::SetMode(BYTE btMode)
{
	m_btMode = btMode ;
	if ( btMode == 0 )
	{
		m_BtnRemoveFun.EnableWindow ( false ) ;
		m_BtnFunMove.EnableWindow ( false ) ;
		m_BtnAppSub.EnableWindow ( false ) ;
		m_BtnAppNear.EnableWindow ( false ) ;
		if ( g_objHero.GetSyndicateRank () == 10 )
		{
			m_BtnMedal.EnableWindow ( false ) ;
			m_BtnDelMem.EnableWindow ( false ) ;
		}
		m_BtnMedal.ChangeImage ( "Button814" ) ;
		m_BtnDelMem.ChangeImage ( "Button813" ) ;
		m_ImgHead.EnableWindow ( true ) ;
	}
	else
	{
		m_BtnRemoveFun.EnableWindow ( true ) ;
		m_BtnFunMove.EnableWindow ( true ) ;
		m_BtnAppSub.EnableWindow ( true ) ;
		m_BtnAppNear.EnableWindow ( true ) ;
		m_BtnMedal.EnableWindow ( true ) ;
		m_BtnDelMem.EnableWindow ( true ) ;
		m_BtnMedal.ChangeImage ( "Button818" ) ;
		m_BtnDelMem.ChangeImage ( "Button819" ) ;
		m_ImgHead.EnableWindow ( false ) ;
	}
}

void CDlgContactKnightageMember::OnBtnAppNear()
{
	if ( m_nCurIndex != -1 && strlen ( m_strCurName ) == 0 )
	{
		m_LstMember.GetText ( m_nCurIndex, m_strCurName ) ;
		CDlgContactKnightageMember::GetParent ()->GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_123 ) ;
	}
}

void CDlgContactKnightageMember::OnBtnAppSub()
{
	if ( m_nCurIndex != -1 && strlen ( m_strCurName ) == 0 )
	{
		m_LstMember.GetText ( m_nCurIndex, m_strCurName ) ;
		CDlgContactKnightageMember::GetParent ()->GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_122 ) ;
	}
}

void CDlgContactKnightageMember::OnBtnFunMove()
{
	if ( m_nCurIndex != -1 && strlen ( m_strCurName ) == 0 )
	{
		m_LstMember.GetText ( m_nCurIndex, m_strCurName ) ;
		CDlgContactKnightageMember::GetParent ()->GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_124 ) ;
	}
}

void CDlgContactKnightageMember::OnBtnRemoveFun()
{
	if ( m_nCurIndex != -1 && strlen ( m_strCurName ) == 0 )
	{
		m_LstMember.GetText ( m_nCurIndex, m_strCurName ) ;
		CDlgContactKnightageMember::GetParent ()->GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_125 ) ;
	}
}
