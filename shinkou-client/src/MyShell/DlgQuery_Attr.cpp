#include "stdafx.h"
#include "MyShell.h"
#include "DlgQuery_Attr.h"

#include "Hero.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifdef _SOUND_DISABLE
	#define DXPlaySound
#endif

CDlgQuery_Attr::CDlgQuery_Attr(CWnd* pParent )
	: CDialog(CDlgQuery_Attr::IDD, pParent)
{
	m_Pnt = CPoint ( 0, 0 ) ;
	m_nForce = 0 ;
	m_nAddForce = 0 ;
	m_nSpeed = 0 ;
	m_nAddSpeed = 0 ;
	m_nHealth = 0 ;
	m_nAddHealth = 0 ;
	m_nSoul = 0 ;
	m_nAddSoul = 0 ;
	m_nAddPoint = 0 ;
	m_btProfession = 0xFF ;
}


void CDlgQuery_Attr::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_UP1, m_BtnUp1);
	DDX_Control(pDX, IDC_BTN_DOWN1, m_BtnDown1);
	DDX_Control(pDX, IDC_BTN_UP2, m_BtnUp2);
	DDX_Control(pDX, IDC_BTN_DOWN2, m_BtnDown2);
	DDX_Control(pDX, IDC_BTN_UP3, m_BtnUp3);
	DDX_Control(pDX, IDC_BTN_DOWN3, m_BtnDown3);
	DDX_Control(pDX, IDC_BTN_UP4, m_BtnUp4);
	DDX_Control(pDX, IDC_BTN_DOWN4, m_BtnDown4);
	DDX_Control(pDX, IDC_BTN_OK, m_BtnOk);
	DDX_Control(pDX, IDC_STA_RES, m_StaRes);
	DDX_Control(pDX, IDC_STA_POWER, m_StaPower);
	DDX_Control(pDX, IDC_STA_MAIN, m_StaMain);
	DDX_Control(pDX, IDC_STA_MAGIC, m_StaMagic);
	DDX_Control(pDX, IDC_STA_MAGDEF, m_StaMagDef);
	DDX_Control(pDX, IDC_STA_MAGATK, m_StaMagAtk);
	DDX_Control(pDX, IDC_STA_LEFTPNT, m_StaLeftPnt);
	DDX_Control(pDX, IDC_STA_HP, m_StaHp);
	DDX_Control(pDX, IDC_STA_ENE, m_StaEne);
	DDX_Control(pDX, IDC_STA_DEF, m_StaDef);
	DDX_Control(pDX, IDC_STA_CEL, m_StaCel);
	DDX_Control(pDX, IDC_STA_BURDEN, m_StaBurden);
	DDX_Control(pDX, IDC_STA_ATK, m_StaAtk);
}

BEGIN_MESSAGE_MAP(CDlgQuery_Attr, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_BTN_RANDOM, OnBtnRandom)
	ON_BN_CLICKED(IDC_BTN_OK, OnBtnOk)
	ON_BN_CLICKED(IDC_BTN_UP1, OnBtnUp1)
	ON_BN_CLICKED(IDC_BTN_DOWN1, OnBtnDown1)
	ON_BN_CLICKED(IDC_BTN_UP2, OnBtnUp2)
	ON_BN_CLICKED(IDC_BTN_DOWN2, OnBtnDown2)
	ON_BN_CLICKED(IDC_BTN_UP3, OnBtnUp3)
	ON_BN_CLICKED(IDC_BTN_DOWN3, OnBtnDown3)
	ON_BN_CLICKED(IDC_BTN_UP4, OnBtnUp4)
	ON_BN_CLICKED(IDC_BTN_DOWN4, OnBtnDown4)
END_MESSAGE_MAP()

HBRUSH CDlgQuery_Attr::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;

	return g_StockBrush ;
}

BOOL CDlgQuery_Attr::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgQuery_Attr::GetWindowRect ( rect ) ;

	m_StaRes.Init ( rect.left, rect.top ) ;
	m_StaPower.Init ( rect.left, rect.top ) ;
	m_StaMain.Init ( rect.left, rect.top ) ;
	m_StaMagic.Init ( rect.left, rect.top ) ;
	m_StaMagDef.Init ( rect.left, rect.top ) ;
	m_StaMagAtk.Init ( rect.left, rect.top ) ;
	m_StaLeftPnt.Init ( rect.left, rect.top ) ;
	m_StaHp.Init ( rect.left, rect.top ) ;
	m_StaEne.Init ( rect.left, rect.top ) ;
	m_StaDef.Init ( rect.left, rect.top ) ;
	m_StaCel.Init ( rect.left, rect.top ) ;
	m_StaBurden.Init ( rect.left, rect.top ) ;
	m_StaAtk.Init ( rect.left, rect.top ) ;

	m_BtnOk.Init ( rect.left, rect.top, "Button820" ) ;
	m_BtnUp1.Init ( rect.left, rect.top, "Button530" ) ;
	m_BtnDown1.Init ( rect.left, rect.top, "Button531" ) ;
	m_BtnUp2.Init ( rect.left, rect.top, "Button530" ) ;
	m_BtnDown2.Init ( rect.left, rect.top, "Button531" ) ;
	m_BtnUp3.Init ( rect.left, rect.top, "Button530" ) ;
	m_BtnDown3.Init ( rect.left, rect.top, "Button531" ) ;
	m_BtnUp4.Init ( rect.left, rect.top, "Button530" ) ;
	m_BtnDown4.Init ( rect.left, rect.top, "Button531" ) ;

	return TRUE;
}

void CDlgQuery_Attr::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgQuery_Attr::Show(int x, int y)
{
	CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
												  "Dialog16",
												  EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return ;

	switch ( m_btProfession )
	{
	case 10:
		ShowAni->Show ( 2, m_Pnt.x + x, m_Pnt.y + y - 33 ) ;
		break ;
	case 20:
		ShowAni->Show ( 0, m_Pnt.x + x, m_Pnt.y + y - 33 ) ;
		break ;
	case 30:
		ShowAni->Show ( 1, m_Pnt.x + x, m_Pnt.y + y - 33 ) ;
		break ;
	}

	m_StaRes.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaPower.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;

	char szMsg[16] ;
	itoa ( g_objHero.GetPhysicalForce (), szMsg, 10 ) ;
	m_StaMain.SetWindowText ( szMsg ) ;
	m_StaMain.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaMagic.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaMagDef.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaMagAtk.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaLeftPnt.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaHp.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaEne.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaDef.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaCel.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaBurden.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaAtk.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;

	m_BtnOk.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnUp1.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnDown1.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnUp2.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnDown2.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnUp3.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnDown3.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnUp4.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnDown4.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
}

LRESULT CDlgQuery_Attr::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 )
			return true ;
	}
	else if ( message == WM_ENABLE )
	{
		if ( wParam )
			CDlgQuery_Attr::FlashAttr () ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

void CDlgQuery_Attr::FlashAttr()
{
	CRect rect ;
	char szMsg[64] ;

	if ( m_btProfession == 0xFF )
	{
		m_btProfession = ( BYTE )g_objHero.GetProfession () ;
		switch ( g_objHero.GetProfession () )
		{
		case 10:
			m_StaAtk.MoveWindow ( 150, 12, 1, 1 ) ;
			m_StaHp.MoveWindow ( 150, 61, 1, 1 ) ;
			m_StaDef.MoveWindow ( 150, 76, 1, 1 ) ;
			m_StaMagDef.MoveWindow ( 150, 191, 1, 1 ) ;
			m_StaMagic.MoveWindow ( 150, 161, 1, 1 ) ;
			m_StaMagAtk.MoveWindow ( 150, 177, 1, 1 ) ;
			m_StaBurden.MoveWindow ( 150, 209, 1, 1 ) ;
			m_StaMain.MoveWindow ( 150, 225, 1, 1 ) ;
			break ;
		case 20:
			m_StaAtk.MoveWindow ( 150, 15, 1, 1 ) ;
			m_StaHp.MoveWindow ( 150, 61, 1, 1 ) ;
			m_StaDef.MoveWindow ( 150, 76, 1, 1 ) ;
			m_StaMagDef.MoveWindow ( 150, 93, 1, 1 ) ;
			m_StaMagic.MoveWindow ( 150, 161, 1, 1 ) ;
			m_StaMagAtk.MoveWindow ( 150, 177, 1, 1 ) ;
			m_StaBurden.MoveWindow ( 150, 209, 1, 1 ) ;
			m_StaMain.MoveWindow ( 150, 225, 1, 1 ) ;
			break ;
		case 30:
			m_StaAtk.MoveWindow ( 150, 113, 1, 1 ) ;
			m_StaHp.MoveWindow ( 150, 61, 1, 1 ) ;
			m_StaDef.MoveWindow ( 150, 76, 1, 1 ) ;
			m_StaMagDef.MoveWindow ( 150, 93, 1, 1 ) ;
			m_StaMagic.MoveWindow ( 150, 161, 1, 1 ) ;
			m_StaMagAtk.MoveWindow ( 150, 177, 1, 1 ) ;
			m_StaBurden.MoveWindow ( 150, 209, 1, 1 ) ;
			m_StaMain.MoveWindow ( 150, 225, 1, 1 ) ;
			break ;
		}
		CDlgQuery_Attr::GetWindowRect ( rect ) ;
		m_StaMain.Init ( rect.left, rect.top ) ;
		m_StaMagic.Init ( rect.left, rect.top ) ;
		m_StaMagDef.Init ( rect.left, rect.top ) ;
		m_StaMagAtk.Init ( rect.left, rect.top ) ;
		m_StaHp.Init ( rect.left, rect.top ) ;
		m_StaDef.Init ( rect.left, rect.top ) ;
		m_StaBurden.Init ( rect.left, rect.top ) ;
		m_StaAtk.Init ( rect.left, rect.top ) ;
	}

	m_nAddForce = 0 ;
	m_nAddSpeed = 0 ;
	m_nAddHealth = 0 ;
	m_nAddSoul = 0 ;
	m_StaPower.SetFontColor ( 0xFFFFFF ) ;
	m_StaRes.SetFontColor ( 0xFFFFFF ) ;
	m_StaCel.SetFontColor ( 0xFFFFFF ) ;
	m_StaEne.SetFontColor ( 0xFFFFFF ) ;

	m_nForce = g_objHero.GetForce () ;
	itoa ( m_nForce, szMsg, 10 ) ;
	m_StaPower.SetWindowText ( szMsg ) ;

	m_nHealth = g_objHero.GetHealth () ;
	itoa ( m_nHealth, szMsg, 10 ) ;
	m_StaRes.SetWindowText ( szMsg ) ;

	m_nSpeed = g_objHero.GetSpeed () ;
	itoa ( m_nSpeed, szMsg, 10 ) ;
	m_StaCel.SetWindowText ( szMsg ) ;

	m_nSoul = g_objHero.GetOriginalSoul () ;
	if ( g_objHero.GetAdditionalSoul () == 0 )
		itoa ( m_nSoul, szMsg, 10 ) ;
	else
		sprintf ( szMsg, "%d +%d", m_nSoul, g_objHero.GetAdditionalSoul () ) ;
	m_StaEne.SetWindowText ( szMsg ) ;

	m_nAddPoint = g_objHero.GetAddPoint () ;
	itoa ( m_nAddPoint, szMsg, 10 ) ;
	m_StaLeftPnt.SetWindowText ( szMsg ) ;

	itoa ( g_objHero.GetMaxLife (), szMsg, 10 ) ;
	m_StaHp.SetWindowText ( szMsg ) ;

	itoa ( g_objHero.GetMaxMana (), szMsg, 10 ) ;
	m_StaMagic.SetWindowText ( szMsg ) ;

	itoa ( g_objHero.GetCarryingCapacity (), szMsg, 10 ) ;
	m_StaBurden.SetWindowText ( szMsg ) ;

	if ( g_objHero.GetAdditionMAtk () > 0 )
		sprintf ( szMsg, "%d-%d +%d", g_objHero.GetMinMagicAtk (), g_objHero.GetMaxMagicAtk (), g_objHero.GetAdditionMAtk () ) ;
	else
		sprintf ( szMsg, "%d-%d", g_objHero.GetMinMagicAtk (), g_objHero.GetMaxMagicAtk () ) ;
	m_StaMagAtk.SetWindowText ( szMsg ) ;

	if ( g_objHero.GetAdditionMDef () > 0 )
		sprintf ( szMsg, "%d +%d", g_objHero.GetMagicDef (), g_objHero.GetAdditionMDef () ) ;
	else
		sprintf ( szMsg, "%d", g_objHero.GetMagicDef () ) ;
	m_StaMagDef.SetWindowText ( szMsg ) ;

	if ( g_objHero.GetAdditionAtk () > 0 )
		sprintf ( szMsg, "%d-%d +%d", g_objHero.GetMinAtk (), g_objHero.GetMaxAtk (), g_objHero.GetAdditionAtk () ) ;
	else
		sprintf ( szMsg, "%d-%d", g_objHero.GetMinAtk (), g_objHero.GetMaxAtk () ) ;
	m_StaAtk.SetWindowText ( szMsg ) ;

	if ( g_objHero.GetAdditionDef () > 0 )
		sprintf ( szMsg, "%d +%d", g_objHero.GetDef (), g_objHero.GetAdditionDef () ) ;
	else
		itoa ( g_objHero.GetDef (), szMsg, 10 ) ;
	m_StaDef.SetWindowText ( szMsg ) ;
}

void CDlgQuery_Attr::OnBtnRandom()
{
}

void CDlgQuery_Attr::OnBtnOk()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	g_objHero.AllotPoint ( m_nForce + m_nAddForce, m_nSpeed + m_nAddSpeed, m_nHealth + m_nAddHealth, m_nSoul + m_nAddSoul ) ;
	CDlgQuery_Attr::FlashAttr () ;
}

void CDlgQuery_Attr::OnBtnUp1()
{
	DXPlaySound ( "Sound/increase.wav" ) ;
	if ( m_nAddPoint > 0 )
	{
		m_nAddPoint-- ;
		m_nAddForce++ ;
		CDlgQuery_Attr::FlashPoint () ;
	}
}

void CDlgQuery_Attr::OnBtnDown1()
{
	DXPlaySound ( "Sound/increase.wav" ) ;
	if ( m_nAddForce > 0 )
	{
		m_nAddPoint++ ;
		m_nAddForce-- ;
		CDlgQuery_Attr::FlashPoint () ;
	}
}

void CDlgQuery_Attr::OnBtnUp2()
{
	DXPlaySound ( "Sound/increase.wav" ) ;
	if ( m_nAddPoint > 0 )
	{
		m_nAddPoint-- ;
		m_nAddHealth++ ;
		CDlgQuery_Attr::FlashPoint () ;
	}
}

void CDlgQuery_Attr::OnBtnDown2()
{
	DXPlaySound ( "Sound/increase.wav" ) ;
	if ( m_nAddHealth > 0 )
	{
		m_nAddPoint++ ;
		m_nAddHealth-- ;
		CDlgQuery_Attr::FlashPoint () ;
	}
}

void CDlgQuery_Attr::OnBtnUp3()
{
	DXPlaySound ( "Sound/increase.wav" ) ;
	if ( m_nAddPoint > 0 )
	{
		m_nAddPoint-- ;
		m_nAddSpeed++ ;
		CDlgQuery_Attr::FlashPoint () ;
	}
}

void CDlgQuery_Attr::OnBtnDown3()
{
	DXPlaySound ( "Sound/increase.wav" ) ;
	if ( m_nAddSpeed > 0 )
	{
		m_nAddPoint++ ;
		m_nAddSpeed-- ;
		CDlgQuery_Attr::FlashPoint () ;
	}
}

void CDlgQuery_Attr::OnBtnUp4()
{
	DXPlaySound ( "Sound/increase.wav" ) ;
	if ( m_nAddPoint > 0 )
	{
		m_nAddPoint-- ;
		m_nAddSoul++ ;
		CDlgQuery_Attr::FlashPoint () ;
	}
}

void CDlgQuery_Attr::OnBtnDown4()
{
	DXPlaySound ( "Sound/increase.wav" ) ;
	if ( m_nAddSoul > 0 )
	{
		m_nAddPoint++ ;
		m_nAddSoul-- ;
		CDlgQuery_Attr::FlashPoint () ;
	}
}

void CDlgQuery_Attr::FlashPoint()
{
	char szMsg[16] ;

	itoa ( m_nForce + m_nAddForce, szMsg, 10 ) ;
	m_StaPower.SetWindowText ( szMsg ) ;
	if ( m_nAddForce != 0 )
		m_StaPower.SetFontColor ( 0xFFFF00 ) ;
	else
		m_StaPower.SetFontColor ( 0xFFFFFF ) ;

	itoa ( m_nHealth + m_nAddHealth, szMsg, 10 ) ;
	m_StaRes.SetWindowText ( szMsg ) ;
	if ( m_nAddHealth != 0 )
		m_StaRes.SetFontColor ( 0xFFFF00 ) ;

	itoa ( m_nSpeed + m_nAddSpeed, szMsg, 10 ) ;
	m_StaCel.SetWindowText ( szMsg ) ;
	if ( m_nAddSpeed != 0 )
		m_StaCel.SetFontColor ( 0xFFFF00 ) ;
	else
		m_StaCel.SetFontColor ( 0xFFFFFF ) ;

	if ( g_objHero.GetAdditionalSoul () == 0 )
		itoa ( m_nSoul + m_nAddSoul, szMsg, 10 ) ;
	else
		sprintf ( szMsg, "%d +%d", m_nSoul + m_nAddSoul, g_objHero.GetAdditionalSoul () ) ;
	m_StaEne.SetWindowText ( szMsg ) ;
	if ( m_nAddSoul != 0 )
		m_StaEne.SetFontColor ( 0xFFFF00 ) ;
	else
		m_StaEne.SetFontColor ( 0xFFFFFF ) ;

	itoa ( m_nAddPoint, szMsg, 10 ) ;
	m_StaLeftPnt.SetWindowText ( szMsg ) ;
}
