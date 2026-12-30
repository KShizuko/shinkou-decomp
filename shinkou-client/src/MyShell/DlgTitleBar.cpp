#include "stdafx.h"
#include "myshell.h"
#include "DlgTitleBar.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgTitleBar::CDlgTitleBar(CWnd* pParent )
	: CDialog(CDlgTitleBar::IDD, pParent)
{
	m_bLBtnDown = false ;
	m_pParentWnd = NULL ;
}


void CDlgTitleBar::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TITLEBAR_BTN_MIN, m_BtnMin);
}


BEGIN_MESSAGE_MAP(CDlgTitleBar, CDialog)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_SETCURSOR()
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_TITLEBAR_BTN_MIN, OnBtnMin)
END_MESSAGE_MAP()

BOOL CDlgTitleBar::OnInitDialog()
{
	CDialog::OnInitDialog();

	return TRUE;
}

void CDlgTitleBar::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bLBtnDown = true ;
	GetCursorPos ( &m_InitDlgPnt ) ;
	CDlgTitleBar::GetWindowRect ( m_InitDlgRect ) ;
	if ( m_pParentWnd )
	{
		m_pParentWnd->PostMessage( WM_MY_MESSAGE, ON_OWNER_MOVE ) ;
	}
	CDialog::OnLButtonDown(nFlags, point);
}

void CDlgTitleBar::OnLButtonUp(UINT nFlags, CPoint point)
{
	m_bLBtnDown = false ;
	if ( m_pParentWnd )
	{
		m_pParentWnd->PostMessage( WM_MY_MESSAGE, ON_OWNER_STOP ) ;
	}
	CDialog::OnLButtonUp(nFlags, point);
}

void CDlgTitleBar::OnMouseMove(UINT nFlags, CPoint point)
{
	if ( m_bLBtnDown )
	{

	}
	CDialog::OnMouseMove(nFlags, point);
}

BOOL CDlgTitleBar::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
	::SetCursor ( AfxGetApp()->LoadCursor(IDC_CURSOR_POINT) ) ;
	return true ;
}

LRESULT CDlgTitleBar::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 )
			return true ;
	}
	else if ( message == 43 )
		return true ;

	return CDialog::WindowProc(message, wParam, lParam);
}

CPoint CDlgTitleBar::GetOffset()
{
	GetCursorPos ( &m_MouseMovePnt ) ;
	CDlgTitleBar::MoveWindow ( m_InitDlgRect.left + ( m_MouseMovePnt.x - m_InitDlgPnt.x ),
							   m_InitDlgRect.top + ( m_MouseMovePnt.y - m_InitDlgPnt.y ),
							   m_InitDlgRect.Width (),
							   m_InitDlgRect.Height () ) ;
	return CPoint ( m_MouseMovePnt.x - m_InitDlgPnt.x, m_MouseMovePnt.y - m_InitDlgPnt.y ) ;
}


HBRUSH CDlgTitleBar::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return m_Hbr ;
}

void CDlgTitleBar::OnBtnMin()
{
	if ( m_pParentWnd )
	{
		m_pParentWnd->PostMessage( WM_MY_MESSAGE, ON_MIN ) ;
	}
}

void CDlgTitleBar::OnDestroy()
{
	CDialog::OnDestroy();
	DeleteObject( m_Hbr ) ;
}

void CDlgTitleBar::ResetBk(int nMode)
{
	char strTemp[32] ;
	if ( nMode == 0 )
		strcpy ( strTemp, "Data/Main/TitleBarBk.bmp" ) ;
	else
		sprintf ( strTemp, "Data/Main%d/TitleBarBk.bmp", nMode ) ;

	HBITMAP hBmp ;
	hBmp =  (HBITMAP )::LoadImage ( AfxGetInstanceHandle(),
									strTemp,
									IMAGE_BITMAP,
									0,
									0,
									LR_LOADFROMFILE ) ;
	m_Hbr = CreatePatternBrush ( hBmp ) ;
	HBITMAP hBtnBmp = (HBITMAP )::LoadImage ( AfxGetInstanceHandle(),
											  "Data/Main/MinisizeBtn.bmp",
											  IMAGE_BITMAP,
											  0,
											  0,
											  LR_LOADFROMFILE ) ;
	m_BtnMin.SendMessage ( BM_SETIMAGE, IMAGE_BITMAP, (LPARAM)hBtnBmp ) ;
	CDlgTitleBar::RedrawWindow () ;
}
