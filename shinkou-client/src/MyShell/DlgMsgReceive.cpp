#include "stdafx.h"
#include "myshell.h"
#include "DlgMsgReceive.h"

#include "GameMsg.h"
#include "Hero.h"
#include "Friend.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgMsgReceive::CDlgMsgReceive(CWnd* pParent )
	: CDialog(CDlgMsgReceive::IDD, pParent)
{
	m_bShow = false ;
	m_nCurIndex = 0 ;
}


void CDlgMsgReceive::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MSGRECEIVE_TIME, m_MsgReceiveTime);
	DDX_Control(pDX, IDC_BTN_UP, m_BtnUp);
	DDX_Control(pDX, IDC_BTN_DOWN, m_BtnDown);
	DDX_Control(pDX, IDC_MSGRECEIVE_DATA, m_MsgReceiveData);
	DDX_Control(pDX, IDC_MSGRECEIVE_NAME, m_MsgReceiveName);
	DDX_Control(pDX, IDC_MSGRECEIVE_CLOSEB, m_MsgReceiveClose);
	DDX_Control(pDX, IDC_MSGRECEIVE_REVERT, m_MsgReceiveRevert);
}


BEGIN_MESSAGE_MAP(CDlgMsgReceive, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_MSGRECEIVE_BTN_CLOSES, OnMsgreceiveCloses)
	ON_BN_CLICKED(IDC_MSGRECEIVE_CLOSEB, OnMsgreceiveCloseb)
	ON_BN_CLICKED(IDC_BTN_HELP, OnBtnHelp)
	ON_BN_CLICKED(IDC_MSGRECEIVE_REVERT, OnMsgreceiveRevert)
	ON_BN_CLICKED(IDC_MSGRECEIVE_NEXT, OnMsgreceiveNext)
	ON_BN_CLICKED(IDC_MSGRECEIVE_PRE, OnMsgreceivePre)
	ON_BN_CLICKED(IDC_MSGRECEIVE_DELALL, OnMsgreceiveDelall)
	ON_BN_CLICKED(IDC_BTN_UP, OnBtnUp)
	ON_BN_CLICKED(IDC_BTN_DOWN, OnBtnDown)
END_MESSAGE_MAP()

LRESULT CDlgMsgReceive::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		m_bShow = wParam ;
		if ( m_bShow )
			CDlgMsgReceive::SetReceiveMsg () ;
		break ;
	case WM_COMMAND:
		if ( wParam == 1 )
		{
			return true ;
		}
		else if ( wParam == 2 )
		{
			return true ;
		}
		break ;

	}

	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgMsgReceive::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush ;
}

BOOL CDlgMsgReceive::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgMsgReceive::GetWindowRect ( rect ) ;

	m_MsgReceiveClose.Init ( rect.left, rect.top, "Button540" ) ;
	m_MsgReceiveRevert.Init ( rect.left, rect.top, "Button332" ) ;
	m_BtnUp.Init ( rect.left, rect.top, "Button203" ) ;
	m_BtnDown.Init ( rect.left, rect.top, "Button204" ) ;

	m_MsgReceiveName.Init ( rect.left, rect.top ) ;
	m_MsgReceiveTime.Init ( rect.left, rect.top ) ;

	m_MsgReceiveData.Init ( rect.left, rect.top, NULL, 0x000000, 0xffffff ) ;
	m_MsgReceiveData.SetMultiLine ( true ) ;
	m_MsgReceiveData.SetLimitText ( 256 ) ;
	m_MsgReceiveData.SetOffset ( CPoint ( 2, 3 ) ) ;
	return TRUE;
}

void CDlgMsgReceive::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;

}

void CDlgMsgReceive::Show()
{
	if ( m_bShow )
	{
		CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
													  "Dialog39",
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			ShowAni->Show ( 0,
							m_Pnt.x,
							m_Pnt.y ) ;
			ShowAni->Show ( 1,
							m_Pnt.x + 256,
							m_Pnt.y ) ;
		}
		else
			return ;

		m_MsgReceiveClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MsgReceiveRevert.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnUp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnDown.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_MsgReceiveName.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MsgReceiveTime.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MsgReceiveData.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
}


void CDlgMsgReceive::OnMsgreceiveCloses()
{
}

void CDlgMsgReceive::OnMsgreceiveCloseb()
{
	CDlgMsgReceive::EnableWindow ( false ) ;
}

void CDlgMsgReceive::OnBtnHelp()
{
	CDlgMsgReceive::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_HELPDLG_SHOW, DLG_MSGRECEIVE ) ;
}

void CDlgMsgReceive::OnMsgreceiveRevert()
{
	CDlgMsgReceive::EnableWindow ( false ) ;
	char *strName = new char[32] ;
	m_MsgReceiveName.GetWindowText ( strName, 32 ) ;
	CDlgMsgReceive::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSGREC_REVERT, ( LPARAM )strName ) ;
}

void CDlgMsgReceive::SetReceiveMsg()
{
	char strTxt[256] ;
	char strName[32] ;
	char strTime[32] ;
	m_MsgReceiveRevert.EnableWindow ( false ) ;
	if ( g_objGameMsg.GetLeaveWordByIndex ( m_nCurIndex, strTxt, strName, strTime ) )
	{
		CFriend* pFriend = g_objHero.GetFriendByName ( strName ) ;
		if ( pFriend && !pFriend->IsOnline () )
			m_MsgReceiveRevert.EnableWindow ( true ) ;
		m_MsgReceiveName.SetWindowText ( strName ) ;
		m_MsgReceiveTime.SetWindowText ( strTime ) ;
		m_MsgReceiveData.SetWindowText ( strTxt ) ;
	}
}

void CDlgMsgReceive::OnMsgreceivePre()
{
}

void CDlgMsgReceive::OnMsgreceiveNext()
{
}

void CDlgMsgReceive::OnMsgreceiveDelall()
{
}

void CDlgMsgReceive::OnBtnUp()
{
	if ( m_nCurIndex > 0 )
	{
		m_nCurIndex-- ;
		CDlgMsgReceive::SetReceiveMsg() ;
	}
}

void CDlgMsgReceive::OnBtnDown()
{
	if ( m_nCurIndex < g_objGameMsg.GetLeaveWordAmount () - 1 )
	{
		m_nCurIndex++ ;
		CDlgMsgReceive::SetReceiveMsg() ;
	}
}