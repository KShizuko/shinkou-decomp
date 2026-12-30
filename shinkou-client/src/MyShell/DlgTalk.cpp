#include "stdafx.h"
#include "MyShell.h"
#include "DlgTalk.h"

#include "GameMsg.h"
#include "Hero.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgTalk::CDlgTalk(CWnd* pParent )
	: CDialog(CDlgTalk::IDD, pParent)
{
	m_bShow = false ;
	m_Pnt = CPoint ( 0, 0 ) ;
	m_dwLastTime = 0 ;
	m_nListAmount = 0;
	m_nListIndex = 0 ;
	m_uAddBtnMode = 0 ;
	m_uDelIndex = 0 ;
	m_nTargetAmount = 0 ;
	m_nCurTargetIndex = 0 ;
	m_bMouseMove = false ;
	m_uTalkMode = G_CLICK ;
	for(int i=0;i<5;i++)
	{
		m_uTargetTalkMode[i] = 0 ;
		strcpy(m_strTargetName[i],"");
	}
}


void CDlgTalk::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TALK_COB_DATA, m_TalkDataCob);
	DDX_Control(pDX, IDC_TALK_EDT_NAME, m_TalkNameEdt);
	DDX_Control(pDX, IDC_TALK_IMG_MODE, m_TalkModeImg);
	DDX_Control(pDX, IDC_TALK_BTN_SEND, m_TalkSendBtn);
	DDX_Control(pDX, IDC_PRG_EXP, m_PrgExp);
}

BEGIN_MESSAGE_MAP(CDlgTalk, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_TALK_BTN_SEND, OnTalkBtnSend)
	ON_BN_CLICKED(IDC_TALK_IMG_MODE, OnTalkImgMode)
	ON_WM_LBUTTONDOWN()
	ON_EN_UPDATE(IDC_TALK_EDT_NAME, OnUpdateTalkEdtName)
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

LRESULT CDlgTalk::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if ( wParam == false )
		{
			m_bShow = false ;
			if ( m_MenuTalk.m_bShow )
				m_MenuTalk.EnableWindow ( false ) ;
		}
		else
		{
			m_bShow = true ;
			m_TalkDataCob.SetFocus () ;
		}
		break ;
	case WM_COMMAND:
		if ( wParam == 2 )
		{
			return true ;
		}
		else if ( wParam == 1 )
		{
			CDlgTalk::OnTalkBtnSend ( ) ;
			return true ;
		}
		break ;
	case WM_VSCROLL:
		if ( wParam == SB_LINEUP )
		{
			if ( m_nListIndex > 0 )
			{
				m_nListIndex-- ;
				char strChar[1024] ;
				m_ListBox.GetText ( m_nListIndex, strChar ) ;
				m_TalkDataCob.SetWindowText ( strChar ) ;
				return true ;
			}
		}
		else if ( wParam == SB_LINEDOWN )
		{
			if ( m_nListIndex <= m_nListAmount - 1 )
			{
				char strChar[1024] ;
				m_ListBox.GetText ( m_nListIndex, strChar ) ;

				if ( 0 == m_nListIndex )
				{
					char strTemp[1024] ;
					m_TalkDataCob.GetWindowText ( strTemp, 1024 ) ;
					if ( !strcmp ( strTemp, strChar ) )
					{
						m_nListIndex++ ;
						m_ListBox.GetText ( m_nListIndex, strChar ) ;
					}
				}

				m_TalkDataCob.SetWindowText ( strChar ) ;
				if ( m_nListIndex < m_nListAmount - 1  )
					m_nListIndex++ ;
				return true ;
			}
		}
		break ;
	case WM_MY_MESSAGE:
		if ( wParam == MENU_TALK_CLICK )
		{
			CDlgTalk::SetTalkMode ( lParam ) ;
			return true ;
		}
		break ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgTalk::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush ;
}

BOOL CDlgTalk::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgTalk::GetWindowRect ( rect ) ;
	m_ListBox.Create ( WS_CHILD|WS_HSCROLL, CRect ( 0, 0, 0, 0 ), this, 0 ) ;

	m_TalkDataCob.Init ( rect.left, rect.top, NULL ) ;
	m_TalkDataCob.SetLimitText ( 256 ) ;

	m_TalkNameEdt.Init ( rect.left, rect.top, NULL, 0x00ffff ) ;
	m_TalkNameEdt.SetLimitText ( 15 ) ;
	m_TalkNameEdt.SetOffset ( CPoint ( 4, 2 ) ) ;

	m_TalkModeImg.Init ( rect.left, rect.top, "Button50", 10 ) ;

	m_TalkSendBtn.Init ( rect.left, rect.top, "Button511" ) ;

	m_PrgExp.MoveWindow ( 14, 27, 490, 8 ) ;
	m_PrgExp.Init ( rect.left, rect.top, "Progress50", 0, 100, MY_PROGRESS_HRIGHT ) ;
	CRect rectPrg ;
	m_PrgExp.GetWindowRect ( rectPrg ) ;
	m_PrgRect = CRect ( rectPrg.left - rect.left, rectPrg.top - rect.top, rectPrg.right - rect.left, rectPrg.bottom - rect.top ) ;

	m_MenuTalk.Create ( IDD_MENU_TALK, this->GetParent () ) ;
	m_MenuTalk.SetParentWnd ( this ) ;

	return TRUE;
}

void CDlgTalk::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgTalk::Show()
{
	if ( m_bShow )
	{
		CAni* pShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
													   "Dialog5",
													   EXIGENCE_IMMEDIATE ) ;
		if ( pShowAni != NULL )
		{
			pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
			pShowAni->Show ( 1, m_Pnt.x + 128, m_Pnt.y ) ;
			pShowAni->Show ( 2, m_Pnt.x + 256, m_Pnt.y ) ;
			pShowAni->Show ( 3, m_Pnt.x + 384, m_Pnt.y ) ;
		}
		else
			return ;
		m_TalkDataCob.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_TalkNameEdt.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_TalkModeImg.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_PrgExp.ResetValue ( 0, g_objHero.GetNextLevelExp () ) ;
		m_PrgExp.Show ( m_Pnt.x, m_Pnt.y, g_objHero.GetExp (), g_objHero.GetExp () ) ;
		m_MenuTalk.Show () ;
		m_TalkSendBtn.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
}

void CDlgTalk::OnTalkBtnSend()
{
	char Char[1024] = "";
	memset(Char, 0L, sizeof(Char));

	m_TalkDataCob.GetLine ( 0, Char, 1024 ) ;
	if ( Char[0] != NULL  && m_bShow )
	{
		m_TalkDataCob.SetWindowText ( NULL ) ;
		m_TalkDataCob.SetFocus () ;

		if (Char[0] == '/')
		{
			char szCmd[256] = "";
			if (!sscanf(Char+1, "%s", szCmd))
				return;

			if (0 == stricmp(szCmd, "3deffect"))
			{
				char szIndex[256] = "";
				if (2 == sscanf(Char+1, "%s %s", szCmd, szIndex))
				{
					g_objHero.m_objEffect.Add(szIndex);
				}

				return;
			}
		}

		if (::TimeGet()-m_dwLastTime <= 1000/_MAX_WORDS_PS)
		{
			g_objGameMsg.AddMsg( ( char* )g_objGameDataSet.GetStr ( 10044 ), _TXTATR_SYSTEM, 0xFF0000, 0, false ) ;
			return;
		}

		m_dwLastTime	=::TimeGet();

		char strName[16] ;
		switch ( m_uTalkMode )
		{
		case G_CLICK:
			if ( m_TalkNameEdt.GetWindowTextLength () > 0 )
			{
				m_TalkNameEdt.GetWindowText ( strName, 16 ) ;
				g_objHero.Talk(	strName,
								Char,
								NULL,
								0xffffff,
								_TXTATR_NORMAL);
			}
			else
				g_objHero.Talk(	( CPlayer* )NULL,
								Char,
								NULL,
								0xffffff,
								_TXTATR_NORMAL);
			break ;
		case S_CLICK:
			{
				m_TalkNameEdt.GetWindowText ( strName, 16 ) ;
				if ( strName )
					g_objHero.Talk(	strName,
									Char,
									NULL,
									0xffffff,
									_TXTATR_PRIVATE);
			}
			break ;
		case D_CLICK:
			{
				m_TalkNameEdt.GetWindowText ( strName, 16 ) ;
				if ( strlen ( strName ) > 0 )
					g_objHero.Talk(	strName,
									Char,
									NULL,
									0xffffff,
									_TXTATR_TEAM);
				else
					g_objHero.Talk(	( CPlayer* )NULL,
					Char,
					NULL,
					0xffffff,
					_TXTATR_TEAM);
			}
			break ;
		case B_CLICK:
			{
				m_TalkNameEdt.GetWindowText ( strName, 16 ) ;
				if ( strlen ( strName ) > 0 )
					g_objHero.Talk(	strName,
									Char,
									NULL,
									0xffffff,
									_TXTATR_SYNDICATE);
				else
					g_objHero.Talk(	( CPlayer* )NULL,
					Char,
					NULL,
					0xffffff,
					_TXTATR_SYNDICATE);
			}
			break ;
		case H_CLICK:
			if ( m_TalkNameEdt.GetWindowTextLength () > 0 )
			{
				m_TalkNameEdt.GetWindowText ( strName, 16 ) ;
				g_objHero.Talk(	strName,
								Char,
								NULL,
								0xffffff,
								_TXTATR_FRIEND);
			}
			else
				g_objHero.Talk(	( CPlayer* )NULL,
								Char,
								NULL,
								0xffffff,
								_TXTATR_FRIEND);
			break ;
		case GM_CLICK:
			g_objHero.Talk(	( CPlayer* )NULL,
							Char,
							NULL,
							0xffffff,
							_TXTATR_SERVE);
			break ;
		}
		CDlgTalk::SetTalkTargetList () ;

		for ( int i = 0; i < m_nListAmount; i++ )
		{
			char tempChar[1024];
			m_ListBox.GetText ( i, tempChar ) ;
			if ( strcmp ( tempChar, Char ) == 0 )
			{
				m_ListBox.DeleteString ( i ) ;
				m_ListBox.InsertString ( 0, Char ) ;
				m_nListIndex = 0 ;
				return ;
			}
		}
		m_ListBox.InsertString ( 0, Char ) ;
		m_nListIndex = 0 ;
		m_nListAmount++ ;
		if ( m_nListAmount > 20 )
		{
			m_nListAmount-- ;
			m_ListBox.DeleteString ( 20 ) ;
		}
	}
	else
		CDlgTalk::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_TALK_CLOSE ) ;
}


void CDlgTalk::OnTalkImgMode()
{
	if ( !m_MenuTalk.m_bShow )
	{
		m_MenuTalk.EnableWindow ( true ) ;
	}
	else
	{
		m_MenuTalk.EnableWindow ( false ) ;
	}
}

void CDlgTalk::SetTalkTarget(CPlayer *pTalkTarget)
{
	m_TalkPlayerID = pTalkTarget->GetID() ;
	if ( pTalkTarget->GetName() )
	{
		m_TalkNameEdt.SetWindowText ( pTalkTarget->GetName () ) ;
	}
}

void CDlgTalk::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_TalkDataCob.SetFocus () ;

	CDialog::OnLButtonDown(nFlags, point);
}

void CDlgTalk::OnUpdateTalkEdtName()
{
}

void CDlgTalk::OnMouseMove(UINT nFlags, CPoint point)
{
	if ( !m_bMouseMove )
	{
		if ( m_PrgRect.PtInRect ( point ) )
		{
			CDlgTalk::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSGDLG_STATIC, 2 ) ;
			m_bMouseMove = true ;
		}
	}
	else if ( !m_PrgRect.PtInRect ( point ) )
	{
		CDlgTalk::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSGDLG_HIDE ) ;
		m_bMouseMove = false ;
	}
	CDialog::OnMouseMove(nFlags, point);
}

void CDlgTalk::SetTalkMode( UINT uTalkMode )
{
	m_uTalkMode = uTalkMode ;
	switch ( m_uTalkMode )
	{
	case G_CLICK:
		m_TalkModeImg.ChangeImage ( "Button50" ) ;
		break ;
	case S_CLICK:
		m_TalkModeImg.ChangeImage ( "Button51" ) ;
		break ;
	case D_CLICK:
		m_TalkModeImg.ChangeImage ( "Button52" ) ;
		break ;
	case B_CLICK:
		m_TalkModeImg.ChangeImage ( "Button53" ) ;
		break ;
	case H_CLICK:
		m_TalkModeImg.ChangeImage ( "Button54" ) ;
		break ;
	case GM_CLICK:
		m_TalkModeImg.ChangeImage ( "Button514" ) ;
		break ;
	}
}

void CDlgTalk::DeleteTalkTarget()
{
}

void CDlgTalk::SetTalkTargetList()
{
	int i ;
	if ( m_TalkNameEdt.GetWindowTextLength () > 0 &&
		 ( m_uTalkMode == G_CLICK || m_uTalkMode == S_CLICK || m_uTalkMode == H_CLICK ) )
	{
		char strName[16] ;
		m_TalkNameEdt.GetWindowText ( strName, 16 ) ;
		for ( i = 0; i < 5; i++ )
		{
			if ( m_uTargetTalkMode[i] == 0 )
				break ;
			else if ( m_uTargetTalkMode[i] == m_uTalkMode && strcmp ( strName, m_strTargetName[i] ) == 0 )
				return ;
		}

		if ( i == 5 )
		{
			for ( i = 0; i < 4; i++ )
			{
				m_uTargetTalkMode[i] = m_uTargetTalkMode[i + 1] ;
				strcpy ( m_strTargetName[i], m_strTargetName[i + 1] ) ;
			}
			m_uTargetTalkMode[i] = m_uTalkMode ;
			strcpy ( m_strTargetName[i], strName ) ;
			m_nTargetAmount = 5 ;
		}
		else
		{
			m_uTargetTalkMode[i] = m_uTalkMode ;
			strcpy ( m_strTargetName[i], strName ) ;
			m_nTargetAmount = i + 1 ;
		}
	}
	else
	{
		for ( i = 0; i < 5; i++ )
		{
			if ( m_uTargetTalkMode[i] == 0 )
				break ;
			else if ( m_uTargetTalkMode[i] == m_uTalkMode )
				return ;
		}

		if ( i == 5 )
		{
			for ( i = 0; i < 4; i++ )
			{
				m_uTargetTalkMode[i] = m_uTargetTalkMode[i + 1] ;
				strcpy ( m_strTargetName[i], m_strTargetName[i + 1] ) ;
			}
			m_uTargetTalkMode[i] = m_uTalkMode ;
			m_strTargetName[i][0] = NULL ;
			m_nTargetAmount = 5 ;
		}
		else
		{
			m_uTargetTalkMode[i] = m_uTalkMode ;
			m_strTargetName[i][0] = NULL ;
			m_nTargetAmount = i + 1 ;
		}
	}
}

void CDlgTalk::CycleTalkTarget( int nDir )
{
	if ( nDir == SB_LEFT )
	{
		if ( m_nTargetAmount > 0 )
		{
			if ( m_nCurTargetIndex == 0 )
				m_nCurTargetIndex = m_nTargetAmount - 1;
			else
				m_nCurTargetIndex-- ;

			CDlgTalk::SetTalkMode ( m_uTargetTalkMode[m_nCurTargetIndex] ) ;
			if ( m_strTargetName[m_nCurTargetIndex][0] != NULL )
				m_TalkNameEdt.SetWindowText ( m_strTargetName[m_nCurTargetIndex] ) ;
			else
				m_TalkNameEdt.SetWindowText ( NULL ) ;
		}
	}
	else if ( nDir == SB_RIGHT )
	{
		if ( m_nTargetAmount > 0 )
		{
			if ( m_nCurTargetIndex == m_nTargetAmount - 1)
				m_nCurTargetIndex = 0 ;
			else
				m_nCurTargetIndex++ ;

			CDlgTalk::SetTalkMode ( m_uTargetTalkMode[m_nCurTargetIndex] ) ;
			if ( m_strTargetName[m_nCurTargetIndex][0] != NULL )
				m_TalkNameEdt.SetWindowText ( m_strTargetName[m_nCurTargetIndex] ) ;
			else
				m_TalkNameEdt.SetWindowText ( NULL ) ;
		}
	}
}

void CDlgTalk::CycleTalkChannel(int nDir)
{
	if ( nDir == SB_TOP )
	{
		UINT uMode = m_uTalkMode;
		if ( m_uTalkMode == G_CLICK )
			uMode = H_CLICK ;
		else
			uMode-- ;
		CDlgTalk::SetTalkMode ( uMode ) ;
	}
	else if ( nDir == SB_BOTTOM )
	{
		UINT uMode = m_uTalkMode;
		if ( m_uTalkMode == H_CLICK )
			uMode = G_CLICK ;
		else
			uMode++ ;
		CDlgTalk::SetTalkMode ( uMode ) ;
	}
}
