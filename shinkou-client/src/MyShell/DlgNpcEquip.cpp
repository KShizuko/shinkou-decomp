#include "stdafx.h"
#include "myshell.h"
#include "DlgNpcEquip.h"

#include "Hero.h"
#include "GamePlayerSet.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgNpcEquip::CDlgNpcEquip(CWnd* pParent )
	: CDialog(CDlgNpcEquip::IDD, pParent)
{
	m_bShow = false ;
	m_Pnt = CPoint ( 0, 0 ) ;
	m_fFrameStep = 0.0f ;
	m_nFrameMode = 0 ;
	m_nPntX = 0 ;
	m_nMouseMovePosition = 0 ;
}


void CDlgNpcEquip::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STA_TITLE, m_StaTitle);
	DDX_Control(pDX, IDC_STA_NAME, m_StaName);
	DDX_Control(pDX, IDC_STA_DUKE, m_StaDuke);
	DDX_Control(pDX, IDC_IMG_HEADB, m_ImgFace);
	DDX_Control(pDX, IDC_IMG_SHOE, m_ImgShoe);
	DDX_Control(pDX, IDC_IMG_RWEAPON, m_ImgWeapon);
	DDX_Control(pDX, IDC_IMG_PET, m_ImgMount);
	DDX_Control(pDX, IDC_IMG_OTHER, m_ImgOther);
	DDX_Control(pDX, IDC_IMG_NUMEN, m_ImgNumen);
	DDX_Control(pDX, IDC_IMG_NECK, m_ImgNeck);
	DDX_Control(pDX, IDC_IMG_LWEAPON, m_ImgLWeapon);
	DDX_Control(pDX, IDC_IMG_HEAD, m_ImgHead);
	DDX_Control(pDX, IDC_IMG_GEAR, m_ImgGear);
	DDX_Control(pDX, IDC_IMG_BODY, m_ImgBody);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgNpcEquip, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnNpcequipClose)
END_MESSAGE_MAP()

LRESULT CDlgNpcEquip::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		m_bShow = wParam ;
		if ( wParam == false )
		{
			DXPlaySound ( "Sound/close.wav" ) ;
			CDlgNpcEquip::GetParent()->PostMessage( WM_MY_MESSAGE, ON_RSIDEDLG_CLOSE ) ;
		}
		else
		{
			DXPlaySound ( "Sound/open.wav" ) ;
			m_dwLastShowTime = TimeGet() ;
			m_nFrameMode = 1 ;
			CRect rect ;
			CDlgNpcEquip::GetWindowRect( rect ) ;
			m_nPntX = _SCR_WIDTH;
			CDlgNpcEquip::GetParent()->PostMessage( WM_MY_MESSAGE, ON_RSIDEDLG_OPEN ) ;
		}
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
			return true ;
		else if (wParam == 2)
		{
			return true;
		}
	}
	else if ( message == WM_MY_MESSAGE )
	{
		if ( wParam == ON_MSGDLG_IMAGE )
		{
			m_nMouseMovePosition = lParam ;
			CDlgNpcEquip::GetParent()->PostMessage( WM_MY_MESSAGE, ON_MSGDLG_GOODS, DLG_NPCEQUIP ) ;
		}
	}

	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgNpcEquip::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush;
}

BOOL CDlgNpcEquip::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgNpcEquip::GetWindowRect ( rect ) ;
	m_fFrameStep = ( float ) rect.Width () * 0.05f ;

	m_BtnClose.Init ( rect.left, rect.top, "Button540" ) ;

	m_ImgShoe.Init ( rect.left, rect.top, NULL, NPCITEM_IMAGE );
	m_ImgShoe.SetItemPos( ITEMPOSITION_SHOES ) ;
	m_ImgWeapon.Init ( rect.left, rect.top, NULL, NPCITEM_IMAGE );
	m_ImgWeapon.SetItemPos( ITEMPOSITION_WEAPONR ) ;
	m_ImgMount.Init ( rect.left, rect.top, NULL, NPCITEM_IMAGE );
	m_ImgMount.SetItemPos( ITEMPOSITION_MOUNT ) ;
	m_ImgOther.Init ( rect.left, rect.top, NULL, NPCITEM_IMAGE );
	m_ImgOther.SetItemPos( ITEMPOSITION_TREASURE ) ;
	m_ImgNumen.Init ( rect.left, rect.top, NULL, NPCITEM_IMAGE );
	m_ImgNumen.SetItemPos( ITEMPOSITION_SPRITE ) ;
	m_ImgNeck.Init ( rect.left, rect.top, NULL, NPCITEM_IMAGE );
	m_ImgNeck.SetItemPos( ITEMPOSITION_NECKLACE ) ;
	m_ImgLWeapon.Init ( rect.left, rect.top, NULL, NPCITEM_IMAGE );
	m_ImgLWeapon.SetItemPos( ITEMPOSITION_WEAPONL ) ;
	m_ImgHead.Init ( rect.left, rect.top, NULL, NPCITEM_IMAGE );
	m_ImgHead.SetItemPos( ITEMPOSITION_HELMET ) ;
	m_ImgGear.Init ( rect.left, rect.top, NULL, NPCITEM_IMAGE );
	m_ImgGear.SetItemPos( ITEMPOSITION_RINGR ) ;
	m_ImgBody.Init ( rect.left, rect.top, NULL, NPCITEM_IMAGE );
	m_ImgBody.SetItemPos( ITEMPOSITION_ARMOR ) ;
	m_ImgFace.Init ( rect.left, rect.top, NULL, FACE_IMAGE );

	m_StaTitle.Init(rect.left, rect.top);
	m_StaName.Init(rect.left, rect.top);
	m_StaDuke.Init(rect.left, rect.top);
	return TRUE;
}

void CDlgNpcEquip::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_nPntX = x ;
	m_Pnt.y = y ;

}

void CDlgNpcEquip::Show()
{
	if ( m_bShow )
	{
		if ( m_nFrameMode != 0 )
		{
			if ( TimeGet() - m_dwLastShowTime <= 300 )
			{
				m_Pnt.x = m_nPntX - ( TimeGet() - m_dwLastShowTime ) / 15 * m_fFrameStep;
			}
			else
			{
				CRect rect ;
				CDlgNpcEquip::GetWindowRect( rect ) ;
				m_Pnt.x = _SCR_WIDTH -  rect.Width() ;
				m_nFrameMode = 0 ;
			}
		}

		CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
													  "Dialog42",
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y );
		else
			return ;

		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_ImgShoe.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgWeapon.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgMount.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgOther.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgNumen.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgNeck.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgLWeapon.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgHead.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgGear.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgBody.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgFace.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_StaTitle.Show(m_Pnt.x, m_Pnt.y );
		m_StaName.Show(m_Pnt.x, m_Pnt.y );
		m_StaDuke.Show(m_Pnt.x, m_Pnt.y );
	}
}

void CDlgNpcEquip::SetNpcEquip()
{
	CItem* pItem = NULL;

	m_ImgShoe.RemoveImage() ;
	pItem = g_objHero.m_objPlayerDummy.GetEquipment( ITEMPOSITION_SHOES ) ;
	if ( pItem != NULL )
		m_ImgShoe.InsertImage( NULL, pItem->GetID() );

	m_ImgWeapon.RemoveImage() ;
	pItem = g_objHero.m_objPlayerDummy.GetEquipment( ITEMPOSITION_WEAPONR ) ;
	if ( pItem != NULL )
		m_ImgWeapon.InsertImage( NULL, pItem->GetID() );

	m_ImgMount.RemoveImage() ;
	pItem = g_objHero.m_objPlayerDummy.GetEquipment( ITEMPOSITION_MOUNT ) ;
	if ( pItem != NULL )
		m_ImgMount.InsertImage( NULL, pItem->GetID() );

	m_ImgOther.RemoveImage() ;
	pItem = g_objHero.m_objPlayerDummy.GetEquipment( ITEMPOSITION_TREASURE ) ;
	if ( pItem != NULL )
		m_ImgOther.InsertImage( NULL, pItem->GetID() );

	m_ImgNumen.RemoveImage() ;
	pItem = g_objHero.m_objPlayerDummy.GetEquipment( ITEMPOSITION_SPRITE ) ;
	if ( pItem != NULL )
		m_ImgNumen.InsertImage( NULL, pItem->GetID() );

	m_ImgNeck.RemoveImage() ;
	pItem = g_objHero.m_objPlayerDummy.GetEquipment( ITEMPOSITION_NECKLACE ) ;
	if ( pItem != NULL )
		m_ImgNeck.InsertImage( NULL, pItem->GetID() );

	m_ImgLWeapon.RemoveImage() ;
	pItem = g_objHero.m_objPlayerDummy.GetEquipment( ITEMPOSITION_WEAPONL ) ;
	if ( pItem != NULL )
		m_ImgLWeapon.InsertImage( NULL, pItem->GetID() );

	m_ImgHead.RemoveImage() ;
	pItem = g_objHero.m_objPlayerDummy.GetEquipment( ITEMPOSITION_HELMET ) ;
	if ( pItem != NULL )
		m_ImgHead.InsertImage( NULL, pItem->GetID() );

	m_ImgGear.RemoveImage() ;
	pItem = g_objHero.m_objPlayerDummy.GetEquipment( ITEMPOSITION_RINGR ) ;
	if ( pItem != NULL )
		m_ImgGear.InsertImage( NULL, pItem->GetID() );

	m_ImgBody.RemoveImage() ;
	pItem = g_objHero.m_objPlayerDummy.GetEquipment( ITEMPOSITION_ARMOR ) ;
	if ( pItem != NULL )
		m_ImgBody.InsertImage( NULL, pItem->GetID() );
}

void CDlgNpcEquip::SetNpcInfo()
{
	m_ImgFace.RemoveImage() ;
	m_StaTitle.SetWindowText ( NULL ) ;
	m_StaName.SetWindowText ( NULL ) ;
	m_StaDuke.SetWindowText ( NULL ) ;
	CPlayer* pPlayer = g_objPlayerSet.GetFocusPlayer ( 0 ) ;
	if ( pPlayer != NULL )
	{
		m_ImgFace.InsertImage ( NULL, pPlayer->GetFace (), pPlayer->GetLook () ) ;
		m_StaName.SetWindowText ( pPlayer->GetName () ) ;
		m_StaDuke.SetWindowText ( pPlayer->GetNobilityTitle () ) ;
	}
}

int CDlgNpcEquip::GetMouseMovePosition()
{
	return m_nMouseMovePosition ;
}



void CDlgNpcEquip::OnNpcequipClose()
{
	DXPlaySound("Sound/delete.wav");
	CDlgNpcEquip::EnableWindow ( false ) ;
}