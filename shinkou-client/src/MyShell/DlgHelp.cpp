#include "stdafx.h"
#include "myshell.h"
#include "DlgHelp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgHelp::CDlgHelp(CWnd* pParent )
	: CDialog(CDlgHelp::IDD, pParent)
{
	m_Pnt = CPoint ( 0, 0 ) ;
}


void CDlgHelp::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_HELP_LST_TOPIC, m_LstTopic);
	DDX_Control(pDX, IDC_HELP_LST_TEXT, m_LstText);
}


BEGIN_MESSAGE_MAP(CDlgHelp, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
	ON_WM_MOVE()
END_MESSAGE_MAP()

LRESULT CDlgHelp::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 )
		{
			return true ;
		}
	}
	else if ( message == CB_GETITEMDATA )
	{
		CDlgHelp::SetHelpText ( lParam ) ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgHelp::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgHelp::GetWindowRect ( rect ) ;

	m_LstTopic.Init ( rect.left, rect.top, NULL, 1 ) ;
	m_LstTopic.SetFontColor ( 0xffffff ) ;
	m_LstTopic.SetParentCob ( this ) ;
	m_LstText.Init ( rect.left, rect.top, NULL, 1 ) ;
	m_LstText.SetFontColor ( 0xffffff ) ;
	m_LstText.EnableWindow ( false ) ;

	for ( int i = 0; i < 6; i++ )
		m_LstTopic.AddString ( g_objGameDataSet.GetStr ( 11000 + i ) ) ;

	return TRUE;
}

HBRUSH CDlgHelp::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush;
}

void CDlgHelp::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgHelp::Show(int x, int y)
{
	m_LstTopic.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	m_LstText.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
}

void CDlgHelp::SetHelpText(int nIndex)
{
	char strLine[64] ;
	char strText[3072] ;

	m_LstText.ResetContent () ;
	strcpy ( strText, g_objGameDataSet.GetStr ( 11100 + nIndex ) ) ;

	char* pStart = strText ;
	char* pMark = strchr ( pStart, '~' ) ;
	while ( pMark != NULL )
	{
		int nLen = strlen ( pMark ) ;
		if ( nLen > 36 )
			nLen = 36 ;
		strncpy ( strLine, pMark + 1, nLen ) ;
		strLine[nLen] = 0 ;
		m_LstText.AddString ( strLine ) ;
		pStart += 37 ;
		pMark = strchr ( pStart, '~' ) ;
	}
}
