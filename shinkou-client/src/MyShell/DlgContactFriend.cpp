#include "stdafx.h"
#include "MyShell.h"
#include "DlgContactFriend.h"

#include "Hero.h"
#include "Friend.h"
#include "GameMsg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifdef _SOUND_DISABLE
	#define DXPlaySound
#endif

CDlgContactFriend::CDlgContactFriend(CWnd* pParent )
	: CDialog(CDlgContactFriend::IDD, pParent)
{
	m_Pnt = CPoint ( 0, 0 ) ;
	m_nCurIndex = -1 ;
}


void CDlgContactFriend::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_HELP, m_BtnHelp);
	DDX_Control(pDX, IDC_IMG_HEADS, m_ImgHead);
	DDX_Control(pDX, IDC_LST_FRIEND, m_LstFriend);
	DDX_Control(pDX, IDC_BTN_ONLINE, m_BtnOnline);
	DDX_Control(pDX, IDC_BTN_LEVWORD, m_BtnLevWord);
	DDX_Control(pDX, IDC_BTN_LEV, m_BtnLev);
	DDX_Control(pDX, IDC_BTN_BREAK, m_BtnBreak);
	DDX_Control(pDX, IDC_BTN_BLOOD, m_BtnBlood);
	DDX_Control(pDX, IDC_STA_WORK, m_StaWork);
	DDX_Control(pDX, IDC_STA_STIRPS, m_StaStirps);
	DDX_Control(pDX, IDC_STA_MERLEV, m_StaMerLev);
	DDX_Control(pDX, IDC_STA_MEREXP, m_StaMerExp);
	DDX_Control(pDX, IDC_STA_LEV, m_StaLev);
	DDX_Control(pDX, IDC_STA_KNIGHT, m_StaKnight);
	DDX_Control(pDX, IDC_STA_FERE, m_StaFere);
	DDX_Control(pDX, IDC_STA_DUKE, m_StaDuke);
}

BEGIN_MESSAGE_MAP(CDlgContactFriend, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_BTN_LEVWORD, OnBtnLevword)
	ON_BN_CLICKED(IDC_BTN_BLOOD, OnBtnBlood)
	ON_BN_CLICKED(IDC_BTN_BREAK, OnBtnBreak)
	ON_BN_CLICKED(IDC_BTN_HELP, OnBtnHelp)
END_MESSAGE_MAP()

LRESULT CDlgContactFriend::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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
			m_LstFriend.GetText ( lParam, strName ) ;
			CFriend* pFriend = g_objHero.GetFriendByName ( strName ) ;
			if ( pFriend != NULL )
				g_objHero.QueryFriend ( pFriend->GetID () ) ;
		}
		else if ( ( int )wParam == -1 )
		{
			m_nCurIndex = lParam ;
			CDlgContactFriend::ClearFriendInfo () ;
		}
		else if ( wParam == 1 )
		{
			m_nCurIndex = lParam ;
			CDlgContactFriend::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_FRIEND_CHAT, lParam ) ;
		}
		else if ( wParam == 2 )
		{
			m_nCurIndex = lParam ;
			CDlgContactFriend::OnBtnLevword () ;
		}
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgContactFriend::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;

	return g_StockBrush ;
}

BOOL CDlgContactFriend::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgContactFriend::GetWindowRect ( rect ) ;

	m_ImgHead.Init ( rect.left, rect.top, NULL, FACE_IMAGE ) ;

	m_BtnOnline.Init ( rect.left, rect.top, "Button829" ) ;
	m_BtnLevWord.Init ( rect.left, rect.top, "Button830" ) ;
	m_BtnLev.Init ( rect.left, rect.top, "Button828" ) ;
	m_BtnBreak.Init ( rect.left, rect.top, "Button832" ) ;
	m_BtnBlood.Init ( rect.left, rect.top, "Button831" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "Button4" ) ;

	m_StaWork.Init ( rect.left, rect.top ) ;
	m_StaStirps.Init ( rect.left, rect.top ) ;
	m_StaMerLev.Init ( rect.left, rect.top ) ;
	m_StaMerExp.Init ( rect.left, rect.top ) ;
	m_StaLev.Init ( rect.left, rect.top ) ;
	m_StaKnight.Init ( rect.left, rect.top ) ;
	m_StaFere.Init ( rect.left, rect.top ) ;
	m_StaDuke.Init ( rect.left, rect.top ) ;

	m_LstFriend.Init ( rect.left, rect.top, NULL, 2 ) ;
	m_LstFriend.SetFontColor ( 0xFFFFFF ) ;
	m_LstFriend.SetParentCob ( this ) ;

	return TRUE;
}

void CDlgContactFriend::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgContactFriend::Show(int x, int y)
{
	CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
												  "Dialog8",
												  EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return ;
	ShowAni->Show ( 8, m_Pnt.x + x, m_Pnt.y + y - 22 ) ;

	m_ImgHead.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnLevWord.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnBreak.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnBlood.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnHelp.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaWork.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaStirps.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaMerLev.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaMerExp.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaLev.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaKnight.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaFere.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaDuke.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_LstFriend.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
}

void CDlgContactFriend::SetFriendList()
{
	CDlgContactFriend::ClearFriendInfo () ;
	m_LstFriend.ResetContent () ;
	int nAmount = g_objHero.GetFriendAmount () ;

	int nOnline = 0 ;
	int i ;
	for ( i = 0; i < nAmount; i++ )
	{
		CFriend* pFriend = g_objHero.GetFriendByIndex ( i ) ;
		if ( pFriend && pFriend->IsOnline () )
			nOnline++ ;
	}
	int nOffLine = nOnline ;

	for ( i = 0; i < nAmount; i++ )
	{
		CFriend* pFriend = g_objHero.GetFriendByIndex ( i ) ;
		if ( pFriend )
		{
			char strListData[64] ;
			strcpy ( strListData, pFriend->GetName () ) ;
			if ( pFriend->IsOnline () )
			{
				m_LstFriend.InsertString ( 0, strListData ) ;
				m_LstFriend.SetListRealIndex ( nOnline - 1, 1 ) ;
				nOnline-- ;
			}
			else
			{
				m_LstFriend.AddString ( strListData ) ;
				m_LstFriend.SetListRealIndex ( nOffLine, -1 ) ;
				nOffLine++ ;
			}
		}
	}
}

void CDlgContactFriend::SetFriendInfo()
{
	char strName[16] ;
	m_LstFriend.GetText ( m_nCurIndex, strName ) ;
	if ( strlen ( strName ) == 0 )
		return ;
	CFriend* pFriend = g_objHero.GetFriendByName ( strName ) ;
	if ( pFriend == NULL )
		return ;

	m_ImgHead.InsertImage ( NULL, pFriend->GetFace (), pFriend->GetLook (), false, 1 ) ;
	m_StaWork.SetWindowText ( pFriend->GetProfessionalName () ) ;
	char strText[32] ;
	strncpy ( strText, g_objGameDataSet.GetStr ( 10519 + pFriend->GetRace () ), sizeof ( strText ) - 1 ) ;
	strText[sizeof ( strText ) - 1] = 0 ;
	m_StaStirps.SetWindowText ( strText ) ;
	_itoa ( pFriend->GetLevel (), strText, 10 ) ;
	m_StaLev.SetWindowText ( strText ) ;
	m_StaKnight.SetWindowText ( pFriend->GetSyndicateName () ) ;
	m_StaFere.SetWindowText ( pFriend->GetMate () ) ;
	m_StaDuke.SetWindowText ( pFriend->GetRankName () ) ;
	_itoa ( pFriend->GetInfo1 (), strText, 10 ) ;
	m_StaMerLev.SetWindowText ( strText ) ;
	_itoa ( pFriend->GetInfo0 (), strText, 10 ) ;
	m_StaMerExp.SetWindowText ( strText ) ;
}

void CDlgContactFriend::ClearFriendInfo()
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

void CDlgContactFriend::OnBtnLevword()
{
	if ( m_nCurIndex == -1 )
	{
		g_objGameMsg.AddMsg ( g_objGameDataSet.GetStr ( 10598 ), 2005, 0xFF0000, 0, false ) ;
		return ;
	}
	DXPlaySound ( "Sound/confirm.wav" ) ;
	char* pszName = new char[32] ;
	m_LstFriend.GetText ( m_nCurIndex, pszName ) ;
	if ( strlen ( pszName ) != 0 )
	{
		if ( m_LstFriend.GetListRealIndex ( m_nCurIndex ) == -1 )
			CDlgContactFriend::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_FRIEND_LEAVE, ( LPARAM )pszName ) ;
	}
}

void CDlgContactFriend::OnBtnBlood()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	CDlgContactFriend::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_FRIEND_ADD ) ;
}

void CDlgContactFriend::OnBtnBreak()
{
	DXPlaySound ( "Sound/delete.wav" ) ;
	if ( m_nCurIndex != -1 )
		CDlgContactFriend::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_FRDSTATE_DEL ) ;
	else
		g_objGameMsg.AddMsg ( g_objGameDataSet.GetStr ( 10558 ), 2005, 0xFF0000, 0, false ) ;
}

void CDlgContactFriend::DelSelectFriend()
{
	if ( m_nCurIndex == -1 )
		return ;
	char strName[32] ;
	m_LstFriend.GetText ( m_nCurIndex, strName ) ;
	CFriend* pFriend = g_objHero.GetFriendByName ( strName ) ;
	if ( pFriend != NULL )
		g_objHero.BreakOffFriend ( pFriend->GetID () ) ;
}

void CDlgContactFriend::OnBtnHelp()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	CDlgContactFriend::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_HELPDLG_SHOW, 8 ) ;
}
