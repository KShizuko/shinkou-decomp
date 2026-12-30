#include "stdafx.h"
#include "myshell.h"
#include "DlgSetup_Music.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
#ifdef _SOUND_DISABLE
	#define DXSetSoundVolume
	#define DXSetMusicVolume
#endif

CDlgSetup_Music::CDlgSetup_Music(CWnd* pParent )
	: CDialog(CDlgSetup_Music::IDD, pParent)
{
	m_Pnt = CPoint ( 0, 0 ) ;
}


void CDlgSetup_Music::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MUSIC_SLI_MUSIC, m_SliderMusic);
	DDX_Control(pDX, IDC_MUSIC_SLI_SOUND, m_SliderSound);
}


BEGIN_MESSAGE_MAP(CDlgSetup_Music, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
END_MESSAGE_MAP()

LRESULT CDlgSetup_Music::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 )
		{
			return true ;
		}
	}
	else if ( message == WM_HSCROLL )
	{
		DXSetMusicVolume ( m_SliderMusic.GetSliderValue ( ) ) ;
		DXSetSoundVolume ( m_SliderSound.GetSliderValue ( ) ) ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgSetup_Music::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush;
}

BOOL CDlgSetup_Music::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgSetup_Music::GetWindowRect ( rect ) ;

	m_SliderMusic.Init ( rect.left, rect.top, "Slider0" ) ;
	m_SliderMusic.SetSliderWidth ( 90 ) ;
	m_SliderMusic.SetMaxValue ( 100 ) ;
	m_SliderSound.Init ( rect.left, rect.top, "Slider0" ) ;
	m_SliderSound.SetSliderWidth ( 90 ) ;
	m_SliderSound.SetMaxValue ( 100 ) ;

	return TRUE;
}

void CDlgSetup_Music::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgSetup_Music::Show(int x, int y)
{
	CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
												  "Image102",
												  EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni != NULL )
	{
		ShowAni->Show ( 0, m_Pnt.x + x + 200, m_Pnt.y + y + 48 ) ;
		ShowAni->Show ( 0, m_Pnt.x + x + 200, m_Pnt.y + y + 100 ) ;
	}

	m_SliderMusic.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_SliderSound.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
}
