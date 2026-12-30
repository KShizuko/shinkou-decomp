#include "stdafx.h"
#include "myshell.h"
#include "DlgLog.h"

#include "GameMsg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgLog::CDlgLog(CWnd* pParent )
	: CDialog(CDlgLog::IDD, pParent)
{
	m_EdtHbr = CreateSolidBrush ( RGB ( 52, 37, 14 ) ) ;
	m_bFirst = true ;
	m_nLastLine = 0 ;
	m_nLogChannel = 0 ;
}


void CDlgLog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LOG_LOGTEAM, m_LogTeam);
	DDX_Control(pDX, IDC_LOG_LOGS, m_LogS);
	DDX_Control(pDX, IDC_LOG_LOGG, m_LogG);
	DDX_Control(pDX, IDC_LOG_LOGFRD, m_LogFrd);
	DDX_Control(pDX, IDC_LOG_LOGFAC, m_LogFac);
	DDX_Control(pDX, IDC_LOG_LOGALL, m_LogAll);
	DDX_Control(pDX, IDC_LOG_CLOSE, m_LogClose);
	DDX_Control(pDX, IDC_LOG_DELALL, m_LogDelAll);
	DDX_Control(pDX, IDC_LOG_DEL, m_LogDel);
	DDX_Control(pDX, IDC_LOG_RECORD, m_LogRecord);
	DDX_Control(pDX, IDC_LOG_DATA, m_LogData);
	DDX_Control(pDX, IDC_LOG_FILE, m_LogFile);
}


BEGIN_MESSAGE_MAP(CDlgLog, CDialog)
	ON_WM_DESTROY()
	ON_CBN_SELCHANGE(IDC_LOG_FILE, OnSelchangeLogFile)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_LOG_DEL, OnLogDel)
	ON_BN_CLICKED(IDC_LOG_DELALL, OnLogDelall)
	ON_BN_CLICKED(IDC_LOG_RECORD, OnLogRecord)
	ON_BN_CLICKED(IDC_LOG_CLOSE, OnLogClose)
	ON_BN_CLICKED(IDC_LOG_LOGG, OnLogLogg)
	ON_BN_CLICKED(IDC_LOG_LOGS, OnLogLogs)
	ON_BN_CLICKED(IDC_LOG_LOGFAC, OnLogLogfac)
	ON_BN_CLICKED(IDC_LOG_LOGFRD, OnLogLogfrd)
	ON_BN_CLICKED(IDC_LOG_LOGTEAM, OnLogLogteam)
	ON_BN_CLICKED(IDC_LOG_LOGALL, OnLogLogall)
END_MESSAGE_MAP()

BOOL CDlgLog::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	GetDlgItem( IDC_LOG_LOGALL )->GetWindowRect ( rect ) ;	return TRUE;
}

void CDlgLog::OnDestroy()
{
	CDialog::OnDestroy();

	if (m_Hbr)
		DeleteObject( m_Hbr ) ;
	if ( m_EdtHbr )
		DeleteObject ( m_EdtHbr ) ;
}

void CDlgLog::SetLog(BYTE btType)
{
}
void CDlgLog::OnSelchangeLogFile()
{
}
HBRUSH CDlgLog::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if ( nCtlColor == CTLCOLOR_DLG )
		return m_Hbr ;
	else if ( nCtlColor == CTLCOLOR_EDIT || nCtlColor == CTLCOLOR_MSGBOX )
	{
		pDC->SetBkColor ( RGB ( 52, 37, 14 ) ) ;
		pDC->SetTextColor ( RGB ( 214, 213, 211 ) ) ;
		return m_EdtHbr ;
	}

	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	return hbr;
}

void CDlgLog::OnLogDel()
{
}

void CDlgLog::OnLogDelall()
{
}

void CDlgLog::OnLogRecord()
{
}
void CDlgLog::OnLogClose()
{
	CDlgLog::ShowWindow ( SW_HIDE ) ;
}

void CDlgLog::OnLogLogg()
{
	if ( _TXTATR_TALK != m_nLogChannel )
	{
		m_LogData.SetWindowText ( NULL ) ;
		m_nLastLine = 0 ;
	}
	m_nLogChannel = _TXTATR_TALK ;
	CDlgLog::SetLog ( 1 ) ;
}

void CDlgLog::OnLogLogs()
{
	if ( _TXTATR_PRIVATE != m_nLogChannel )
	{
		m_LogData.SetWindowText ( NULL ) ;
		m_nLastLine = 0 ;
	}
	m_nLogChannel = _TXTATR_PRIVATE ;
	CDlgLog::SetLog ( 1 ) ;
}

void CDlgLog::OnLogLogfac()
{
	if ( _TXTATR_SYNDICATE != m_nLogChannel )
	{
		m_LogData.SetWindowText ( NULL ) ;
		m_nLastLine = 0 ;
	}
	m_nLogChannel = _TXTATR_SYNDICATE ;
	CDlgLog::SetLog ( 1 ) ;
}

void CDlgLog::OnLogLogfrd()
{
	if ( _TXTATR_FRIEND != m_nLogChannel )
	{
		m_LogData.SetWindowText ( NULL ) ;
		m_nLastLine = 0 ;
	}
	m_nLogChannel = _TXTATR_FRIEND ;
	CDlgLog::SetLog ( 1 ) ;
}

void CDlgLog::OnLogLogteam()
{
	if ( _TXTATR_TEAM != m_nLogChannel )
	{
		m_LogData.SetWindowText ( NULL ) ;
		m_nLastLine = 0 ;
	}
	m_nLogChannel = _TXTATR_TEAM ;
	CDlgLog::SetLog ( 1 ) ;
}

void CDlgLog::OnLogLogall()
{
	if ( 0 != m_nLogChannel )
	{
		m_LogData.SetWindowText ( NULL ) ;
		m_nLastLine = 0 ;
	}
	m_nLogChannel = 0 ;
	CDlgLog::SetLog ( 1 ) ;
}

void CDlgLog::ResetBk(int nMode)
{
	char strName[32] ;
	char strMain[8] ;
	if ( nMode == 0 )
		strcpy ( strMain, "Main" ) ;
	else
		sprintf ( strMain, "Main%d", nMode ) ;
	sprintf ( strName, "Data/%s/LogBk.bmp", strMain ) ;
	HBITMAP hBmp ;
	hBmp =  (HBITMAP )::LoadImage ( AfxGetInstanceHandle(),
									strName,
									IMAGE_BITMAP,
									0,
									0,
									LR_LOADFROMFILE ) ;
	m_Hbr = CreatePatternBrush ( hBmp ) ;

	sprintf ( strName, "Data/%s/LogDel.bmp", strMain ) ;
	hBmp = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(),
								  strName,
								  IMAGE_BITMAP,
								  0,
							      0,
								  LR_LOADFROMFILE ) ;
	m_LogDel.SetBitmap ( hBmp ) ;

	sprintf ( strName, "Data/%s/LogDelAll.bmp", strMain ) ;
	hBmp = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(),
								  strName,
								  IMAGE_BITMAP,
								  0,
							      0,
								  LR_LOADFROMFILE ) ;
	m_LogDelAll.SetBitmap ( hBmp ) ;

	sprintf ( strName, "Data/%s/LogAll.bmp", strMain ) ;
	hBmp = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(),
								  strName,
								  IMAGE_BITMAP,
								  0,
							      0,
								  LR_LOADFROMFILE ) ;
	m_LogAll.SetBitmap ( hBmp ) ;

	sprintf ( strName, "Data/%s/LogFac.bmp", strMain ) ;
	hBmp = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(),
								  strName,
								  IMAGE_BITMAP,
								  0,
							      0,
								  LR_LOADFROMFILE ) ;
	m_LogFac.SetBitmap ( hBmp ) ;

	sprintf ( strName, "Data/%s/LogFrd.bmp", strMain ) ;
	hBmp = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(),
								  strName,
								  IMAGE_BITMAP,
								  0,
							      0,
								  LR_LOADFROMFILE ) ;
	m_LogFrd.SetBitmap ( hBmp ) ;

	sprintf ( strName, "Data/%s/LogG.bmp", strMain ) ;
	hBmp = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(),
								  strName,
								  IMAGE_BITMAP,
								  0,
							      0,
								  LR_LOADFROMFILE ) ;
	m_LogG.SetBitmap ( hBmp ) ;

	sprintf ( strName, "Data/%s/LogS.bmp", strMain ) ;
	hBmp = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(),
								  strName,
								  IMAGE_BITMAP,
								  0,
							      0,
								  LR_LOADFROMFILE ) ;
	m_LogS.SetBitmap ( hBmp ) ;

	sprintf ( strName, "Data/%s/LogTeam.bmp", strMain ) ;
	hBmp = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(),
								  strName,
								  IMAGE_BITMAP,
								  0,
							      0,
								  LR_LOADFROMFILE ) ;
	m_LogTeam.SetBitmap ( hBmp ) ;

	sprintf ( strName, "Data/%s/Close.bmp", strMain ) ;
	hBmp = (HBITMAP)::LoadImage ( AfxGetInstanceHandle(),
								  strName,
								  IMAGE_BITMAP,
								  0,
							      0,
								  LR_LOADFROMFILE ) ;
	m_LogClose.SetBitmap ( hBmp ) ;

	CDlgLog::RedrawWindow () ;
}
