#include "stdafx.h"
#include "MyShell.h"
#include "DlgQuery_Role.h"

#include "Hero.h"
#include "3dRoleData.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgQuery_Role::CDlgQuery_Role(CWnd* pParent )
	: CDialog(CDlgQuery_Role::IDD, pParent)
{
	m_DlgPnt = CPoint ( 0, 0 ) ;
}


void CDlgQuery_Role::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STA_WORK, m_StaFamor);
	DDX_Control(pDX, IDC_STA_STIRPS, m_StaStirps);
	DDX_Control(pDX, IDC_STA_MVALUE, m_StaMValue);
	DDX_Control(pDX, IDC_STA_NAME, m_StaName);
	DDX_Control(pDX, IDC_STA_MERLEV, m_StaMerLev);
	DDX_Control(pDX, IDC_STA_MEREXP, m_StaMerExp);
	DDX_Control(pDX, IDC_STA_LEV, m_StaLev);
	DDX_Control(pDX, IDC_STA_KNIGHT, m_StaKnight);
	DDX_Control(pDX, IDC_STA_FERE, m_StaFere);
	DDX_Control(pDX, IDC_STA_DUKE, m_StaTitle);
	DDX_Control(pDX, IDC_IMG_HEAD, m_ImgHead);
}


BEGIN_MESSAGE_MAP(CDlgQuery_Role, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
END_MESSAGE_MAP()

HBRUSH CDlgQuery_Role::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;

	return g_StockBrush ;
}

BOOL CDlgQuery_Role::OnInitDialog()
{
	CDialog::OnInitDialog();
	
	CRect rect ;
	CDlgQuery_Role::GetWindowRect ( rect ) ;

	m_StaFamor.Init(rect.left,rect.top);
	m_StaStirps.Init(rect.left,rect.top);
	m_StaMValue.Init(rect.left,rect.top);
	m_StaName.Init(rect.left,rect.top);
	m_StaMerLev.Init(rect.left,rect.top);
	m_StaMerExp.Init(rect.left,rect.top);
	m_StaLev.Init(rect.left,rect.top);
	m_StaKnight.Init(rect.left,rect.top);
	m_StaFere.Init(rect.left,rect.top);
	m_StaTitle.Init(rect.left,rect.top);

	m_ImgHead.Init ( rect.left, rect.top, NULL, FACE_IMAGE ) ;
	
	return TRUE;
}

void CDlgQuery_Role::OnMove(int x, int y) 
{
	CDialog::OnMove(x, y);
	m_DlgPnt.x = x ;
	m_DlgPnt.y = y ;	
}

void CDlgQuery_Role::Show( int xPos, int yPos )
{
	CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
												  "Dialog7",
												  EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return ;
	ShowAni->Show ( 0, m_DlgPnt.x + xPos, m_DlgPnt.y + yPos - 33 ) ;

	m_StaFamor.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaName.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaMerLev.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaMerExp.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaLev.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaKnight.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaFere.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaTitle.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);

	m_ImgHead.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
}

LRESULT CDlgQuery_Role::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2)
			return true ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

void CDlgQuery_Role::SetRoleInfo () 
{
	char strText[64] ;	

	m_ImgHead.InsertImage ( NULL, g_objHero.GetFace (), g_objHero.GetLook () ) ;

	m_StaName.SetWindowText ( g_objHero.GetName () ) ;

	itoa( g_objHero.GetLev (), strText, 10 ) ;
	m_StaLev.SetWindowText ( strText ) ;

	sprintf ( strText, g_objGameDataSet.GetStr ( g_objHero.GetRace () + 10519 ) ) ;
	m_StaStirps.SetWindowText ( strText ) ;

	m_StaFamor.SetWindowText( g_objHero.GetProfessionalName(g_objHero.GetProfession())) ;

	m_StaFere.SetWindowText ( g_objHero.GetMate () ) ;
	
	m_StaTitle.SetWindowText ( g_objHero.GetNobilityTitle () ) ;

	itoa( g_objHero.GetDeed (), strText, 10 ) ;
	m_StaMValue.SetWindowText ( strText ) ;

	m_StaKnight.SetWindowText ( g_objHero.GetSyndicate () ) ;

	itoa( g_objHero.GetMercenaryLevel (), strText, 10 ) ;
	m_StaMerLev.SetWindowText ( strText ) ;
	itoa( g_objHero.GetMercenaryExp (), strText, 10 ) ;
	m_StaMerExp.SetWindowText ( strText ) ;
}