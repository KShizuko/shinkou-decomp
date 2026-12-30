#include "stdafx.h"
#include "MyShell.h"
#include "DlgConfirm.h"
#include "ND_Bitmap.h"

#include "Hero.h"
#include "NetCmd.h"
#include "shinkou_runtime.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const float _DLG_WIDTH = 110.0;

CDlgConfirm::CDlgConfirm(CWnd* pParent )
	: CDialog(CDlgConfirm::IDD, pParent)
{
	m_bShow = false ;
	m_nEdtNum = 0 ;
	m_nLine = 0 ;
	m_Pnt = CPoint ( 0, 0 ) ;
}


void CDlgConfirm::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CONFIRM_EDT_NAME, m_ConfirmEdtName);
	DDX_Control(pDX, IDC_CONFIRM_EDT_DATA, m_ConfirmEdtData);
	DDX_Control(pDX, IDC_CONFIRM_BTN_OK, m_ConfirmBtnOk ) ;
	DDX_Control(pDX, IDC_CONFIRM_BTN_CANCEL, m_ConfirmBtnCancel ) ;
}


BEGIN_MESSAGE_MAP(CDlgConfirm, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_CONFIRM_BTN_OK, OnConfirmBtnOk)
	ON_BN_CLICKED(IDC_CONFIRM_BTN_CANCEL, OnConfirmBtnCancel)
	ON_EN_CHANGE(IDC_CONFIRM_EDT_DATA, OnChangeConfirmEdtData)
END_MESSAGE_MAP()

HBRUSH CDlgConfirm::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush ;
}

BOOL CDlgConfirm::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgConfirm::GetWindowRect ( rect ) ;

	m_ConfirmEdtData.Init ( rect.left, rect.top ) ;
	m_ConfirmEdtData.SetLimitText ( 7 ) ;

	m_ConfirmEdtName.Init ( rect.left, rect.top ) ;
	m_ConfirmEdtData.SetLimitText ( 16 ) ;

	m_ConfirmBtnOk.Init ( rect.left, rect.top, "Button150" ) ;
	m_ConfirmBtnCancel.Init ( rect.left, rect.top, "Button151" ) ;

	m_ConfirmEdtData.GetWindowRect ( rect ) ;
	m_ConfirmEdtData.MoveWindow ( 13, m_Pnt.y + 32, rect.Width (), rect.Height () ) ;
	m_ConfirmEdtName.GetWindowRect ( rect ) ;
	m_ConfirmEdtName.MoveWindow ( 13, m_Pnt.y + 32, rect.Width (), rect.Height () ) ;

	return TRUE;
}

void CDlgConfirm::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;

}

LRESULT CDlgConfirm::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		m_bShow = wParam ;
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
		{
			CDlgConfirm::OnConfirmBtnOk () ;
			return true ;
		}
		else if ( wParam == 2 )
		{
			CDlgConfirm::OnConfirmBtnCancel () ;
			return true ;
		}

	}

	return CDialog::WindowProc(message, wParam, lParam);
}

void CDlgConfirm::OnConfirmBtnOk()
{
	switch ( m_uType )
	{
	case TRADE_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_TRADE_ACCEPT ) ;
		break ;
	case TEAMJOIN_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_TEAMJOIN_ACCEPT ) ;
		break ;
	case TEAMINVITE_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_TEAMINVITE_ACCEPT ) ;
		break ;
	case FACTIONJOIN_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_FACTIONJOIN_ACCEPT ) ;
		break ;
	case FACTIONINVITE_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_FACTIONINVITE_ACCEPT ) ;
		break ;
	case MONEYDROP_CONFIRM:
		if ( m_nEdtNum > 0 && ( DWORD )m_nEdtNum <= g_objHero.GetMoney () )
		{
			CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MONEYDROP_ACCEPT, m_nEdtNum ) ;
		}
		m_ConfirmEdtData.SetWindowText ( NULL ) ;
		break ;
	case FRIENDDEL_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_FRIENDDEL_ACCEPT ) ;
		break ;
	case FRIENDADD_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_FRIENDADD_ACCEPT, m_TargetID ) ;
		break ;
	case TALKDEL_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_TALKDEL_ACCEPT ) ;
		break ;
	case FACTIONOUT_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_FACTIONOUT_ACCEPT ) ;
		break ;
	case FACTIONSUB_CONFIRM:
		if ( m_nEdtNum > 0 && ( DWORD )m_nEdtNum <= g_objHero.GetMoney () )
		{
			CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_FACTIONSUB_ACCEPT, m_nEdtNum ) ;
		}
		m_ConfirmEdtData.SetWindowText ( NULL ) ;
		break ;
	case MPCBOOTHADD_CONFIRM:
		if ( m_nEdtNum > 0 )
		{
			CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MPCBOOTHADD_ACCEPT, m_nEdtNum ) ;
		}
		m_ConfirmEdtData.SetWindowText ( NULL ) ;
		break ;
	case MPCBOOTHCHG_CONFIRM:
		if ( m_nEdtNum > 0 )
		{
			CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_74, m_nEdtNum ) ;
		}
		m_ConfirmEdtData.SetWindowText ( NULL ) ;
		break ;
	case FACTIONDEL_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_ACTION_INI, 1 ) ;
		break ;
	case BOOTHOPEN_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_BOOTHOPEN_ACCEPT, m_TargetID ) ;
		break ;
	case MPCCOURT_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MPCCOURT_ACCEPT, m_TargetID ) ;
		break ;
	case IMPTITEM_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_IMPTITEM_ACCEPT ) ;
		break ;
	case DROPITEM_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_DROPITEM_ACCEPT ) ;
		break ;
	case TACKOFF_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_TACKOFF_ACCEPT ) ;
		break ;
	case JOINDICE_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_JOINDICE_ACCEPT, m_TargetID ) ;
		break ;
	case OUTDICE_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_OUTDICE_ACCEPT ) ;
		break ;
	case ENEMYDEL_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_ENEMYDEL_ACCEPT ) ;
		break ;
	case RESOURCE_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_RESOURCE_ACCEPT ) ;
		break ;
	case EXIT_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_105, m_TargetID ) ;
		break ;
	case ROLECREATE_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_112, m_TargetID ) ;
		break ;
	case SPLITITEM_CONFIRM:
		if ( m_nEdtNum > 0 )
		{
			LPARAM lParam = MAKELONG ( m_TargetID, m_nEdtNum ) ;
			CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_114, lParam ) ;
		}
		break ;
	case CLOSECHANNEL_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_111 ) ;
		break ;
	case SYNALLY_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_120 ) ;
		break ;
	case SYNANTAGONIZE_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_121 ) ;
		break ;
	case SYNAPPOINTSUB_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_126 ) ;
		break ;
	case SYNAPPOINTLORD_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_127 ) ;
		break ;
	case SYNDEMISE_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_128 ) ;
		break ;
	case SYNUNAPPOINT_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_129 ) ;
		break ;
	case SYNCREATESUB_CONFIRM:
		{
			char szSynName[32] ;
			m_ConfirmEdtName.GetWindowText ( szSynName, 32 ) ;
			CNetCmd::SynCreateSubsyn ( m_TargetID, szSynName ) ;
		}
		break ;
	case SYNDISBANDSUB_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_133 ) ;
		break ;
	case SYNDISBAND_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_135 ) ;
		break ;
	case ROLEDELWARN_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_136 ) ;
		break ;
	case ROLEDEL_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_137 ) ;
		break ;
	case STUDENTAPPLY_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_139 ) ;
		break ;
	default:
		break ;
	}
	if ( m_ConfirmEdtData.IsWindowEnabled () )
		m_ConfirmEdtData.SetWindowText ( NULL ) ;
	m_nLine = 0 ;
	CDlgConfirm::EnableWindow ( false ) ;
}

void CDlgConfirm::OnConfirmBtnCancel()
{
	DXPlaySound ( "Sound/delete.wav" ) ;
	switch ( m_uType )
	{
	case TRADE_CONFIRM:
		g_objHero.Reject ( 1 ) ;
		break ;
	case TEAMJOIN_CONFIRM:
	case TEAMINVITE_CONFIRM:
		g_objHero.Reject ( 2 ) ;
		break ;
	case FRIENDADD_CONFIRM:
		g_objHero.Reject ( 0 ) ;
		break ;
	case FACTIONDEL_CONFIRM:
	case SYNAPPOINTSUB_CONFIRM:
	case SYNAPPOINTLORD_CONFIRM:
	case SYNDEMISE_CONFIRM:
	case SYNUNAPPOINT_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_ACTION_INI ) ;
		break ;
	case IMPTITEM_CONFIRM:
	case DROPITEM_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_1003 ) ;
		break ;
	case EXIT_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_106 ) ;
		break ;
	case ROLECREATE_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_113, m_TargetID ) ;
		break ;
	case SYNCREATESUB_CONFIRM:
	case SYNDISBANDSUB_CONFIRM:
	case SYNDISBAND_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_131 ) ;
		break ;
	default:
		break ;
	}
	m_nLine = 0 ;
	CDlgConfirm::EnableWindow ( false ) ;
	CDlgConfirm::GetParent ()->SetFocus () ;
}

void CDlgConfirm::ShowTextLines ( int nPosX )
{
	int nOffset = 0 ;
	int nPosY = 0 ;
	for ( int i = 0; i < m_nLine; i++ )
	{
		char strLine[52] ;
		if ( m_bLine[i + 1] )
		{
			strncpy ( strLine, m_strText + nOffset, ACTION_MSG_WIDTH ) ;
			strLine[ACTION_MSG_WIDTH] = 0 ;
			nOffset += ACTION_MSG_WIDTH ;
		}
		else
		{
			strncpy ( strLine, m_strText + nOffset, ACTION_MSG_WIDTH - 1 ) ;
			strLine[ACTION_MSG_WIDTH - 1] = 0 ;
			nOffset += ACTION_MSG_WIDTH - 1 ;
		}
		CMyBitmap::ShowString ( nPosX,
								m_Pnt.y + 12 + nPosY,
								0xffff00,
								strLine ) ;
		nPosY += 18 ;
	}
}

void CDlgConfirm::Show()
{
	if ( m_bShow )
	{
		CAni* ShowAni ;
		if ( m_uType == MPCCOURT_CONFIRM )
		{
			ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
														  "Dialog45",
														  EXIGENCE_IMMEDIATE ) ;
			if ( ShowAni != NULL )
				ShowAni->Show ( 0,
								m_Pnt.x - 53,
								m_Pnt.y - 40 ) ;
			else
				return ;
		}
		else if ( m_uType == ACTION_CONFIRM || m_uType == FRIENDADD_CONFIRM || m_uType == FRIENDADDSUC_CONFIRM || m_uType == ROLEDELWARN_CONFIRM )
		{
			ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
														  "Dialog15",
														  EXIGENCE_IMMEDIATE ) ;
			if ( ShowAni != NULL )
			{
				ShowAni->Show ( 2,
								m_Pnt.x - 125,
								m_Pnt.y ) ;
				ShowAni->Show ( 1,
								m_Pnt.x + 92,
								m_Pnt.y ) ;
			}
			else
				return ;
		}
		else
		{
			ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
														  "Dialog15",
														  EXIGENCE_IMMEDIATE ) ;
			if ( ShowAni != NULL )
				ShowAni->Show ( 0,
								m_Pnt.x - 18,
								m_Pnt.y ) ;
			else
				return ;
		}

		m_ConfirmBtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ConfirmBtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;

		char strText[64] ;
		switch ( m_uType )
		{
		case TRADE_CONFIRM:
			if ( m_strText )
			{
			CMyBitmap::ShowString ( m_Pnt.x + m_nLeftLeft,
									m_Pnt.y + 4,
									0xffff00,
									m_strText ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 29,
									m_Pnt.y + 22,
									0xffff00,
									g_objGameDataSet.GetStr ( 10000 ) ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 29,
									m_Pnt.y + 40,
									0xffff00,
									g_objGameDataSet.GetStr ( 10001 ) ) ;
			}
			break ;
		case TEAMJOIN_CONFIRM:
			if ( m_strText )
			{
			CMyBitmap::ShowString ( m_Pnt.x + m_nLeftLeft,
									m_Pnt.y + 4,
									0xffff00,
									m_strText ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 20,
									m_Pnt.y + 22,
									0xffff00,
									g_objGameDataSet.GetStr ( 10002 ) ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 29,
									m_Pnt.y + 40,
									0xffff00,
									g_objGameDataSet.GetStr ( 10001 ) ) ;
			}
			break ;
		case TEAMINVITE_CONFIRM:
			if ( m_strText )
			{
			CMyBitmap::ShowString ( m_Pnt.x + m_nLeftLeft,
									m_Pnt.y + 4,
									0xffff00,
									m_strText ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 20,
									m_Pnt.y + 22,
									0xffff00,
									g_objGameDataSet.GetStr ( 10003 ) ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 29,
									m_Pnt.y + 40,
									0xffff00,
									g_objGameDataSet.GetStr ( 10001 ) ) ;
			}
			break ;
		case FACTIONJOIN_CONFIRM:
			if ( m_strText )
			{
			CMyBitmap::ShowString ( m_Pnt.x + m_nLeftLeft,
									m_Pnt.y + 4,
									0xffff00,
									m_strText ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 5,
									m_Pnt.y + 22,
									0xffff00,
									g_objGameDataSet.GetStr ( 10004 ) ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 29,
									m_Pnt.y + 40,
									0xffff00,
									g_objGameDataSet.GetStr ( 10001 ) ) ;
			}
			break ;
		case FACTIONINVITE_CONFIRM:
			if ( m_strText )
			{
			CMyBitmap::ShowString ( m_Pnt.x + m_nLeftLeft,
									m_Pnt.y + 4,
									0xffff00,
									m_strText ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 5,
									m_Pnt.y + 22,
									0xffff00,
									g_objGameDataSet.GetStr ( 10005 ) ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 29,
									m_Pnt.y + 40,
									0xffff00,
									g_objGameDataSet.GetStr ( 10001) ) ;
			}
			break ;
		case MONEYDROP_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 8,
									m_Pnt.y + 4,
									0xffff00,
									g_objGameDataSet.GetStr ( 10006 ) ) ;
			m_ConfirmEdtData.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		case FRIENDDEL_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 12,
									m_Pnt.y + 22,
									0xffff00,
									g_objGameDataSet.GetStr ( 10007 ) ) ;
			break ;
		case TALKDEL_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 12,
									m_Pnt.y + 22,
									0xffff00,
									g_objGameDataSet.GetStr ( 10008 ) ) ;
			break ;
		case FACTIONOUT_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 12,
									m_Pnt.y + 22,
									0xffff00,
									g_objGameDataSet.GetStr ( 10009 ) ) ;
			break ;
		case FACTIONSUB_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 8,
									m_Pnt.y + 4,
									0xffff00,
									g_objGameDataSet.GetStr ( 10010 ) ) ;
			m_ConfirmEdtData.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		case MPCBOOTHADD_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 8,
									m_Pnt.y + 4,
									0xffff00,
									g_objGameDataSet.GetStr ( 10353 ) ) ;
			m_ConfirmEdtData.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		case MPCBOOTHCHG_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 8,
									m_Pnt.y + 4,
									0xffff00,
									g_objGameDataSet.GetStr ( 10353 ) ) ;
			m_ConfirmEdtData.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		case FACTIONDEL_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 36,
									m_Pnt.y + 4,
									0xffff00,
									g_objGameDataSet.GetStr ( 10360 ) ) ;
			CMyBitmap::ShowString ( m_Pnt.x + m_nLeftLeft,
									m_Pnt.y + 22,
									0xffff00,
									m_strText ) ;
			break ;
		case BOOTHOPEN_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 12,
									m_Pnt.y + 22,
									0xffff00,
									g_objGameDataSet.GetStr ( 10364 ) ) ;
			break ;
		case MPCCOURT_CONFIRM:
			if ( m_strText )
			{
			CMyBitmap::ShowString ( m_Pnt.x + m_nLeftLeft,
									m_Pnt.y + 4,
									0xffff00,
									m_strText ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 29,
									m_Pnt.y + 22,
									0xffff00,
									g_objGameDataSet.GetStr ( 10365 ) ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 29,
									m_Pnt.y + 40,
									0xffff00,
									g_objGameDataSet.GetStr ( 10001) ) ;
			}
			break ;
		case IMPTITEM_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 12,
									m_Pnt.y + 22,
									0xffff00,
									g_objGameDataSet.GetStr ( 10371 ) ) ;
			break ;
		case DROPITEM_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 12,
									m_Pnt.y + 22,
									0xffff00,
									g_objGameDataSet.GetStr ( 10372 ) ) ;
			break ;
		case TACKOFF_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 16,
									m_Pnt.y + 10,
									0xffff00,
									g_objGameDataSet.GetStr ( 10381 ) ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 12,
									m_Pnt.y + 32,
									0xffff00,
									g_objGameDataSet.GetStr ( 10380 ) ) ;
			break ;
		case JOINDICE_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 12,
									m_Pnt.y + 22,
									0xffff00,
									g_objGameDataSet.GetStr ( 10394 ) ) ;
			break ;
		case OUTDICE_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 12,
									m_Pnt.y + 22,
									0xffff00,
									g_objGameDataSet.GetStr ( 10395 ) ) ;
			break ;
		case ENEMYDEL_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 12,
									m_Pnt.y + 22,
									0xffff00,
									g_objGameDataSet.GetStr ( 10400 ) ) ;
			break ;
		case RESOURCE_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 10,
									m_Pnt.y + 10,
									0xffff00,
									g_objGameDataSet.GetStr ( 10405 ) ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 28,
									m_Pnt.y + 32,
									0xffff00,
									g_objGameDataSet.GetStr ( 10406 ) ) ;
			break ;
		case EXIT_CONFIRM:
			if ( m_TargetID == 0 )
				CMyBitmap::ShowString ( m_Pnt.x + 29,
										m_Pnt.y + 22,
										0xffff00,
										g_objGameDataSet.GetStr ( 10410 ) ) ;
			else if ( m_TargetID == 1 )
				CMyBitmap::ShowString ( m_Pnt.x + 12,
										m_Pnt.y + 22,
										0xffff00,
										g_objGameDataSet.GetStr ( 10411 ) ) ;
			break ;
		case EMPTYMSG_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 12,
									m_Pnt.y + 22,
									0xffff00,
									g_objGameDataSet.GetStr ( 10415 ) ) ;
			break ;
		case WARNING_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 12,
									m_Pnt.y + 22,
									0xffff00,
									g_objGameDataSet.GetStr ( m_TargetID ) ) ;
			break ;
		case ROLECREATE_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 12,
									m_Pnt.y + 22,
									0xffff00,
									g_objGameDataSet.GetStr ( 10021 ) ) ;
			break ;
		case ACTION_CONFIRM:
			CDlgConfirm::ShowTextLines ( m_Pnt.x - 92 ) ;
			break ;
		case FRIENDADD_CONFIRM:
		case FRIENDADDSUC_CONFIRM:
			CDlgConfirm::ShowTextLines ( m_Pnt.x - 120 ) ;
			break ;
		case SPLITITEM_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 12,
									m_Pnt.y + 4,
									0xffff00,
									g_objGameDataSet.GetStr ( 10027 ) ) ;
			m_ConfirmEdtData.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		case CLOSECHANNEL_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 12,
									m_Pnt.y + 22,
									0xffff00,
									g_objGameDataSet.GetStr ( 10557 ) ) ;
			break ;
		case SYNALLY_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 12,
									m_Pnt.y + 10,
									0xffff00,
									m_strText ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 12,
									m_Pnt.y + 32,
									0xffff00,
									g_objGameDataSet.GetStr ( 10588 ) ) ;
			break ;
		case SYNANTAGONIZE_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 12,
									m_Pnt.y + 14,
									0xffff00,
									g_objGameDataSet.GetStr ( 10589 ) ) ;
			m_ConfirmEdtName.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		case SYNAPPOINTSUB_CONFIRM:
			sprintf ( strText, "%s%s", g_objGameDataSet.GetStr ( 10576 ), m_strText ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 10,
									m_Pnt.y + 10,
									0xffff00,
									strText ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 28,
									m_Pnt.y + 32,
									0xffff00,
									g_objGameDataSet.GetStr ( 10577 ) ) ;
			break ;
		case SYNAPPOINTLORD_CONFIRM:
			sprintf ( strText, "%s%s", g_objGameDataSet.GetStr ( 10576 ), m_strText ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 10,
									m_Pnt.y + 10,
									0xffff00,
									strText ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 28,
									m_Pnt.y + 32,
									0xffff00,
									g_objGameDataSet.GetStr ( 10578 ) ) ;
			break ;
		case SYNDEMISE_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 10,
									m_Pnt.y + 10,
									0xffff00,
									g_objGameDataSet.GetStr ( 10581 ) ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 28,
									m_Pnt.y + 32,
									0xffff00,
									m_strText ) ;
			break ;
		case SYNUNAPPOINT_CONFIRM:
			sprintf ( strText, "%s%s", g_objGameDataSet.GetStr ( 10579 ), m_strText ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 10,
									m_Pnt.y + 10,
									0xffff00,
									strText ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 28,
									m_Pnt.y + 32,
									0xffff00,
									g_objGameDataSet.GetStr ( 10580 ) ) ;
			break ;
		case SYNCREATESUB_CONFIRM:
			sprintf ( strText, "%s%s", m_strText, g_objGameDataSet.GetStr ( 10582 ) ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 10,
									m_Pnt.y + 10,
									0xffff00,
									strText ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 28,
									m_Pnt.y + 54,
									0xffff00,
									g_objGameDataSet.GetStr ( 10586 ) ) ;
			m_ConfirmEdtName.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		case SYNDISBANDSUB_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 10,
									m_Pnt.y + 10,
									0xffff00,
									g_objGameDataSet.GetStr ( 10583 ) ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 28,
									m_Pnt.y + 32,
									0xffff00,
									m_strText ) ;
			break ;
		case SYNDISBAND_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 22,
									m_Pnt.y + 22,
									0xffff00,
									g_objGameDataSet.GetStr ( 10584 ) ) ;
			break ;
		case ROLEDELWARN_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x - 20,
									m_Pnt.y + 20,
									0xff3535,
									g_objGameDataSet.GetStr ( 10042 ) ) ;
			CMyBitmap::ShowString ( m_Pnt.x - 108,
									m_Pnt.y + 40,
									0xff3535,
									g_objGameDataSet.GetStr ( 10058 ) ) ;
			break ;
		case ROLEDEL_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 4,
									m_Pnt.y + 32,
									0xff3535,
									g_objGameDataSet.GetStr ( 10043 ) ) ;
			break ;
		case STUDENTAPPLY_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 10,
									m_Pnt.y + 10,
									0xffff00,
									m_strText ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 10,
									m_Pnt.y + 10,
									0xffff00,
									g_objGameDataSet.GetStr ( 10661 ) ) ;
			break ;
		default:
			break ;
		}
	}
}

BOOL CDlgConfirm::SetConfirmDlg(UINT uType, const char *strName, OBJID TargetID)
{
	m_ConfirmEdtData.EnableWindow ( false ) ;
	m_ConfirmEdtName.EnableWindow ( false ) ;
	m_ConfirmEdtName.SetWindowText ( "" ) ;
	m_uType = uType ;
	m_TargetID = TargetID ;
	if ( strName != NULL && strlen ( strName ) != 0 )
		strcpy ( m_strText, strName ) ;

	switch ( uType )
	{
	case TRADE_CONFIRM:
	case TEAMJOIN_CONFIRM:
	case TEAMINVITE_CONFIRM:
	case FACTIONJOIN_CONFIRM:
	case FACTIONDEL_CONFIRM:
	case MPCCOURT_CONFIRM:
		{
			if ( strName )
			{
				int len = strlen ( m_strText ) ;
				m_nLeftLeft = ( int )( ( _DLG_WIDTH - ( float )len * 7.0f ) * 0.5f ) ;
			}
		}
		break ;
	case FACTIONINVITE_CONFIRM:
		{
			if ( strName )
			{
				strcpy ( m_strText, g_objGameDataSet.GetStr ( 10011 ) ) ;
				strcat ( m_strText, strName ) ;
				int len = strlen ( m_strText ) ;
				m_nLeftLeft = ( int )( ( _DLG_WIDTH - ( float )len * 7.0f ) * 0.5f ) ;
			}
		}
		break ;
	case MONEYDROP_CONFIRM:
	case FACTIONSUB_CONFIRM:
	case MPCBOOTHADD_CONFIRM:
	case MPCBOOTHCHG_CONFIRM:
	case SPLITITEM_CONFIRM:
		{
			CRect rect ;
			m_nSkip = 0 ;
			m_ConfirmEdtData.EnableWindow ( true ) ;
			CDlgConfirm::GetWindowRect ( rect ) ;
			m_ConfirmEdtData.Init ( rect.left, rect.top, "Edit150" ) ;
			m_ConfirmEdtData.SetFocus () ;
		}
		break ;
	case SYNANTAGONIZE_CONFIRM:
	case SYNCREATESUB_CONFIRM:
		{
			CRect rect ;
			m_ConfirmEdtName.EnableWindow ( true ) ;
			CDlgConfirm::GetWindowRect ( rect ) ;
			m_ConfirmEdtName.Init ( rect.left, rect.top, "Edit150" ) ;
			m_ConfirmEdtName.SetFocus () ;
		}
		break ;
	case ACTION_CONFIRM:
	case FRIENDADD_CONFIRM:
	case FRIENDADDSUC_CONFIRM:
		if ( strName )
		{
			strcpy ( m_strText, strName ) ;
			m_nLine = ConfirmSplitLines ( m_strText, m_nLine, m_bLine ) ;
		}
		break ;
	default:
		break ;
	}
	CDlgConfirm::EnableWindow ( true ) ;
	return true ;
}

void CDlgConfirm::OnChangeConfirmEdtData()
{
	char strTemp[12] ;
	m_ConfirmEdtData.GetWindowText ( strTemp, 12 ) ;
	if ( !strcmp ( strTemp, "0" ) )
	{
		m_ConfirmEdtData.SetWindowText ( NULL ) ;
		return ;
	}
	m_nSkip++ ;
	if ( m_nSkip % 2 == 0 )
		return ;
	int nLength = m_ConfirmEdtData.GetWindowTextLength () ;
	if ( nLength >= 3 )
	{
		char* pstrTemp = strchr ( strTemp, ',' ) ;
		if ( pstrTemp != NULL )
		{
			char strText[12] ;
			char strNum[12] ;
			strncpy ( strText, strTemp, pstrTemp - strTemp ) ;
			strText[pstrTemp - strTemp] = 0 ;
			strcat ( strText, pstrTemp + 1 ) ;
			pstrTemp = strchr ( strText, ',' ) ;
			if ( pstrTemp != NULL )
			{
				strncpy ( strTemp, strText, pstrTemp - strText ) ;
				strTemp[pstrTemp - strText] = 0 ;
				strcat ( strTemp, pstrTemp + 1 ) ;
				strcpy ( strNum, strTemp ) ;
			}
			else
				strcpy ( strNum, strText ) ;
			if ( strNum != NULL )
			{
				m_nEdtNum = ShinkouAtoi ( strNum ) ;
				int nlen = strlen ( strNum ) ;
				CString cstrText = strNum;
				if ( nlen > 3 && nlen < 7 )
					cstrText.Insert ( nlen - 3, ',' ) ;
				else if ( nlen >= 7 )
				{
					cstrText.Insert ( nlen - 6, ',' ) ;
					cstrText.Insert ( nlen - 2, ',' ) ;
				}
				m_ConfirmEdtData.SetWindowText ( cstrText ) ;
				m_ConfirmEdtData.SetSel ( 12, 12 ) ;
			}
		}
		else if ( strlen ( strTemp ) == 4 )
		{
			m_nEdtNum = ShinkouAtoi ( strTemp ) ;
			CString cstrText = strTemp;
			cstrText.Insert ( 1, ',' ) ;
			m_ConfirmEdtData.SetWindowText ( cstrText ) ;
			m_ConfirmEdtData.SetSel ( 5, 5 ) ;
		}
		else
		{
			m_nEdtNum = ShinkouAtoi ( strTemp ) ;
			m_nSkip++ ;
		}
	}
	else
	{
		m_nSkip = 0 ;
		m_nEdtNum = ShinkouAtoi ( strTemp ) ;
	}
}
