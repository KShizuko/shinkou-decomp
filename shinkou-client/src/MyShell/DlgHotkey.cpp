#include "stdafx.h"
#include "myshell.h"
#include "DlgHotkey.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

int	g_nHotkeyValue[HOTKEY_PARENT_AMOUNT * HOTKEY_CHILD_AMOUNT] ;

CDlgHotkey::CDlgHotkey(CWnd* pParent )
	: CDialog(CDlgHotkey::IDD, pParent)
{
	m_Pnt = CPoint ( 0, 0 ) ;
	m_wVirtualKey = 0 ;
	m_wModifiers = 0 ;
	m_szHotKey[0] = 0 ;
	m_szKeyDefault[0] = 'I' ;
	m_szKeyDefault[1] = 'C' ;
	m_szKeyDefault[2] = 'A' ;
	m_szKeyDefault[3] = 'K' ;
	m_szKeyDefault[4] = 'F' ;
	m_szKeyDefault[5] = 'O' ;
	m_szKeyDefault[6] = 'S' ;
	m_szKeyDefault[7] = 'X' ;
}


void CDlgHotkey::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_HOTKEY, m_HotKey);
	DDX_Control(pDX, IDC_HOTKEY_LST_PARENT, m_LstParent);
	DDX_Control(pDX, IDC_HOTKEY_LST_CHILD, m_LstChild);
	DDX_Control(pDX, IDC_HOTKEY_BTN_REVERT, m_BtnRevert);
	DDX_Control(pDX, IDC_HOTKEY_BTN_CHANGE, m_BtnChange);
}


BEGIN_MESSAGE_MAP(CDlgHotkey, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_HOTKEY_BTN_CHANGE, OnHotkeyBtnChange)
	ON_BN_CLICKED(IDC_HOTKEY_BTN_SET, OnHotkeyBtnSet)
	ON_BN_CLICKED(IDC_HOTKEY_BTN_REVERT, OnHotkeyBtnRevert)
END_MESSAGE_MAP()

LRESULT CDlgHotkey::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
		{
			CDlgHotkey::OnHotkeyBtnSet () ;
			CDlgHotkey::SetChildList ( 0 ) ;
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
			return true ;
		}
	}
	else if ( message == CB_GETITEMDATA )
	{
		if ( GetFocus ()->m_hWnd == m_LstParent.m_hWnd )
		{
			if ( lParam == 0 )
			{
				m_BtnChange.EnableWindow ( true ) ;
				m_BtnRevert.EnableWindow ( true ) ;
			}
			else
			{
				m_BtnChange.EnableWindow ( false ) ;
				m_BtnRevert.EnableWindow ( false ) ;
			}
			CDlgHotkey::SetChildList ( lParam ) ;
		}
		else
		{
			int nParent = m_LstParent.GetCurSel () ;
			if ( nParent == -1 )
				nParent = 0 ;
			int nValue = g_nHotkeyValue[nParent * HOTKEY_CHILD_AMOUNT + lParam] ;
			strcpy ( m_szHotKey, g_objGameDataSet.GetStr ( 10029 ) ) ;
			if ( nValue != -1 )
			{
				char strHotkey[32] = "" ;
				switch ( nValue / 100 )
				{
				case HOTKEYF_SHIFT:
					strcpy ( strHotkey, "SHIFT + " ) ;
					break ;
				case HOTKEYF_CONTROL:
					strcpy ( strHotkey, "CTRL + " ) ;
					break ;
				case HOTKEYF_ALT:
					strcpy ( strHotkey, "ALT + " ) ;
					break ;
				}
				int nLen = strlen ( strHotkey ) ;
				strHotkey[ nLen ] = nValue % 100 ;
				strHotkey[ nLen + 1 ] = '\0' ;
			}
		}
		CDlgHotkey::OnHotkeyBtnSet () ;
	}

	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgHotkey::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush;
}

BOOL CDlgHotkey::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgHotkey::GetWindowRect ( rect ) ;

	m_LstParent.Init ( rect.left, rect.top, NULL, 1 ) ;
	m_LstParent.SetFontColor ( 0xffffff ) ;
	m_LstParent.SetParentCob ( this ) ;
	m_LstChild.Init ( rect.left, rect.top, NULL, 1 ) ;
	m_LstChild.SetFontColor ( 0xffffff ) ;
	m_LstChild.SetParentCob ( this ) ;
	m_LstParent.AddString ( g_objGameDataSet.GetStr ( 10215 ) ) ;
	m_LstParent.AddString ( g_objGameDataSet.GetStr ( 10216 ) ) ;
	m_LstParent.AddString ( g_objGameDataSet.GetStr ( 10314 ) ) ;

	m_BtnRevert.Init ( rect.left, rect.top, "Button1011" ) ;
	m_BtnChange.Init ( rect.left, rect.top, "Button820" ) ;

	m_HotKey.MoveWindow ( 0, 0, 0, 0, true ) ;

	return TRUE;
}

void CDlgHotkey::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgHotkey::Show(int x, int y)
{
	m_LstParent.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_LstChild.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;

	if ( m_BtnChange.IsWindowEnabled () )
	{
		m_BtnRevert.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_BtnChange.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	}

	WORD wVirtualKey, wModifiers ;
	m_HotKey.GetHotKey ( wVirtualKey, wModifiers ) ;
	if ( wVirtualKey != m_wVirtualKey || wModifiers != m_wModifiers )
	{
		if ( wModifiers == 0 )
			wModifiers = HOTKEYF_CONTROL ;
		m_wModifiers = wModifiers ;
		m_wVirtualKey = wVirtualKey ;
		switch ( wModifiers )
		{
		case HOTKEYF_SHIFT:
			strcpy ( m_szHotKey, "SHIFT + " ) ;
			break ;
		case HOTKEYF_CONTROL:
			strcpy ( m_szHotKey, "CTRL + " ) ;
			break ;
		case HOTKEYF_ALT:
			strcpy ( m_szHotKey, "ALT + " ) ;
			break ;
		}
		if ( wVirtualKey >= '0' && wVirtualKey <= 'Z' )
		{
			int nLen = strlen ( m_szHotKey ) ;
			m_szHotKey[ nLen ] = ( char ) wVirtualKey ;
			m_szHotKey[ nLen + 1 ] = '\0' ;
		}
	}
	CMyBitmap::ShowString ( m_Pnt.x + x + 198,
							m_Pnt.y + y + 230,
							0xffffff,
							m_szHotKey ) ;
}

void CDlgHotkey::OnHotkeyBtnChange()
{
	if ( m_wVirtualKey != 0 && m_wModifiers != 0 )
	{
		int nParent = m_LstParent.GetCurSel () ;
		int nChild = m_LstChild.GetCurSel () ;
		if ( nParent == -1 )
			nParent = 0 ;
		if ( nChild == -1 )
			nChild = 0 ;
		int nValue = m_wVirtualKey + m_wModifiers * 100 ;
		for ( int i = 0; i < 1; i++ )
		{
			for ( int j = 0; j < 8; j++ )
			{
				if ( g_nHotkeyValue[j * HOTKEY_CHILD_AMOUNT + i] == nValue )
				{
					AfxMessageBox ( g_objGameDataSet.GetStr ( 10340 ) ) ;
					return ;
				}
			}
		}
		g_nHotkeyValue[nParent * HOTKEY_CHILD_AMOUNT + nChild] = nValue ;
		CDlgHotkey::SetChildList ( 0 ) ;
	}
}

void CDlgHotkey::OnHotkeyBtnRevert()
{
	for ( int i = 0; i < 8; i++ )
		g_nHotkeyValue[i] = m_szKeyDefault[i] + HOTKEYF_ALT * 100 ;
	strcpy ( m_szHotKey, g_objGameDataSet.GetStr ( 10029 ) ) ;
	CDlgHotkey::SetChildList ( 0 ) ;
}

void CDlgHotkey::OnHotkeyBtnSet()
{
	m_HotKey.SetFocus () ;
	if ( strlen ( m_szHotKey ) == 0 )
		strcpy ( m_szHotKey, g_objGameDataSet.GetStr ( 10029 ) ) ;
}

void CDlgHotkey::SetChildList(int nParent)
{
	::SendMessage ( m_LstChild.m_hWnd, LB_RESETCONTENT, 0, 0 ) ;
	switch ( nParent )
	{
	case 0:
		{
			CString strLine ;
			char strKey[32] = "" ;
			for ( int i = 0; i < 8; i++ )
			{
				strLine = g_objGameDataSet.GetStr ( 10542 + i ) ;
				strLine += "                               " ;
				if ( g_nHotkeyValue[i] == -1 )
					g_nHotkeyValue[i] = m_szKeyDefault[i] + HOTKEYF_ALT * 100 ;
				CDlgHotkey::GetHotkeyText ( g_nHotkeyValue[i], strKey ) ;
				strLine.Insert ( 30, strKey ) ;
				::SendMessage ( m_LstChild.m_hWnd, LB_ADDSTRING, 0, ( LPARAM ) ( LPCTSTR ) strLine ) ;
			}
		}
		break ;
	case 1:
		{
			for ( int i = 0; i < 8; i++ )
				::SendMessage ( m_LstChild.m_hWnd, LB_ADDSTRING, 0, ( LPARAM ) g_objGameDataSet.GetStr ( 10560 + i ) ) ;
		}
		break ;
	case 2:
		{
			for ( int i = 0; i < 6; i++ )
				::SendMessage ( m_LstChild.m_hWnd, LB_ADDSTRING, 0, ( LPARAM ) g_objGameDataSet.GetStr ( 10570 + i ) ) ;
		}
		break ;
	}
}

void CDlgHotkey::GetHotkeyText(int nValue, char* pszText)
{
	if ( nValue == -1 )
	{
		strcpy ( pszText, "无" ) ;
		return ;
	}
	switch ( nValue / 100 )
	{
	case HOTKEYF_SHIFT:
		strcpy ( pszText, "SHIFT + " ) ;
		break ;
	case HOTKEYF_CONTROL:
		strcpy ( pszText, "CTRL + " ) ;
		break ;
	case HOTKEYF_ALT:
		strcpy ( pszText, "ALT + " ) ;
		break ;
	}
	int nLen = strlen ( pszText ) ;
	pszText[ nLen ] = nValue % 100 ;
	pszText[ nLen + 1 ] = '\0' ;
}
