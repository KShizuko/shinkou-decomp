#include "stdafx.h"
#include "MyShell.h"
#include "DlgQuery_Head.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifdef _SOUND_DISABLE
	#define DXPlaySound
#endif

CDlgQuery_Head::CDlgQuery_Head(CWnd* pParent )
	: CDialog(CDlgQuery_Head::IDD, pParent)
{
	m_Pnt = CPoint ( 0, 0 ) ;
}


void CDlgQuery_Head::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_UP, m_BtnUp);
	DDX_Control(pDX, IDC_BTN_DOWN, m_BtnDown);
	DDX_Control(pDX, IDC_IMG_HEADB, m_ImgHeadB);
	DDX_Control(pDX, IDC_BTN_CHOOSE, m_BtnChoose);
	DDX_Control(pDX, IDC_IMG_HEAD1, m_ImgHead1);
	DDX_Control(pDX, IDC_IMG_HEAD2, m_ImgHead2);
	DDX_Control(pDX, IDC_IMG_HEAD3, m_ImgHead3);
	DDX_Control(pDX, IDC_IMG_HEAD4, m_ImgHead4);
	DDX_Control(pDX, IDC_IMG_HEAD5, m_ImgHead5);
	DDX_Control(pDX, IDC_IMG_HEAD6, m_ImgHead6);
}

BEGIN_MESSAGE_MAP(CDlgQuery_Head, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_BTN_CHOOSE, OnBtnChoose)
	ON_BN_CLICKED(IDC_BTN_DOWN, OnBtnDown)
	ON_BN_CLICKED(IDC_BTN_UP, OnBtnUp)
END_MESSAGE_MAP()

HBRUSH CDlgQuery_Head::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;

	return g_StockBrush ;
}

BOOL CDlgQuery_Head::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgQuery_Head::GetWindowRect ( rect ) ;

	m_ImgHead1.Init ( rect.left, rect.top ) ;
	m_ImgHead2.Init ( rect.left, rect.top ) ;
	m_ImgHead3.Init ( rect.left, rect.top ) ;
	m_ImgHead4.Init ( rect.left, rect.top ) ;
	m_ImgHead5.Init ( rect.left, rect.top ) ;
	m_ImgHead6.Init ( rect.left, rect.top ) ;
	m_ImgHeadB.Init ( rect.left, rect.top ) ;

	m_BtnChoose.Init ( rect.left, rect.top, "Button90" ) ;
	m_BtnUp.Init ( rect.left, rect.top, "Button559" ) ;
	m_BtnDown.Init ( rect.left, rect.top, "Button5510" ) ;

	return TRUE;
}

void CDlgQuery_Head::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgQuery_Head::Show(int x, int y)
{
	CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
												  "Dialog9",
												  EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return ;
	ShowAni->Show ( 0, m_Pnt.x + x, m_Pnt.y + y - 33 ) ;

	m_ImgHead1.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_ImgHead2.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_ImgHead3.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_ImgHead4.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_ImgHead5.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_ImgHead6.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_ImgHeadB.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;

	m_BtnChoose.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnUp.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnDown.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
}

LRESULT CDlgQuery_Head::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 )
			return true ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

void CDlgQuery_Head::OnBtnChoose()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
}

void CDlgQuery_Head::OnBtnDown()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
}

void CDlgQuery_Head::OnBtnUp()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
}
