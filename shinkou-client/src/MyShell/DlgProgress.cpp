#include "stdafx.h"
#include "myshell.h"
#include "DlgProgress.h"

#include "Hero.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgProgress::CDlgProgress(CWnd* pParent )
	: CDialog(CDlgProgress::IDD, pParent)
{
	m_bShow = false ;
	m_Pnt = CPoint ( 0, 0 ) ;
	m_btCurMovePrg = 255 ;
	m_dwHeroLev = 0 ;
}


void CDlgProgress::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STA_LEV, m_StaLev);
	DDX_Control(pDX, IDC_PRG_PET_MP, m_PrgPetMp);
	DDX_Control(pDX, IDC_PRG_PET_HP, m_PrgPetHp);
	DDX_Control(pDX, IDC_PRG_PET_EXP, m_PrgPetExp);
	DDX_Control(pDX, IDC_PRG_HERO_MP, m_PrgHeroMp);
	DDX_Control(pDX, IDC_PRG_HERO_HP, m_PrgHeroHp);
	DDX_Control(pDX, IDC_PRG_HERO_HEAVY, m_PrgHeroHeavy);
	DDX_Control(pDX, IDC_PRG_HERO_FORCE, m_PrgHeroForce);
	DDX_Control(pDX, IDC_IMG_HEADS, m_ImgHead);
}


BEGIN_MESSAGE_MAP(CDlgProgress, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(IDC_IMG_HEADS, OnImgHeads)
END_MESSAGE_MAP()

LRESULT CDlgProgress::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		m_bShow = wParam ;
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

HBRUSH CDlgProgress::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush ;
}

BOOL CDlgProgress::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgProgress::GetWindowRect ( rect ) ;

	m_ImgHead.Init ( rect.left, rect.top, NULL, FACE_IMAGE ) ;

	m_StaLev.Init ( rect.left, rect.top ) ;

	m_PrgHeroMp.MoveWindow ( 85, 22, 160, 8 ) ;
	m_PrgHeroMp.Init ( rect.left, rect.top, "Progress580", 0, 100, MY_PROGRESS_HLEFT ) ;
	m_PrgHeroHp.MoveWindow ( 85, 8, 160, 8 ) ;
	m_PrgHeroHp.Init ( rect.left, rect.top, "Progress581", 0, 100, MY_PROGRESS_HLEFT ) ;
	m_PrgHeroHeavy.MoveWindow ( 85, 52, 74, 8 ) ;
	m_PrgHeroHeavy.Init ( rect.left, rect.top, "Progress582", 0, 100, MY_PROGRESS_HLEFT ) ;
	m_PrgHeroForce.MoveWindow ( 85, 38, 74, 8 ) ;
	m_PrgHeroForce.Init ( rect.left, rect.top, "Progress583", 0, 100, MY_PROGRESS_HLEFT ) ;

	CRect SRect;
	m_PrgHeroMp.GetWindowRect(SRect);
	m_PrgRect[3] = CRect ( SRect.left - rect.left,
		SRect.top - rect.top,
		SRect.right - rect.left,
		SRect.bottom - rect.top) ;

	m_PrgHeroHp.GetWindowRect(SRect);
	m_PrgRect[4] = CRect ( SRect.left - rect.left,
		SRect.top - rect.top,
		SRect.right - rect.left,
		SRect.bottom - rect.top) ;

	m_PrgHeroHeavy.GetWindowRect(SRect);
	m_PrgRect[5] = CRect ( SRect.left - rect.left,
		SRect.top - rect.top,
		SRect.right - rect.left,
		SRect.bottom - rect.top) ;

	m_PrgHeroForce.GetWindowRect(SRect);
	m_PrgRect[6] = CRect ( SRect.left - rect.left,
		SRect.top - rect.top,
		SRect.right - rect.left,
		SRect.bottom - rect.top) ;

	return TRUE;
}

void CDlgProgress::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgProgress::Show()
{
	if ( m_bShow )
	{
		CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
														  "Dialog58",
														  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			ShowAni->Show( 0, m_Pnt.x + 64, m_Pnt.y ) ;
		}
		else
		{
			return ;
		}

		static WORD s_wLook = 0 ;
		static WORD s_wFace = 0 ;
		if ( !m_ImgHead.GetImageLoadState()
			|| s_wFace != g_objHero.GetFace()
			|| s_wLook != g_objHero.GetLook() )
		{
			m_ImgHead.InsertImage( NULL, g_objHero.GetFace(), g_objHero.GetLook(), false, 1 ) ;
			s_wFace = g_objHero.GetFace() ;
			s_wLook = g_objHero.GetLook() ;
		}
		m_ImgHead.Show( m_Pnt.x, m_Pnt.y + 2 ) ;

		ShowAni->Show( 2, m_Pnt.x, m_Pnt.y ) ;

		if ( m_dwHeroLev != g_objHero.GetLev() )
		{
			m_dwHeroLev = g_objHero.GetLev() ;
			char szLev[32] ;
			_itoa ( m_dwHeroLev, szLev, 10 ) ;
			m_StaLev.SetWindowText ( szLev ) ;
		}
		m_StaLev.Show( m_Pnt.x, m_Pnt.y + 6 ) ;

		m_PrgHeroMp.ResetValue( 0, g_objHero.GetMaxMana() ) ;
		m_PrgHeroHp.ResetValue( 0, g_objHero.GetMaxLife() ) ;
		m_PrgHeroHeavy.ResetValue( 0, g_objHero.GetCarryingCapacity() ) ;
		m_PrgHeroForce.ResetValue( 0, g_objHero.GetMaxPhysicalForce() ) ;

		DWORD dwMana = __min( g_objHero.GetMana(), g_objHero.GetMaxMana() ) ;
		m_PrgHeroMp.Show( m_Pnt.x, m_Pnt.y, dwMana, g_objHero.GetCurMana() ) ;
		m_PrgHeroHp.Show( m_Pnt.x, m_Pnt.y, g_objHero.GetData(CPlayer::_PLAYER_LIFE), g_objHero.GetData(CPlayer::_PLAYER_CURRENTLIFE) ) ;
		m_PrgHeroHeavy.Show( m_Pnt.x, m_Pnt.y, g_objHero.GetItemTotalWeight(), g_objHero.GetItemTotalWeight() ) ;
		m_PrgHeroForce.Show( m_Pnt.x, m_Pnt.y, g_objHero.GetPhysicalForce(), g_objHero.GetPhysicalForce() ) ;
	}
}

void CDlgProgress::OnMouseMove(UINT nFlags, CPoint point)
{
	if ( m_btCurMovePrg == 255 )
	{
		for ( int i = 0; i < 7; i++ )
		{
			if ( m_PrgRect[i].PtInRect( point ) )
			{
				m_btCurMovePrg = i ;
				CDlgProgress::GetParent()->PostMessage( WM_MY_MESSAGE, ON_MSGDLG_STATIC, m_btCurMovePrg + 16 ) ;
				break ;
			}
		}
	}
	else if ( !m_PrgRect[m_btCurMovePrg].PtInRect( point ) )
	{
		m_btCurMovePrg = 255 ;
		CDlgProgress::GetParent()->PostMessage( WM_MY_MESSAGE, ON_MSGDLG_HIDE, 0 ) ;
	}

	CDialog::OnMouseMove(nFlags, point);
}

void CDlgProgress::OnImgHeads()
{
}
