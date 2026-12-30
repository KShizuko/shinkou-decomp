#include "stdafx.h"
#include "MyShell.h"
#include "DlgGroup.h"

#include "Hero.h"
#include "GamePlayerset.h"
#include "GameMsg.h"
#include "3dGameMap.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgGroup::CDlgGroup(CWnd* pParent )
	: CDialog(CDlgGroup::IDD, pParent)
{
	m_bShow = false ;
	m_Pnt = CPoint ( 0, 0 ) ;
	m_uTeamMode = TEAM_MODE_NONE ;
	m_uFocusPlayer = 0 ;
	m_btOwnerPos = 0 ;
}


void CDlgGroup::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_GROUP_CHK_3, m_GroupBtn3);
	DDX_Control(pDX, IDC_GROUP_IMG1, m_GroupImg1);
	DDX_Control(pDX, IDC_GROUP_IMG2, m_GroupImg2);
	DDX_Control(pDX, IDC_GROUP_IMG3, m_GroupImg3);
	DDX_Control(pDX, IDC_GROUP_IMG4, m_GroupImg4);
	DDX_Control(pDX, IDC_GROUP_BTN_1, m_GroupBtn1);
	DDX_Control(pDX, IDC_GROUP_BTN_2, m_GroupBtn2);
	DDX_Control(pDX, IDC_GROUP_BTN_4, m_GroupBtn4);
	DDX_Control(pDX, IDC_GROUP_BTN_CLOSE, m_GroupCloseBtn);
}


BEGIN_MESSAGE_MAP(CDlgGroup, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_GROUP_BTN_CLOSE, OnGroupBtnClose)
	ON_BN_CLICKED(IDC_GROUP_BTN_1, OnGroupBtn1)
	ON_BN_CLICKED(IDC_GROUP_BTN_2, OnGroupBtn2)
	ON_BN_CLICKED(IDC_GROUP_CHK_3, OnGroupChk3)
	ON_BN_CLICKED(IDC_GROUP_BTN_4, OnGroupBtn4)
	ON_BN_CLICKED(IDC_GROUP_IMG1, OnGroupImg1)
	ON_BN_CLICKED(IDC_GROUP_IMG2, OnGroupImg2)
	ON_BN_CLICKED(IDC_GROUP_IMG3, OnGroupImg3)
	ON_BN_CLICKED(IDC_GROUP_IMG4, OnGroupImg4)
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
END_MESSAGE_MAP()

LRESULT CDlgGroup::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		m_bShow = wParam ;
		if ( !m_bShow )
		{
			DXPlaySound ( "Sound/close.wav" ) ;
			if ( m_MenuGroup.m_bShow )
				m_MenuGroup.EnableWindow( false ) ;
		}
		else
		{
			DXPlaySound ( "Sound/open.wav" ) ;
		}
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
		{
			return true ;
		}
		else if ( wParam == 2 )
		{
			CDlgGroup::OnGroupBtnClose () ;
			return true ;
		}
	}
	else if ( message == WM_MY_MESSAGE )
	{
		if ( wParam == MENU_GROUP_CLICK )
		{
			switch ( lParam )
			{
			case MONEY_CLICK:
				g_objHero.SetTeamMoneyAccess ( m_MenuGroup.m_GroupChkMoney.GetCheckValue () ) ;
				break ;
			case ITEM_CLICK:
				g_objHero.SetTeamItemAccess ( m_MenuGroup.m_GroupChkItem.GetCheckValue () ) ;
				break ;
			case GEAR_CLICK:
				g_objHero.SetTeamGemAccess( m_MenuGroup.m_GroupChkStop.GetCheckValue() ) ;
				break ;
			}
		}
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgGroup::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgGroup::GetWindowRect ( rect ) ;

	m_GroupImg1.Init ( rect.left, rect.top, NULL, FACE_IMAGE) ;
	m_GroupImg2.Init ( rect.left, rect.top, NULL, FACE_IMAGE) ;
	m_GroupImg3.Init ( rect.left, rect.top, NULL, FACE_IMAGE) ;
	m_GroupImg4.Init ( rect.left, rect.top, NULL, FACE_IMAGE) ;

	m_GroupImg1.SetItemPos ( 1 ) ;
	m_GroupImg2.SetItemPos ( 2 ) ;
	m_GroupImg3.SetItemPos ( 3 ) ;
	m_GroupImg4.SetItemPos ( 4 ) ;

	m_GroupImg1.EnableWindow( false ) ;
	m_GroupImg2.EnableWindow( false ) ;
	m_GroupImg3.EnableWindow( false ) ;
	m_GroupImg4.EnableWindow( false ) ;

	m_GroupBtn1.Init ( rect.left, rect.top, "Button190" ) ;
	m_GroupBtn2.Init ( rect.left, rect.top, "Button191" ) ;
	m_GroupBtn3.Init ( rect.left, rect.top, "Button197" ) ;
	m_GroupBtn4.Init ( rect.left, rect.top, "Button195" ) ;
	m_GroupCloseBtn.Init ( rect.left, rect.top, "Button3" ) ;

	m_MenuGroup.Create ( IDD_MENU_GROUP, this->GetParent () ) ;
	m_MenuGroup.SetParentWnd ( this ) ;
	m_MenuGroup.ShowWindow ( SW_SHOW ) ;
	m_MenuGroup.EnableWindow ( false ) ;

	return TRUE;
}

HBRUSH CDlgGroup::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush;
}

void CDlgGroup::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgGroup::Show()
{
	if ( m_bShow )
	{
		CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
														  "Dialog19",
														  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			ShowAni->Show( 0,
			m_Pnt.x,
			m_Pnt.y ) ;
		}
		else
			return ;

		int nYPos = 15 ;
		if ( m_GroupImg1.GetImageLoadState() )
		{
			ShowAni->Show( 1, m_Pnt.x, m_Pnt.y + nYPos ) ;
			m_GroupImg1.Show ( m_Pnt.x + 1, m_Pnt.y ) ;
			nYPos += 66 ;
			int nIndex = 0 ;
			if ( m_btOwnerPos <= 0 )
			{
				nIndex++ ;
			}
			TeamMemberInfo *pInfo = g_objHero.GetTeamMemberInfo( nIndex ) ;
			if ( pInfo )
			{
				m_GroupImg1.ShowHp( m_Pnt.x + 1, m_Pnt.y, pInfo->dwHp, pInfo->dwMaxHp ) ;
			}
		}

		if ( m_GroupImg2.GetImageLoadState() )
		{
			ShowAni->Show( 1, m_Pnt.x, m_Pnt.y + nYPos ) ;
			m_GroupImg2.Show ( m_Pnt.x + 1, m_Pnt.y ) ;
			nYPos += 66 ;
			int nIndex = 1 ;
			if ( m_btOwnerPos <= 1 )
			{
				nIndex++ ;
			}
			TeamMemberInfo *pInfo = g_objHero.GetTeamMemberInfo( nIndex ) ;
			if ( pInfo )
			{
				m_GroupImg2.ShowHp( m_Pnt.x + 1, m_Pnt.y, pInfo->dwHp, pInfo->dwMaxHp ) ;
			}
		}

		if ( m_GroupImg3.GetImageLoadState() )
		{
			ShowAni->Show( 1, m_Pnt.x, m_Pnt.y + nYPos ) ;
			m_GroupImg3.Show ( m_Pnt.x + 1, m_Pnt.y ) ;
			nYPos += 66 ;
			int nIndex = 2 ;
			if ( m_btOwnerPos <= 2 )
			{
				nIndex++ ;
			}
			TeamMemberInfo *pInfo = g_objHero.GetTeamMemberInfo( nIndex ) ;
			if ( pInfo )
			{
				m_GroupImg3.ShowHp( m_Pnt.x + 1, m_Pnt.y, pInfo->dwHp, pInfo->dwMaxHp ) ;
			}
		}

		if ( m_GroupImg4.GetImageLoadState() )
		{
			ShowAni->Show( 1, m_Pnt.x, m_Pnt.y + nYPos ) ;
			m_GroupImg4.Show ( m_Pnt.x + 1, m_Pnt.y ) ;
			nYPos += 66 ;
			int nIndex = 3 ;
			if ( m_btOwnerPos <= 3 )
			{
				nIndex++ ;
			}
			TeamMemberInfo *pInfo = g_objHero.GetTeamMemberInfo( nIndex ) ;
			if ( pInfo )
			{
				m_GroupImg4.ShowHp( m_Pnt.x + 1, m_Pnt.y, pInfo->dwHp, pInfo->dwMaxHp ) ;
			}
		}

		ShowAni->Show( 2, m_Pnt.x, m_Pnt.y + nYPos ) ;

		switch(m_uFocusPlayer)
		{
		case 1:
			m_GroupImg1.ShowFocus();
			break;
		case 2:
			m_GroupImg2.ShowFocus();
			break;
		case 3:
			m_GroupImg3.ShowFocus();
			break;
		case 4:
			m_GroupImg4.ShowFocus();
			break;
		default:
			break;
		}

		m_GroupBtn1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_GroupBtn2.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_uTeamMode == TEAM_MODE_LEADER )
		{
			m_GroupBtn3.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_GroupBtn4.Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		m_GroupCloseBtn.Show ( m_Pnt.x, m_Pnt.y ) ;

		if ( m_MenuGroup.m_bShow )
			m_MenuGroup.Show () ;
	}
}

void CDlgGroup::OnGroupBtnClose()
{
	DXPlaySound( "Sound/delete.wav" ) ;
	CDlgGroup::EnableWindow( false ) ;
}

void CDlgGroup::SetGroupContain()
{
	m_GroupImg1.RemoveImage ( ) ;
	m_GroupImg2.RemoveImage ( ) ;
	m_GroupImg3.RemoveImage ( ) ;
	m_GroupImg4.RemoveImage ( ) ;
	m_GroupImg1.EnableWindow( false ) ;
	m_GroupImg2.EnableWindow( false ) ;
	m_GroupImg3.EnableWindow( false ) ;
	m_GroupImg4.EnableWindow( false ) ;
	m_btOwnerPos = 255 ;
	m_uKickPlayer = 0 ;

	int nNum = 0 ;
	int i ;
	for ( i = 0; i < g_objHero.GetTeamMemberAmount (); i++ )
	{
		TeamMemberInfo *pTeamInfo = g_objHero.GetTeamMemberInfo ( i ) ;
		if ( pTeamInfo != NULL )
		{
			if ( pTeamInfo->id != g_objHero.GetID() )
			{
				nNum++ ;
				int nIndex = i ;
				if ( m_btOwnerPos != 255 && i > m_btOwnerPos )
				{
					nIndex-- ;
				}

				switch ( nIndex )
				{
				case 0:
					m_GroupImg1.EnableWindow() ;
					m_GroupImg1.InsertImage ( NULL, pTeamInfo->dwFace, pTeamInfo->dwLook, false, 1 ) ;
					break ;
				case 1:
					m_GroupImg2.EnableWindow() ;
					m_GroupImg2.InsertImage ( NULL, pTeamInfo->dwFace, pTeamInfo->dwLook, false, 1 ) ;
					break ;
				case 2:
					m_GroupImg3.EnableWindow() ;
					m_GroupImg3.InsertImage ( NULL, pTeamInfo->dwFace, pTeamInfo->dwLook, false, 1 ) ;
					break ;
				case 3:
					m_GroupImg4.EnableWindow() ;
					m_GroupImg4.InsertImage ( NULL, pTeamInfo->dwFace, pTeamInfo->dwLook, false, 1 ) ;
					break ;
				}
				m_PlayerID[nIndex] = pTeamInfo->id ;
			}
			else
			{
				m_btOwnerPos = i ;
			}
		}
	}

	CRect rect ;
	CDlgGroup::GetWindowRect( rect ) ;

	int nPosY = nNum * 66 ;
	m_GroupBtn1.MoveWindow( 8, nPosY + 22, 40, 20, true ) ;
	m_GroupBtn1.ReInit( rect.left, rect.top ) ;

	m_GroupBtn2.MoveWindow( 60, nPosY + 22, 40, 20, true ) ;
	m_GroupBtn2.ReInit( rect.left, rect.top ) ;

	m_GroupBtn3.MoveWindow( 8, nPosY + 48, 40, 20, true ) ;
	m_GroupBtn3.ReInit( rect.left, rect.top ) ;

	m_GroupBtn4.MoveWindow( 60, nPosY + 48, 40, 20, true ) ;
	m_GroupBtn4.ReInit( rect.left, rect.top ) ;

	if ( g_objHero.IsTeamLeader () )
	{
		if ( i == 1 )
		{
			m_MenuGroup.m_GroupChkItem.SetCheckValue ( 0 ) ;
			m_MenuGroup.m_GroupChkMoney.SetCheckValue ( 1 ) ;
			m_MenuGroup.m_GroupChkStop.SetCheckValue ( 0 ) ;
		}
		m_uTeamMode = TEAM_MODE_LEADER ;
		m_GroupBtn1.ChangeImage ( "Button192" ) ;
		m_GroupBtn2.ChangeImage ( "Button194" ) ;
		CRect Mrect;
		m_MenuGroup.GetWindowRect( Mrect ) ;
		m_MenuGroup.MoveWindow( m_Pnt.x + rect.Width(),
								m_Pnt.y + nPosY + 68,
								Mrect.Width(),
								Mrect.Height(), true ) ;
	}
	else if ( i != 0 )
	{
		m_uTeamMode = TEAM_MODE_MEMBER ;
		m_GroupBtn1.ChangeImage ( "Button193" ) ;
		m_GroupBtn2.ChangeImage ( "Button196" ) ;
	}
	else
	{
		m_uTeamMode = TEAM_MODE_NONE ;
		m_GroupBtn1.ChangeImage ( "Button190" ) ;
		m_GroupBtn2.ChangeImage ( "Button191" ) ;
	}
}

void CDlgGroup::OnGroupBtn1()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	switch ( m_uTeamMode )
	{
	case TEAM_MODE_NONE:
		g_objHero.TeamCreate () ;
		m_MenuGroup.m_bCreate = true ;
		break ;
	case TEAM_MODE_LEADER:
		CDlgGroup::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_GROUP_INVITE ) ;
		break ;
	case TEAM_MODE_MEMBER:
		g_objHero.TeamLeave () ;
		break ;
	}
}

void CDlgGroup::OnGroupBtn2()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	switch ( m_uTeamMode )
	{
	case TEAM_MODE_NONE:
		CDlgGroup::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_GROUP_JOIN ) ;
		break ;
	case TEAM_MODE_LEADER:
		g_objHero.TeamDismiss () ;
		if ( m_MenuGroup.m_bShow )
			m_MenuGroup.EnableWindow ( false ) ;
		break ;
	case TEAM_MODE_MEMBER:
		g_objHero.TeamFollow () ;
 		break ;
	}
}

void CDlgGroup::OnGroupChk3()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	if ( m_uTeamMode == TEAM_MODE_LEADER )
	{
		if ( !m_MenuGroup.m_bShow )
			m_MenuGroup.EnableWindow ( true ) ;
		else
			m_MenuGroup.EnableWindow ( false ) ;
	}
}

void CDlgGroup::OnGroupBtn4()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	if ( m_uTeamMode == TEAM_MODE_LEADER )
	{
		if ( m_uKickPlayer != 0 )
			g_objHero.TeamKickOut ( m_PlayerID[m_uKickPlayer - 1] ) ;
	}
}

void CDlgGroup::OnGroupImg1()
{
	SetFocusPlayer(0);
	if ( m_GroupImg1.GetImageLoadState () && m_uTeamMode == TEAM_MODE_LEADER )
	{
		m_uKickPlayer = 1 ;
		m_GroupBtn4.SetCurFrame ( 0 ) ;
	}
}

void CDlgGroup::OnGroupImg2()
{
	SetFocusPlayer(1);
	if ( m_GroupImg2.GetImageLoadState () && m_uTeamMode == TEAM_MODE_LEADER )
	{
		m_uKickPlayer = 2 ;
		m_GroupBtn4.SetCurFrame ( 0 ) ;
	}
}

void CDlgGroup::OnGroupImg3()
{
	SetFocusPlayer(2);
	if ( m_GroupImg3.GetImageLoadState () && m_uTeamMode == TEAM_MODE_LEADER )
	{
		m_uKickPlayer = 3 ;
		m_GroupBtn4.SetCurFrame ( 0 ) ;
	}
}

void CDlgGroup::OnGroupImg4()
{
	SetFocusPlayer(3);
	if ( m_GroupImg4.GetImageLoadState () && m_uTeamMode == TEAM_MODE_LEADER )
	{
		m_uKickPlayer = 4 ;
		m_GroupBtn4.SetCurFrame ( 0 ) ;
	}
}

void CDlgGroup::OnMouseMove(UINT nFlags, CPoint point)
{
	CDialog::OnMouseMove(nFlags, point);
}

void CDlgGroup::OnLButtonDown(UINT nFlags, CPoint point)
{
	LPARAM lParam ;
	lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
	CDlgGroup::GetParent()->PostMessage( WM_LBUTTONDOWN, nFlags, lParam ) ;
	CDialog::OnLButtonDown(nFlags, point);
}

void CDlgGroup::OnLButtonUp(UINT nFlags, CPoint point)
{
	LPARAM lParam ;
	lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
	CDlgGroup::GetParent()->PostMessage( WM_LBUTTONUP, nFlags, lParam ) ;
	CDialog::OnLButtonUp(nFlags, point);
}

void CDlgGroup::OnRButtonDown(UINT nFlags, CPoint point)
{
	LPARAM lParam ;
	lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
	CDlgGroup::GetParent()->PostMessage( WM_RBUTTONDOWN, nFlags, lParam ) ;
	CDialog::OnRButtonDown(nFlags, point);
}

void CDlgGroup::OnRButtonUp(UINT nFlags, CPoint point)
{
	LPARAM lParam ;
	lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
	CDlgGroup::GetParent()->PostMessage( WM_RBUTTONUP, nFlags, lParam ) ;
	CDialog::OnRButtonUp(nFlags, point);
}

void CDlgGroup::SetFocusPlayer(int nIndex)
{
	m_uFocusPlayer = nIndex + 1 ;
}
