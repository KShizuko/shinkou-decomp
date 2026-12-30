#include "stdafx.h"
#include "MyShell.h"
#include "DlgChat.h"

#include "GameMsg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgChat::CDlgChat(CWnd* pParent )
	: CDialog(CDlgChat::IDD, pParent)
{
	m_Pnt = CPoint ( 0, 0 ) ;
	m_usCurChannel = 0 ;
	m_dwCurColor = 0 ;
	m_bColorList = false ;
	for ( int i = 0; i < 6; i++ )
		m_nColorLog[i] = 3 ;
	m_dwColor[0] = 0xFFFFFF ;
	m_dwColor[1] = 0xE50091 ;
	m_dwColor[2] = 0xFFA09D ;
	m_dwColor[3] = 0xFFFF00 ;
	m_dwColor[4] = 0x00FF00 ;
	m_dwColor[5] = 0x8400C8 ;
	m_dwColor[6] = 0x277700 ;
	m_dwColor[7] = 0xFE0000 ;
	m_dwColor[8] = 0x0000FE ;
	m_dwColor[9] = 0x00FFFF ;
}


void CDlgChat::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CHAT_IMG_CC9, m_ChatImgCc9);
	DDX_Control(pDX, IDC_CHAT_IMG_CC10, m_ChatImgCc10);
	DDX_Control(pDX, IDC_CHAT_IMG_CC1, m_ChatImgCc1);
	DDX_Control(pDX, IDC_CHAT_IMG_CC2, m_ChatImgCc2);
	DDX_Control(pDX, IDC_CHAT_IMG_CC3, m_ChatImgCc3);
	DDX_Control(pDX, IDC_CHAT_IMG_CC4, m_ChatImgCc4);
	DDX_Control(pDX, IDC_CHAT_IMG_CC5, m_ChatImgCc5);
	DDX_Control(pDX, IDC_CHAT_IMG_CC6, m_ChatImgCc6);
	DDX_Control(pDX, IDC_CHAT_IMG_CC7, m_ChatImgCc7);
	DDX_Control(pDX, IDC_CHAT_IMG_CC8, m_ChatImgCc8);
	DDX_Control(pDX, IDC_CHAT_IMG_BC, m_ChatImgBc);
	DDX_Control(pDX, IDC_CHAT_IMG_DC, m_ChatImgDc);
	DDX_Control(pDX, IDC_CHAT_IMG_GC, m_ChatImgGc);
	DDX_Control(pDX, IDC_CHAT_IMG_SC, m_ChatImgSc);
	DDX_Control(pDX, IDC_CHAT_IMG_HC, m_ChatImgHc);
	DDX_Control(pDX, IDC_CHAT_CHK_S, m_ChatBtnS);
	DDX_Control(pDX, IDC_CHAT_CHK_H, m_ChatBtnH);
	DDX_Control(pDX, IDC_CHAT_CHK_G, m_ChatBtnG);
	DDX_Control(pDX, IDC_CHAT_CHK_D, m_ChatBtnD);
	DDX_Control(pDX, IDC_CHAT_CHK_B, m_ChatBtnB);
}


BEGIN_MESSAGE_MAP(CDlgChat, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_CHAT_BTN_CLOSES, OnChatBtnCloses)
	ON_BN_CLICKED(IDC_BTN_HELP, OnBtnHelp)
	ON_BN_CLICKED(IDC_CHAT_CLOSEB, OnChatCloseb)
	ON_BN_CLICKED(IDC_CHAT_BTN_RECORD, OnChatBtnRecord)
	ON_BN_CLICKED(IDC_CHAT_BTN_SIFT, OnChatBtnSift)
	ON_BN_CLICKED(IDC_CHAT_CHK_G, OnChatChkG)
	ON_BN_CLICKED(IDC_CHAT_CHK_B, OnChatChkB)
	ON_BN_CLICKED(IDC_CHAT_CHK_D, OnChatChkD)
	ON_BN_CLICKED(IDC_CHAT_CHK_H, OnChatChkH)
	ON_BN_CLICKED(IDC_CHAT_CHK_S, OnChatChkS)
	ON_BN_CLICKED(IDC_CHAT_IMG_GC, OnChatImgGc)
	ON_BN_CLICKED(IDC_CHAT_IMG_DC, OnChatImgDc)
	ON_BN_CLICKED(IDC_CHAT_IMG_SC, OnChatImgSc)
	ON_BN_CLICKED(IDC_CHAT_IMG_BC, OnChatImgBc)
	ON_BN_CLICKED(IDC_CHAT_IMG_HC, OnChatImgHc)
	ON_BN_CLICKED(IDC_CHAT_IMG_CC1, OnChatImgCc1)
	ON_BN_CLICKED(IDC_CHAT_IMG_CC2, OnChatImgCc2)
	ON_BN_CLICKED(IDC_CHAT_IMG_CC3, OnChatImgCc3)
	ON_BN_CLICKED(IDC_CHAT_IMG_CC4, OnChatImgCc4)
	ON_BN_CLICKED(IDC_CHAT_IMG_CC5, OnChatImgCc5)
	ON_BN_CLICKED(IDC_CHAT_IMG_CC6, OnChatImgCc6)
	ON_BN_CLICKED(IDC_CHAT_IMG_CC7, OnChatImgCc7)
	ON_BN_CLICKED(IDC_CHAT_IMG_CC8, OnChatImgCc8)
	ON_BN_CLICKED(IDC_CHAT_IMG_CC10, OnChatImgCc10)
	ON_BN_CLICKED(IDC_CHAT_IMG_CC9, OnChatImgCc9)
END_MESSAGE_MAP()

LRESULT CDlgChat::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 ) 
			return true;
	}

	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgChat::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush ;
}

BOOL CDlgChat::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	CRect rect ;
	CDlgChat::GetWindowRect ( rect ) ;

	m_ChatBtnG.Init ( rect.left, rect.top, "Button555" ) ;
	m_ChatBtnB.Init ( rect.left, rect.top, "Button553" ) ;
	m_ChatBtnD.Init ( rect.left, rect.top, "Button551" ) ;
	m_ChatBtnH.Init ( rect.left, rect.top, "Button554" ) ;
	m_ChatBtnS.Init ( rect.left, rect.top, "Button552" ) ;

	m_ChatImgBc.Init ( rect.left, rect.top, "Image363", BG_IMAGE, -1 ) ;
	m_ChatImgDc.Init ( rect.left, rect.top, "Image363", BG_IMAGE, -1 ) ;
	m_ChatImgGc.Init ( rect.left, rect.top, "Image363", BG_IMAGE, -1 ) ;
	m_ChatImgSc.Init ( rect.left, rect.top, "Image363", BG_IMAGE, -1 ) ;
	m_ChatImgHc.Init ( rect.left, rect.top, "Image363", BG_IMAGE, -1 ) ;

	m_ChatImgCc1.Init ( rect.left, rect.top, "Image360", BG_IMAGE, -1 ) ;
	m_ChatImgCc2.Init ( rect.left, rect.top, "Image361", BG_IMAGE, -1 ) ;
	m_ChatImgCc3.Init ( rect.left, rect.top, "Image362", BG_IMAGE, -1 ) ;
	m_ChatImgCc4.Init ( rect.left, rect.top, "Image363", BG_IMAGE, -1 ) ;
	m_ChatImgCc5.Init ( rect.left, rect.top, "Image364", BG_IMAGE, -1 ) ;
	m_ChatImgCc6.Init ( rect.left, rect.top, "Image365", BG_IMAGE, -1 ) ;
	m_ChatImgCc7.Init ( rect.left, rect.top, "Image366", BG_IMAGE, -1 ) ;
	m_ChatImgCc8.Init ( rect.left, rect.top, "Image367", BG_IMAGE, -1 ) ;
	m_ChatImgCc9.Init ( rect.left, rect.top, "Image368", BG_IMAGE, -1 ) ;
	m_ChatImgCc10.Init ( rect.left, rect.top, "Image369", BG_IMAGE, -1 ) ;

	return TRUE;
}

void CDlgChat::OnMove(int x, int y) 
{
	CDialog::OnMove(x, y);
	
	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgChat::Show( int x, int y )
{
	int nX = x + m_Pnt.x ;
	int nY = y + m_Pnt.y ;
	m_ChatBtnH.Show ( nX, nY ) ;
	m_ChatBtnG.Show ( nX, nY ) ;
	m_ChatBtnD.Show ( nX, nY ) ;
	m_ChatBtnB.Show ( nX, nY ) ;
	m_ChatBtnS.Show ( nX, nY ) ;

	m_ChatImgBc.Show ( nX, nY ) ;
	m_ChatImgDc.Show ( nX, nY ) ;
	m_ChatImgGc.Show ( nX, nY ) ;
	m_ChatImgSc.Show ( nX, nY ) ;
	m_ChatImgHc.Show ( nX, nY ) ;

	if ( m_bColorList )
	{
		m_ChatImgCc1.Show ( nX, nY ) ;
		m_ChatImgCc2.Show ( nX, nY ) ;
		m_ChatImgCc3.Show ( nX, nY ) ;
		m_ChatImgCc4.Show ( nX, nY ) ;
		m_ChatImgCc5.Show ( nX, nY ) ;
		m_ChatImgCc6.Show ( nX, nY ) ;
		m_ChatImgCc7.Show ( nX, nY ) ;
		m_ChatImgCc8.Show ( nX, nY ) ;
		m_ChatImgCc9.Show ( nX, nY ) ;
		m_ChatImgCc10.Show ( nX, nY ) ;
	}
}

void CDlgChat::OnChatBtnCloses() 
{
	CDlgChat::ShowWindow ( SW_HIDE ) ;	
}

void CDlgChat::OnBtnHelp() 
{
	CDlgChat::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_HELPDLG_SHOW, DLG_CHAT ) ;
}

void CDlgChat::OnChatCloseb() 
{
	CDlgChat::ShowWindow ( SW_HIDE ) ;
}

void CDlgChat::OnChatBtnRecord() 
{
	CDlgChat::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_TALK_LOG ) ;
}

void CDlgChat::OnChatBtnSift() 
{
	CDlgChat::ShowWindow ( SW_HIDE ) ;
	CDlgChat::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_CHAT_SIFT ) ;
}

void CDlgChat::OnChatImgGc() 
{
	m_bColorList = !m_bColorList ;
	if ( m_bColorList )
		m_usCurChannel = _TXTATR_TALK ;
}

void CDlgChat::OnChatImgDc() 
{
	m_bColorList = !m_bColorList ;
	if ( m_bColorList )
		m_usCurChannel = _TXTATR_TEAM ;
}

void CDlgChat::OnChatImgSc() 
{
	m_bColorList = !m_bColorList ;
	if ( m_bColorList )
		m_usCurChannel = _TXTATR_PRIVATE ;
}

void CDlgChat::OnChatImgBc() 
{
	m_bColorList = !m_bColorList ;
	if ( m_bColorList )
		m_usCurChannel = _TXTATR_SYNDICATE ;
}

void CDlgChat::OnChatImgHc() 
{
	m_bColorList = !m_bColorList ;
	if ( m_bColorList )
		m_usCurChannel = _TXTATR_FRIEND ;
}

void CDlgChat::OnChatImgCc1() 
{
	if ( m_bColorList )
	{
		g_objGameMsg.SetChannelColor ( m_usCurChannel, m_dwColor[0] ) ;
		CDlgChat::ChangeColor ( 360 ) ;
		m_bColorList = false ;
	}
}

void CDlgChat::OnChatImgCc2() 
{
	if ( m_bColorList )
	{
		g_objGameMsg.SetChannelColor ( m_usCurChannel, m_dwColor[1] ) ;
		CDlgChat::ChangeColor ( 361 ) ;
		m_bColorList = false ;
	}
}

void CDlgChat::OnChatImgCc3() 
{
	if ( m_bColorList )
	{
		g_objGameMsg.SetChannelColor ( m_usCurChannel, m_dwColor[2] ) ;
		CDlgChat::ChangeColor ( 362 ) ;
		m_bColorList = false ;
	}
}

void CDlgChat::OnChatImgCc4() 
{
	if ( m_bColorList )
	{
		g_objGameMsg.SetChannelColor ( m_usCurChannel, m_dwColor[3] ) ;
		CDlgChat::ChangeColor ( 363 ) ;
		m_bColorList = false ;
	}
}

void CDlgChat::OnChatImgCc5() 
{
	if ( m_bColorList )
	{
		g_objGameMsg.SetChannelColor ( m_usCurChannel, m_dwColor[4] ) ;
		CDlgChat::ChangeColor ( 364 ) ;
		m_bColorList = false ;
	}
}

void CDlgChat::OnChatImgCc6() 
{
	if ( m_bColorList )
	{
		g_objGameMsg.SetChannelColor ( m_usCurChannel, m_dwColor[5] ) ;
		CDlgChat::ChangeColor ( 365 ) ;
		m_bColorList = false ;
	}
}

void CDlgChat::OnChatImgCc7() 
{
	if ( m_bColorList )
	{
		g_objGameMsg.SetChannelColor ( m_usCurChannel, m_dwColor[6] ) ;
		CDlgChat::ChangeColor ( 366 ) ;
		m_bColorList = false ;
	}
}

void CDlgChat::OnChatImgCc8() 
{
	if ( m_bColorList )
	{
		g_objGameMsg.SetChannelColor ( m_usCurChannel, m_dwColor[7] ) ;
		CDlgChat::ChangeColor ( 367 ) ;
		m_bColorList = false ;
	}
}

void CDlgChat::OnChatImgCc9() 
{
	if ( m_bColorList )
	{
		g_objGameMsg.SetChannelColor ( m_usCurChannel, m_dwColor[8] ) ;
		CDlgChat::ChangeColor ( 368 ) ;
		m_bColorList = false ;
	}
}

void CDlgChat::OnChatImgCc10() 
{
	if ( m_bColorList )
	{
		g_objGameMsg.SetChannelColor ( m_usCurChannel, m_dwColor[9] ) ;
		CDlgChat::ChangeColor ( 369 ) ;
		m_bColorList = false ;
	}
}

void CDlgChat::ChangeColor(int nColorIndex)
{
	char strImg[16] ;
	sprintf ( strImg, "Image%d", nColorIndex ) ;
	switch ( m_usCurChannel )
	{
	case _TXTATR_TALK:
		m_ChatImgGc.InsertImage ( strImg ) ;
		m_nColorLog[0] = nColorIndex % 10 ;
		break ;
	case _TXTATR_FRIEND:
		m_ChatImgHc.InsertImage ( strImg ) ;
		m_nColorLog[1] = nColorIndex % 10 ;
		break ;
	case _TXTATR_SYNDICATE:
		m_ChatImgBc.InsertImage ( strImg ) ;
		m_nColorLog[2] = nColorIndex % 10 ;
		break ;
	case _TXTATR_TEAM:
		m_ChatImgDc.InsertImage ( strImg ) ;
		m_nColorLog[3] = nColorIndex % 10 ;
		break ;
	case _TXTATR_PRIVATE:
		m_ChatImgSc.InsertImage ( strImg ) ;
		m_nColorLog[4] = nColorIndex % 10 ;
		break ;
	default:
		break ;
	}
}

void CDlgChat::OnChatChkG() 
{
	OnChatImgGc();
}

void CDlgChat::OnChatChkB() 
{
	OnChatImgBc();
}

void CDlgChat::OnChatChkD() 
{
	OnChatImgDc();
}

void CDlgChat::OnChatChkH() 
{
	OnChatImgHc();
}

void CDlgChat::OnChatChkS() 
{
	OnChatImgSc();
}