#include "stdafx.h"
#include "MyShell.h"
#include "DlgSkill.h"

#include "Hero.h"
#include "Magic.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgSkill::CDlgSkill(CWnd* pParent )
	: CDialog(CDlgSkill::IDD, pParent)
{
	m_bShow = false ;
	m_Pnt = CPoint ( 0, 0 ) ;
	m_fFrameStep = 0.0f ;
	m_nFrameMode = 0 ;
	m_nPntX = 0 ;
	m_nCurIndex = 0 ;
	m_btLifeMode = 0 ;
}


void CDlgSkill::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SKILL_BTN_OTHER, m_ChkOther);
	DDX_Control(pDX, IDC_STA_NAME7, m_StaName7);
	DDX_Control(pDX, IDC_STA_NAME6, m_StaName6);
	DDX_Control(pDX, IDC_STA_NAME5, m_StaName5);
	DDX_Control(pDX, IDC_STA_NAME4, m_StaName4);
	DDX_Control(pDX, IDC_STA_NAME3, m_StaName3);
	DDX_Control(pDX, IDC_STA_NAME2, m_StaName2);
	DDX_Control(pDX, IDC_STA_NAME1, m_StaName1);
	DDX_Control(pDX, IDC_STA_EXP7, m_StaExp7);
	DDX_Control(pDX, IDC_STA_EXP6, m_StaExp6);
	DDX_Control(pDX, IDC_STA_EXP5, m_StaExp5);
	DDX_Control(pDX, IDC_STA_EXP4, m_StaExp4);
	DDX_Control(pDX, IDC_STA_EXP3, m_StaExp3);
	DDX_Control(pDX, IDC_STA_EXP2, m_StaExp2);
	DDX_Control(pDX, IDC_STA_EXP1, m_StaExp1);
	DDX_Control(pDX, IDC_STA_DESC7, m_StaDesc7);
	DDX_Control(pDX, IDC_STA_DESC6, m_StaDesc6);
	DDX_Control(pDX, IDC_STA_DESC5, m_StaDesc5);
	DDX_Control(pDX, IDC_STA_DESC4, m_StaDesc4);
	DDX_Control(pDX, IDC_STA_DESC3, m_StaDesc3);
	DDX_Control(pDX, IDC_STA_DESC2, m_StaDesc2);
	DDX_Control(pDX, IDC_STA_DESC1, m_StaDesc1);
	DDX_Control(pDX, IDC_SKILL_IMG_7, m_Img7);
	DDX_Control(pDX, IDC_SKILL_IMG_6, m_Img6);
	DDX_Control(pDX, IDC_BTN_HELP, m_BtnHelp);
	DDX_Control(pDX, IDC_SKILL_IMG_1, m_Img1);
	DDX_Control(pDX, IDC_SKILL_IMG_2, m_Img2);
	DDX_Control(pDX, IDC_SKILL_IMG_3, m_Img3);
	DDX_Control(pDX, IDC_SKILL_IMG_4, m_Img4);
	DDX_Control(pDX, IDC_SKILL_IMG_5, m_Img5);
	DDX_Control(pDX, IDC_SKILL_BTN_PRO, m_ChkPro);
	DDX_Control(pDX, IDC_SKILL_BTN_LIFE, m_ChkLife);
	DDX_Control(pDX, IDC_SKILL_BTN_UP, m_BtnUp);
	DDX_Control(pDX, IDC_SKILL_BTN_DOWN, m_BtnDown);
	DDX_Control(pDX, IDC_SKILL_BTN_CLOSE, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgSkill, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_SKILL_BTN_CLOSE, OnSkillBtnClose)
	ON_BN_CLICKED(IDC_SKILL_BTN_PRO, OnSkillChkPro)
	ON_BN_CLICKED(IDC_SKILL_BTN_LIFE, OnSkillChkLife)
	ON_BN_CLICKED(IDC_SKILL_BTN_OTHER, OnSkillChkOther)
	ON_BN_CLICKED(IDC_SKILL_BTN_DOWN, OnSkillBtnDown)
	ON_BN_CLICKED(IDC_SKILL_BTN_UP, OnSkillBtnUp)
	ON_BN_CLICKED(IDC_SKILL_IMG_1, OnSkillImg1)
	ON_BN_CLICKED(IDC_SKILL_IMG_2, OnSkillImg2)
	ON_BN_CLICKED(IDC_SKILL_IMG_3, OnSkillImg3)
	ON_BN_CLICKED(IDC_SKILL_IMG_4, OnSkillImg4)
	ON_BN_CLICKED(IDC_SKILL_IMG_5, OnSkillImg5)
	ON_BN_CLICKED(IDC_SKILL_IMG_6, OnSkillImg6)
	ON_BN_CLICKED(IDC_SKILL_IMG_7, OnSkillImg7)
	ON_BN_CLICKED(IDC_BTN_HELP, OnSkillBtnHelp)
END_MESSAGE_MAP()

HBRUSH CDlgSkill::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush;
}

BOOL CDlgSkill::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgSkill::GetWindowRect( rect ) ;

	m_fFrameStep = rect.Width () * 0.05f ;

	m_Img1.Init( rect.left, rect.top, NULL, SKILL_IMAGE ) ;
	m_Img2.Init( rect.left, rect.top, NULL, SKILL_IMAGE ) ;
	m_Img3.Init( rect.left, rect.top, NULL, SKILL_IMAGE ) ;
	m_Img4.Init( rect.left, rect.top, NULL, SKILL_IMAGE ) ;
	m_Img5.Init( rect.left, rect.top, NULL, SKILL_IMAGE ) ;
	m_Img6.Init( rect.left, rect.top, NULL, SKILL_IMAGE ) ;
	m_Img7.Init( rect.left, rect.top, NULL, SKILL_IMAGE ) ;

	m_StaName7.Init( rect.left, rect.top ) ;
	m_StaName6.Init( rect.left, rect.top ) ;
	m_StaName5.Init( rect.left, rect.top ) ;
	m_StaName4.Init( rect.left, rect.top ) ;
	m_StaName3.Init( rect.left, rect.top ) ;
	m_StaName2.Init( rect.left, rect.top ) ;
	m_StaName1.Init( rect.left, rect.top ) ;
	m_StaExp7.Init( rect.left, rect.top ) ;
	m_StaExp6.Init( rect.left, rect.top ) ;
	m_StaExp5.Init( rect.left, rect.top ) ;
	m_StaExp4.Init( rect.left, rect.top ) ;
	m_StaExp3.Init( rect.left, rect.top ) ;
	m_StaExp2.Init( rect.left, rect.top ) ;
	m_StaExp1.Init( rect.left, rect.top ) ;
	m_StaDesc7.Init( rect.left, rect.top ) ;
	m_StaDesc6.Init( rect.left, rect.top ) ;
	m_StaDesc5.Init( rect.left, rect.top ) ;
	m_StaDesc4.Init( rect.left, rect.top ) ;
	m_StaDesc3.Init( rect.left, rect.top ) ;
	m_StaDesc2.Init( rect.left, rect.top ) ;
	m_StaDesc1.Init( rect.left, rect.top ) ;

	m_ChkPro.Init( rect.left, rect.top, "Button130", 2 ) ;
	m_ChkLife.Init( rect.left, rect.top, "Button131", 2 ) ;
	m_ChkOther.Init( rect.left, rect.top, "Button132", 2 ) ;

	m_BtnUp.Init( rect.left, rect.top, "Button559" ) ;
	m_BtnDown.Init( rect.left, rect.top, "Button5510" ) ;
	m_BtnClose.Init( rect.left, rect.top, "Button540" ) ;
	m_BtnHelp.Init( rect.left, rect.top, "Button4" ) ;

	m_ChkPro.SetCheckValue( 1 ) ;

	return TRUE;
}

void CDlgSkill::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_nPntX = x ;
	m_Pnt.y = y ;
}

void CDlgSkill::Show()
{
	if ( m_bShow )
	{
		if ( m_nFrameMode != 0 )
		{
			if ( TimeGet() - m_dwLastShowTime <= 300 )
			{
				m_Pnt.x = m_nPntX - ( TimeGet() - m_dwLastShowTime ) / 15 * m_fFrameStep ;
			}
			else
			{
				CRect rect ;
				CDlgSkill::GetWindowRect ( rect ) ;
				m_Pnt.x = _SCR_WIDTH - rect.right + rect.left ;
				m_nFrameMode = 0 ;
			}
		}

		CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
														  "Dialog13",
														  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->Show( 0, m_Pnt.x, m_Pnt.y - 1 ) ;
		else
			return ;

		m_Img1.Show( m_Pnt.x + 1, m_Pnt.y + 1 ) ;
		m_Img2.Show( m_Pnt.x + 1, m_Pnt.y + 1 ) ;
		m_Img3.Show( m_Pnt.x + 1, m_Pnt.y + 1 ) ;
		m_Img4.Show( m_Pnt.x + 1, m_Pnt.y + 1 ) ;
		m_Img5.Show( m_Pnt.x + 1, m_Pnt.y + 1 ) ;
		m_Img6.Show( m_Pnt.x + 1, m_Pnt.y + 1 ) ;
		m_Img7.Show( m_Pnt.x + 1, m_Pnt.y + 1 ) ;

		m_StaName7.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaName6.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaName5.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaName4.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaName3.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaName2.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaName1.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaExp7.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaExp6.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaExp5.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaExp4.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaExp3.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaExp2.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaExp1.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaDesc7.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaDesc6.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaDesc5.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaDesc4.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaDesc3.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaDesc2.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaDesc1.Show( m_Pnt.x, m_Pnt.y ) ;

		m_ChkPro.Show( m_Pnt.x, m_Pnt.y ) ;
		m_ChkLife.Show( m_Pnt.x, m_Pnt.y ) ;
		m_ChkOther.Show( m_Pnt.x, m_Pnt.y ) ;

		m_BtnUp.Show( m_Pnt.x, m_Pnt.y ) ;
		m_BtnDown.Show( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show( m_Pnt.x, m_Pnt.y ) ;
	}
}

LRESULT CDlgSkill::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		m_bShow = wParam ;
		if ( wParam == false )
		{
			DXPlaySound ( "Sound/close.wav" ) ;
			CDlgSkill::GetParent()->PostMessage( WM_MY_MESSAGE, ON_RSIDEDLG_CLOSE, 0 ) ;
		}
		else
		{
			DXPlaySound ( "Sound/open.wav" ) ;
			m_dwLastShowTime = TimeGet() ;
			m_nFrameMode = 1 ;
			m_nPntX = _SCR_WIDTH ;
			CDlgSkill::GetParent()->PostMessage( WM_MY_MESSAGE, ON_RSIDEDLG_OPEN, 0 ) ;
		}
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 )
			return true ;
	}

	return CDialog::WindowProc(message, wParam, lParam);
}

void CDlgSkill::SetMagicSkill()
{
	if ( m_ChkLife.GetCheckValue() )
		return ;

	CDlgSkill::ClearMagicSkill() ;

	int nAmount = ( g_objHero.GetMagicAmount() > m_nCurIndex + AMOUNT_SKILL_PAGE ) ? m_nCurIndex + AMOUNT_SKILL_PAGE : g_objHero.GetMagicAmount();

	for ( int i = m_nCurIndex; i < nAmount; i++ )
	{
		CMagic* pMagic = g_objHero.GetMagicByIndex(i) ;
		if ( pMagic != NULL )
		{
			char SkillType[32] ;
			m_nMagicIDType[i] = pMagic->GetIDType() ;
			sprintf ( SkillType, "MagicSkillType%d", m_nMagicIDType[i] ) ;
			switch ( i - m_nCurIndex )
			{
			case 0:
				m_Img1.InsertImage( SkillType, 0, m_nMagicIDType[i], false ) ;
				m_Img1.SetEnable( pMagic->IsEnable() ) ;
				m_StaDesc1.SetWindowText( CMyShellApp::StringChange( pMagic->GetDescribe(), 1 ) ) ;
				m_StaExp1.SetWindowText( CMyShellApp::StringChange( pMagic->GetDescribeEx(), 1 ) ) ;
				break ;
			case 1:
				m_Img2.InsertImage( SkillType, 0, m_nMagicIDType[i], false ) ;
				m_Img2.SetEnable( pMagic->IsEnable() ) ;
				m_StaDesc2.SetWindowText( CMyShellApp::StringChange( pMagic->GetDescribe(), 1 ) ) ;
				m_StaExp2.SetWindowText( CMyShellApp::StringChange( pMagic->GetDescribeEx(), 1 ) ) ;
				break ;
			case 2:
				m_Img3.InsertImage( SkillType, 0, m_nMagicIDType[i], false ) ;
				m_Img3.SetEnable( pMagic->IsEnable() ) ;
				m_StaDesc3.SetWindowText( CMyShellApp::StringChange( pMagic->GetDescribe(), 1 ) ) ;
				m_StaExp3.SetWindowText( CMyShellApp::StringChange( pMagic->GetDescribeEx(), 1 ) ) ;
				break ;
			case 3:
				m_Img4.InsertImage( SkillType, 0, m_nMagicIDType[i], false ) ;
				m_Img4.SetEnable( pMagic->IsEnable() ) ;
				m_StaDesc4.SetWindowText( CMyShellApp::StringChange( pMagic->GetDescribe(), 1 ) ) ;
				m_StaExp4.SetWindowText( CMyShellApp::StringChange( pMagic->GetDescribeEx(), 1 ) ) ;
				break ;
			case 4:
				m_Img5.InsertImage( SkillType, 0, m_nMagicIDType[i], false ) ;
				m_Img5.SetEnable( pMagic->IsEnable() ) ;
				m_StaDesc5.SetWindowText( CMyShellApp::StringChange( pMagic->GetDescribe(), 1 ) ) ;
				m_StaExp5.SetWindowText( CMyShellApp::StringChange( pMagic->GetDescribeEx(), 1 ) ) ;
				break ;
			case 5:
				m_Img6.InsertImage( SkillType, 0, m_nMagicIDType[i], false ) ;
				m_Img6.SetEnable( pMagic->IsEnable() ) ;
				m_StaDesc6.SetWindowText( CMyShellApp::StringChange( pMagic->GetDescribe(), 1 ) ) ;
				m_StaExp6.SetWindowText( CMyShellApp::StringChange( pMagic->GetDescribeEx(), 1 ) ) ;
				break ;
			case 6:
				m_Img7.InsertImage( SkillType, 0, m_nMagicIDType[i], false ) ;
				m_Img1.SetEnable( pMagic->IsEnable() ) ;
				m_StaDesc7.SetWindowText( CMyShellApp::StringChange( pMagic->GetDescribe(), 1 ) ) ;
				m_StaExp7.SetWindowText( CMyShellApp::StringChange( pMagic->GetDescribeEx(), 1 ) ) ;
				break ;
			}
		}
	}
}

void CDlgSkill::SetMagicExp()
{
	if ( m_ChkLife.GetCheckValue() )
		return ;

	int nAmount = ( g_objHero.GetMagicAmount() > m_nCurIndex + AMOUNT_SKILL_PAGE ) ? m_nCurIndex + AMOUNT_SKILL_PAGE : g_objHero.GetMagicAmount();

	for ( int i = m_nCurIndex; i < nAmount; i++ )
	{
		CMagic* pMagic = g_objHero.GetMagicByIndex(i) ;
		if ( pMagic != NULL )
		{
			char strExp[64] ;
			if ( m_btLifeMode == 1 )
				sprintf( strExp, "%s Lv%d %d/%d", pMagic->GetName(), pMagic->GetLevel(), pMagic->GetExp(), pMagic->GetNextLevelExp() ) ;
			else
				sprintf( strExp, "%s %s %d/%d", pMagic->GetName(), g_objGameDataSet.GetStr( pMagic->GetLevel() + 10590 ), pMagic->GetExp(), pMagic->GetNextLevelExp() ) ;

			switch ( i - m_nCurIndex )
			{
			case 0:
				m_StaName1.SetWindowText( strExp ) ;
				break ;
			case 1:
				m_StaName2.SetWindowText( strExp ) ;
				break ;
			case 2:
				m_StaName3.SetWindowText( strExp ) ;
				break ;
			case 3:
				m_StaName4.SetWindowText( strExp ) ;
				break ;
			case 4:
				m_StaName5.SetWindowText( strExp ) ;
				break ;
			case 5:
				m_StaName6.SetWindowText( strExp ) ;
				break ;
			case 6:
				m_StaName7.SetWindowText( strExp ) ;
				break ;
			}
		}
	}
}

void CDlgSkill::ClearMagicSkill()
{
	m_Img1.RemoveImage() ;
	m_Img2.RemoveImage() ;
	m_Img3.RemoveImage() ;
	m_Img4.RemoveImage() ;
	m_Img5.RemoveImage() ;
	m_Img6.RemoveImage() ;
	m_Img7.RemoveImage() ;

	m_StaName7.SetWindowText( NULL ) ;
	m_StaName6.SetWindowText( NULL ) ;
	m_StaName5.SetWindowText( NULL ) ;
	m_StaName4.SetWindowText( NULL ) ;
	m_StaName3.SetWindowText( NULL ) ;
	m_StaName2.SetWindowText( NULL ) ;
	m_StaName1.SetWindowText( NULL ) ;
	m_StaExp7.SetWindowText( NULL ) ;
	m_StaExp6.SetWindowText( NULL ) ;
	m_StaExp5.SetWindowText( NULL ) ;
	m_StaExp4.SetWindowText( NULL ) ;
	m_StaExp3.SetWindowText( NULL ) ;
	m_StaExp2.SetWindowText( NULL ) ;
	m_StaExp1.SetWindowText( NULL ) ;
	m_StaDesc7.SetWindowText( NULL ) ;
	m_StaDesc6.SetWindowText( NULL ) ;
	m_StaDesc5.SetWindowText( NULL ) ;
	m_StaDesc4.SetWindowText( NULL ) ;
	m_StaDesc3.SetWindowText( NULL ) ;
	m_StaDesc2.SetWindowText( NULL ) ;
	m_StaDesc1.SetWindowText( NULL ) ;
}

void CDlgSkill::OnSkillBtnClose()
{
	DXPlaySound ( "Sound/delete.wav" ) ;
	CDlgSkill::EnableWindow( false ) ;
}

void CDlgSkill::OnSkillChkPro()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
	m_ChkPro.SetCheckValue( 1 ) ;
	m_ChkLife.SetCheckValue( 0 ) ;
	m_ChkOther.SetCheckValue( 0 ) ;
	CDlgSkill::SetMagicSkill() ;
	CDlgSkill::SetMagicExp() ;
	m_btLifeMode = 0 ;
}

void CDlgSkill::OnSkillChkLife()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
	m_ChkPro.SetCheckValue( 0 ) ;
	m_ChkLife.SetCheckValue( 1 ) ;
	m_ChkOther.SetCheckValue( 0 ) ;
	CDlgSkill::ClearMagicSkill() ;
	m_nCurIndex = 0 ;
	m_btLifeMode = 1 ;
}

void CDlgSkill::OnSkillChkOther()
{
	m_ChkPro.SetCheckValue( 0 ) ;
	m_ChkLife.SetCheckValue( 0 ) ;
	m_ChkOther.SetCheckValue( 1 ) ;
	CDlgSkill::ClearMagicSkill() ;
	m_nCurIndex = 0 ;
}

void CDlgSkill::OnSkillBtnDown()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
	if ( g_objHero.GetMagicAmount() > m_nCurIndex + AMOUNT_SKILL_PAGE )
	{
		m_nCurIndex += AMOUNT_SKILL_PAGE ;
		CDlgSkill::SetMagicSkill() ;
		CDlgSkill::SetMagicExp() ;
	}
}

void CDlgSkill::OnSkillBtnUp()
{
	DXPlaySound ( "Sound/pagelayout.wav" ) ;
	if ( m_nCurIndex > 0 )
	{
		m_nCurIndex -= AMOUNT_SKILL_PAGE ;
		CDlgSkill::SetMagicSkill() ;
		CDlgSkill::SetMagicExp() ;
	}
}

void CDlgSkill::OnSkillImg1()
{
	if ( m_Img1.GetImageLoadState() )
		CDlgSkill::GetParent()->PostMessage( WM_MY_MESSAGE, ON_MAGIC_CHOOSE, m_nMagicIDType[m_nCurIndex] ) ;
}

void CDlgSkill::OnSkillImg2()
{
	if ( m_Img2.GetImageLoadState() )
		CDlgSkill::GetParent()->PostMessage( WM_MY_MESSAGE, ON_MAGIC_CHOOSE, m_nMagicIDType[m_nCurIndex + 1] ) ;
}

void CDlgSkill::OnSkillImg3()
{
	if ( m_Img3.GetImageLoadState() )
		CDlgSkill::GetParent()->PostMessage( WM_MY_MESSAGE, ON_MAGIC_CHOOSE, m_nMagicIDType[m_nCurIndex + 2] ) ;
}

void CDlgSkill::OnSkillImg4()
{
	if ( m_Img4.GetImageLoadState() )
		CDlgSkill::GetParent()->PostMessage( WM_MY_MESSAGE, ON_MAGIC_CHOOSE, m_nMagicIDType[m_nCurIndex + 3] ) ;
}

void CDlgSkill::OnSkillImg5()
{
	if ( m_Img5.GetImageLoadState() )
		CDlgSkill::GetParent()->PostMessage( WM_MY_MESSAGE, ON_MAGIC_CHOOSE, m_nMagicIDType[m_nCurIndex + 4] ) ;
}

void CDlgSkill::OnSkillImg6()
{
	if ( m_Img6.GetImageLoadState() )
		CDlgSkill::GetParent()->PostMessage( WM_MY_MESSAGE, ON_MAGIC_CHOOSE, m_nMagicIDType[m_nCurIndex + 5] ) ;
}

void CDlgSkill::OnSkillImg7()
{
	if ( m_Img7.GetImageLoadState() )
		CDlgSkill::GetParent()->PostMessage( WM_MY_MESSAGE, ON_MAGIC_CHOOSE, m_nMagicIDType[m_nCurIndex + 6] ) ;
}

void CDlgSkill::OnSkillBtnHelp()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	CDlgSkill::GetParent()->PostMessage( WM_MY_MESSAGE, ON_HELPDLG_SHOW, DLG_SKILL ) ;
}
