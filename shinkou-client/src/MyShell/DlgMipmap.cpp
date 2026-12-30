#include "stdafx.h"
#include "myshell.h"
#include "DlgMipmap.h"

#include "3DGameMap.h"
#include "Hero.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgMipmap::CDlgMipmap(CWnd* pParent )
	: CDialog(CDlgMipmap::IDD, pParent)
{
	m_bShow = false ;
	m_bMapHide = false ;
	m_Pnt = CPoint ( 0, 0 ) ;
	m_MapID = ID_NONE ;
	m_btMipmapMode = 2 ;
}


void CDlgMipmap::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STA_NAME, m_StaName);
	DDX_Control(pDX, IDC_BTN_ZOOMOUT, m_BtnZoomOut);
	DDX_Control(pDX, IDC_BTN_ZOOMIN, m_BtnZoomIn);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgMipmap, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
	ON_BN_CLICKED(IDC_BTN_ZOOMIN, OnBtnZoomIn)
	ON_BN_CLICKED(IDC_BTN_ZOOMOUT, OnBtnZoomOut)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
END_MESSAGE_MAP()

LRESULT CDlgMipmap::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		m_bShow = wParam ;
		if (wParam)
			DXPlaySound ( "Sound/open.wav" ) ;
		else
			DXPlaySound ( "Sound/close.wav" ) ;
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

	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgMipmap::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush ;
}

BOOL CDlgMipmap::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgMipmap::GetWindowRect ( rect ) ;

	m_BtnClose.Init ( rect.left, rect.top, "Button532" ) ;
	m_BtnZoomOut.Init ( rect.left, rect.top, "Button530" ) ;
	m_BtnZoomIn.Init ( rect.left, rect.top, "Button531" ) ;

	m_StaName.Init ( rect.left, rect.top ) ;

	return TRUE;
}

void CDlgMipmap::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgMipmap::Show()
{
	if ( m_bShow )
	{
		CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
														  "Dialog53",
														  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->Show( 0, m_Pnt.x, m_Pnt.y ) ;
		else
			return ;

		char szPos[256] = "";
		CMyPos posHero;
		g_objHero.GetPos(posHero);
		sprintf( szPos, "%04d     %04d", posHero.x, posHero.y );
		CMyBitmap::ShowString( m_Pnt.x + 7,
							   m_Pnt.y + 20,
							   _COLOR_YELLOW,
							   szPos );

		m_BtnClose.Show( m_Pnt.x, m_Pnt.y ) ;

		if ( m_MapID != g_objGameMap.GetIDDoc() )
		{
			m_StaName.SetWindowText( g_objGameMap.GetMapName() ) ;
			m_MapID = g_objGameMap.GetIDDoc() ;
		}
		m_StaName.Show( m_Pnt.x, m_Pnt.y ) ;

		if ( m_btMipmapMode != 2 )
			m_BtnZoomOut.Show( m_Pnt.x, m_Pnt.y ) ;
		if ( m_btMipmapMode != 0 )
			m_BtnZoomIn.Show( m_Pnt.x, m_Pnt.y ) ;

		if ( !m_bMapHide )
		{
			ShowAni->Show( 1, m_Pnt.x, m_Pnt.y + 33 ) ;
			m_BtnClose.Show( m_Pnt.x, m_Pnt.y ) ;

			CMyPos pos ;
			pos.x = m_Pnt.x + 2 ;
			pos.y = m_Pnt.y + 34 ;
			g_objGameMap.m_objRadar.Show( pos, g_objGameMap.GetIDDoc(), m_btMipmapMode ) ;
		}
	}
}

void CDlgMipmap::OnBtnClose()
{
	DXPlaySound ( "Sound/delete.wav" ) ;
	m_bMapHide = !m_bMapHide ;
}

void CDlgMipmap::OnBtnZoomIn()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	if ( m_btMipmapMode > 0 && !m_bMapHide )
		m_btMipmapMode-- ;
}

void CDlgMipmap::OnBtnZoomOut()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	if ( m_btMipmapMode < 2 && !m_bMapHide )
		m_btMipmapMode++ ;
}

void CDlgMipmap::OnLButtonDown(UINT nFlags, CPoint point)
{
	if ( m_bMapHide )
	{
		LPARAM lParam ;
		lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
		CDlgMipmap::GetParent()->PostMessage( WM_LBUTTONDOWN, nFlags, lParam ) ;
	}

	CDialog::OnLButtonDown(nFlags, point);
}

void CDlgMipmap::OnLButtonUp(UINT nFlags, CPoint point)
{
	if ( m_bMapHide )
	{
		LPARAM lParam ;
		lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
		CDlgMipmap::GetParent()->PostMessage( WM_LBUTTONUP, nFlags, lParam ) ;
	}

	CDialog::OnLButtonUp(nFlags, point);
}

void CDlgMipmap::OnRButtonDown(UINT nFlags, CPoint point)
{
	if ( m_bMapHide )
	{
		LPARAM lParam ;
		lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
		CDlgMipmap::GetParent()->PostMessage( WM_RBUTTONDOWN, nFlags, lParam ) ;
	}

	CDialog::OnRButtonDown(nFlags, point);
}

void CDlgMipmap::OnRButtonUp(UINT nFlags, CPoint point)
{
	if ( m_bMapHide )
	{
		LPARAM lParam ;
		lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
		CDlgMipmap::GetParent()->PostMessage( WM_RBUTTONUP, nFlags, lParam ) ;
	}

	CDialog::OnRButtonUp(nFlags, point);
}
