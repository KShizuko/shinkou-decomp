#include "stdafx.h"
#include "myshell.h"
#include "DlgQuest.h"

#include "Hero.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgQuest::CDlgQuest(CWnd* pParent )
	: CDialog(CDlgQuest::IDD, pParent)
{
	m_bShow = false ;
	m_Pnt = CPoint( 0, 0 ) ;
	m_nPntX = 0 ;
	m_fFrameStep = 0 ;
	m_nFrameMode = 0 ;
	m_btCurPage = 0 ;
}


void CDlgQuest::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_QUEST_STA_TIME, m_StaRemainTime);
	DDX_Control(pDX, IDC_QUEST_BTN_REMAIN, m_BtnRemainTime);
	DDX_Control(pDX, IDC_QUEST_LIST, m_LstQuest);
	DDX_Control(pDX, IDC_QUEST_CHK_QUEST, m_ChkQuest);
	DDX_Control(pDX, IDC_QUEST_CHK_CARD, m_ChkCard);
	DDX_Control(pDX, IDC_BTN_HELP, m_BtnHelp);
	DDX_Control(pDX, IDC_QUEST_BTN_ABANDON, m_BtnAbandon);
	DDX_Control(pDX, IDC_QUEST_BTN_DOUBLEEXP, m_BtnDoubleExp);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgQuest, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_QUEST_CHK_QUEST, OnChkQuest)
	ON_BN_CLICKED(IDC_QUEST_CHK_CARD, OnChkCard)
	ON_BN_CLICKED(IDC_QUEST_BTN_ABANDON, OnBtnAbandon)
	ON_BN_CLICKED(IDC_QUEST_BTN_DOUBLEEXP, OnBtnDoubleExp)
	ON_BN_CLICKED(IDC_BTN_HELP, OnBtnHelp)
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
	ON_BN_CLICKED(IDC_QUEST_BTN_REMAIN, OnBtnRemainTime)
END_MESSAGE_MAP()

LRESULT CDlgQuest::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		m_bShow = wParam ;
		if ( wParam == false )
		{
			DXPlaySound ( "Sound/close.wav" ) ;
			CDlgQuest::GetParent()->PostMessage( WM_MY_MESSAGE, ON_RSIDEDLG_CLOSE, 0 ) ;
		}
		else
		{
			DXPlaySound ( "Sound/open.wav" ) ;
			m_dwLastShowTime = TimeGet() ;
			m_nFrameMode = 1 ;
			m_nPntX = _SCR_WIDTH ;
			CDlgQuest::GetParent()->PostMessage( WM_MY_MESSAGE, ON_RSIDEDLG_OPEN, 0 ) ;
			if ( m_LstQuest.GetCount() == 0 )
				CDlgQuest::ResetQuestList() ;
			CDlgQuest::OnBtnRemainTime() ;
		}
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 )
		{
			return true ;
		}
	}

	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgQuest::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush;
}

BOOL CDlgQuest::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgQuest::GetWindowRect ( rect ) ;
	m_fFrameStep = ( float ) rect.Width () * 0.05f ;

	m_ChkQuest.Init( rect.left, rect.top, "Check600", 2 ) ;
	m_ChkCard.Init( rect.left, rect.top, "Check601", 2 ) ;

	m_BtnHelp.Init( rect.left, rect.top, "Button4" ) ;
	m_BtnAbandon.Init( rect.left, rect.top, "Button600" ) ;
	m_BtnDoubleExp.Init( rect.left, rect.top, "Button601" ) ;
	m_BtnClose.Init( rect.left, rect.top, "Button540" ) ;
	m_BtnRemainTime.Init( rect.left, rect.top, "Button603" ) ;

	m_LstQuest.Init( rect.left, rect.top, NULL, SIMPLE_LIST ) ;
	m_LstQuest.SetFontColor( 0xFFFFFF ) ;
	m_LstQuest.SetParentCob( this ) ;

	m_StaRemainTime.Init( rect.left, rect.top ) ;
	m_ChkQuest.SetCheckValue( 1 ) ;

	return TRUE;
}

void CDlgQuest::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_nPntX = x ;
	m_Pnt.y = y ;
}

void CDlgQuest::Show()
{
	if ( m_bShow )
	{
		if ( m_nFrameMode != 0 )
		{
			if ( TimeGet() - m_dwLastShowTime <= 300 )
			{
				m_Pnt.x = m_nPntX - ( TimeGet() - m_dwLastShowTime ) / 15 * m_fFrameStep;
			}
			else
			{
				CRect rect ;
				CDlgQuest::GetWindowRect( rect ) ;
				m_Pnt.x = _SCR_WIDTH - rect.Width() ;
				m_nFrameMode = 0 ;
			}
		}

		CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
													  "Dialog60",
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			ShowAni->Show( m_btCurPage,
						   m_Pnt.x,
						   m_Pnt.y  );
		}
		else
			return ;

		m_ChkQuest.Show( m_Pnt.x, m_Pnt.y ) ;
		m_ChkCard.Show( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show( m_Pnt.x, m_Pnt.y ) ;
		m_BtnAbandon.Show( m_Pnt.x, m_Pnt.y ) ;
		m_BtnRemainTime.Show( m_Pnt.x, m_Pnt.y ) ;
		m_LstQuest.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaRemainTime.Show( m_Pnt.x, m_Pnt.y ) ;
		if ( m_btCurPage == 0 )
			m_BtnDoubleExp.Show( m_Pnt.x, m_Pnt.y ) ;
	}
}

void CDlgQuest::OnChkQuest()
{
	if ( m_btCurPage == 0 )
	{
		m_ChkQuest.SetCheckValue( 1 ) ;
		return ;
	}
	m_ChkCard.SetCheckValue( 0 ) ;
	m_btCurPage = 0 ;
	m_BtnAbandon.ChangeImage( "Button600" ) ;
	m_BtnDoubleExp.EnableWindow( true ) ;
}

void CDlgQuest::OnChkCard()
{
	if ( m_btCurPage == 1 )
	{
		m_ChkCard.SetCheckValue( 1 ) ;
		return ;
	}
	m_ChkQuest.SetCheckValue( 0 ) ;
	m_btCurPage = 1 ;
	m_BtnAbandon.ChangeImage( "Button602" ) ;
	m_BtnDoubleExp.EnableWindow( false ) ;
}

void CDlgQuest::OnBtnAbandon()
{
}

void CDlgQuest::OnBtnDoubleExp()
{
}

void CDlgQuest::OnBtnHelp()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	CDlgQuest::GetParent()->PostMessage( WM_MY_MESSAGE, ON_HELPDLG_SHOW, DLG_QUEST ) ;
}

void CDlgQuest::OnBtnClose()
{
	CDlgQuest::EnableWindow( false ) ;
}

void CDlgQuest::OnBtnRemainTime()
{
	DWORD dwTime = g_objHero.GetRemainTime() ;
	char szTime[32] ;
	sprintf( szTime, "%02d:%02d", dwTime / 3600, dwTime % 3600 / 60 ) ;
	m_StaRemainTime.SetWindowText( szTime ) ;
}

void CDlgQuest::ResetQuestList()
{
	m_LstQuest.ResetContent() ;
	m_LstQuest.AddString( g_objGameDataSet.GetStr( g_objHero.GetQuestText() ) ) ;
}
