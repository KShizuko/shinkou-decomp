#include "stdafx.h"
#include "MyShell.h"
#include "DlgMpcGoods.h"

#include "Hero.h"
#include "GameMsg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int		MPCGOODS_PAGE_AMOUNT = 28 ;

CDlgMpcGoods::CDlgMpcGoods(CWnd* pParent )
	: CDialog(CDlgMpcGoods::IDD, pParent)
{
	m_bShow = false ;
	m_Pnt = CPoint ( 0, 0 ) ;
	m_fFrameStep = 0.0f ;
	m_nFrameMode = 0 ;
	m_nPntX = 0 ;
	m_nPickUpItemID = 0 ;
	m_PickUpMousePnt = CPoint ( 0, 0 ) ;
	m_nPickUpItemPosition = 0 ;
	m_btCurPage = 0 ;
}


void CDlgMpcGoods::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MPCGOODS_STA_DEF, m_StaDef);
	DDX_Control(pDX, IDC_MPCGOODS_STA_ATK, m_StaAtk);
	DDX_Control(pDX, IDC_MPCGOODS_STA_MANA, m_StaMana);
	DDX_Control(pDX, IDC_MPCGOODS_STA_LIFE, m_StaLife);
	DDX_Control(pDX, IDC_MPCGOODS_STA_MAGICDEF, m_StaMagicDef);
	DDX_Control(pDX, IDC_MPCGOODS_STA_MAGICATK, m_StaMagicAtk);
	DDX_Control(pDX, IDC_MPCGOODS_CHK_PAGE3, m_ChkPage3);
	DDX_Control(pDX, IDC_MPCGOODS_CHK_PAGE2, m_ChkPage2);
	DDX_Control(pDX, IDC_MPCGOODS_CHK_PAGE1, m_ChkPage1);
	DDX_Control(pDX, IDC_MPCGOODS_STA_HEAVY, m_MpcGoodsHeavySta);
	DDX_Control(pDX, IDC_MPCGOODS_GOODBOX, m_MpcGoodsGri);
	DDX_Control(pDX, IDC_MPCGOODS_STA_MONEY, m_MpcGoodsMoneySta);
	DDX_Control(pDX, IDC_MPCGOODS_BTN_CLOSE, m_MpcGoodsCloseBtn);
	DDX_Control(pDX, IDC_MPCGOODS_BTN_MONEY, m_MpcGoodsMoneyBtn);
	DDX_Control(pDX, IDC_BTN_HELP, m_BtnHelp);
	DDX_Control(pDX, IDC_MPCGOODS_IMG_SHOE, m_ImgShoe);
	DDX_Control(pDX, IDC_MPCGOODS_IMG_RWEAPON, m_ImgRWeapon);
	DDX_Control(pDX, IDC_MPCGOODS_IMG_MOUNT, m_ImgMount);
	DDX_Control(pDX, IDC_MPCGOODS_IMG_OTHER, m_ImgOther);
	DDX_Control(pDX, IDC_MPCGOODS_IMG_SPRITE, m_ImgSprite);
	DDX_Control(pDX, IDC_MPCGOODS_IMG_NECK, m_ImgNeck);
	DDX_Control(pDX, IDC_MPCGOODS_IMG_LWEAPON, m_ImgLWeapon);
	DDX_Control(pDX, IDC_MPCGOODS_IMG_HEAD, m_ImgHead);
	DDX_Control(pDX, IDC_MPCGOODS_IMG_RING, m_ImgRing);
	DDX_Control(pDX, IDC_MPCGOODS_IMG_BODY, m_ImgBody);
}

BEGIN_MESSAGE_MAP(CDlgMpcGoods, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_MPCGOODS_BTN_CLOSE, OnMpcgoodsBtnClose)
	ON_BN_CLICKED(IDC_MPCGOODS_BTN_MONEY, OnMpcgoodsBtnMoney)
	ON_BN_CLICKED(IDC_BTN_HELP, OnBtnHelp)
	ON_BN_CLICKED(IDC_MPCGOODS_CHK_PAGE1, OnChkPage1)
	ON_BN_CLICKED(IDC_MPCGOODS_CHK_PAGE2, OnChkPage2)
	ON_BN_CLICKED(IDC_MPCGOODS_CHK_PAGE3, OnChkPage3)
END_MESSAGE_MAP()

LRESULT CDlgMpcGoods::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		m_bShow = wParam ;
		if ( !wParam )
		{
			DXPlaySound ( "Sound/close.wav" ) ;
			CDlgMpcGoods::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_RSIDEDLG_CLOSE ) ;
			if ( m_DlgBag.m_bShow )
				m_DlgBag.EnableWindow ( false ) ;
		}
		else
		{
			DXPlaySound ( "Sound/open.wav" ) ;
			m_dwLastShowTime = TimeGet () ;
			CRect rect ;
			CDlgMpcGoods::GetWindowRect ( rect ) ;
			m_nFrameMode = 1 ;
			m_nPntX = _SCR_WIDTH ;
			CDlgMpcGoods::FlashEquip () ;
			CDlgMpcGoods::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_RSIDEDLG_OPEN ) ;
		}
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 )
			return true ;
	}
	else if ( message == WM_MY_MESSAGE )
	{
		switch ( wParam )
		{
		case WM_LBUTTONDOWN:
			if ( m_nPickUpItemID != -1 )
			{
				if ( !g_objHero.TryItem ( m_nPickUpItemID, lParam ) )
					return true ;
				CDlgMpcGoods::HeroEquipItem ( lParam ) ;
			}
			else
			{
				CDlgMpcGoods::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_ICON_DROP, DLG_ALL ) ;
				CDlgMpcGoods::FlashEquip () ;
			}
			break ;
		case ON_MSGDLG_IMAGE:
			m_nMouseMovePosition = lParam ;
			CDlgMpcGoods::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSGDLG_GOODS, DLG_EQUIP ) ;
			break ;
		case WM_LBUTTONDBLCLK:
			m_nPickUpItemPosition = lParam ;
			GetCursorPos ( &m_PickUpMousePnt ) ;
			CDlgMpcGoods::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_ICON_PICKUP, DLG_EQUIP ) ;
			m_nPickUpItemID = -1 ;
			break ;
		case WM_RBUTTONDOWN:
			g_objHero.UnequipItem ( lParam ) ;
			CDlgMpcGoods::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_ICON_DROP, DLG_ALL ) ;
			break ;
		case WM_RBUTTONDBLCLK:
			if ( m_nPickUpItemID != -1 )
			{
				if ( !g_objHero.TryItem ( m_nPickUpItemID, lParam ) )
					return true ;
				g_objHero.UnequipItem ( lParam ) ;
				CDlgMpcGoods::HeroEquipItem ( lParam ) ;
			}
			break ;
		}
	}

	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgMpcGoods::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush ;
}

BOOL CDlgMpcGoods::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgMpcGoods::GetWindowRect ( rect ) ;
	m_fFrameStep = ( float ) rect.Width () * 0.05f ;

	m_MpcGoodsGri.MoveWindow ( 9, 260, 237, 143, true ) ;
	m_MpcGoodsGri.Init ( rect.left, rect.top, 4, 7, DLG_MPCGOODS ) ;

	m_MpcGoodsMoneySta.Init( rect.left, rect.top, 0, 0 ) ;
	m_MpcGoodsHeavySta.Init( rect.left, rect.top, 0, 0 ) ;
	m_MpcGoodsMoneySta.SetFontColor( 0xffffff ) ;
	m_MpcGoodsHeavySta.SetFontColor( 0xffffff ) ;
	m_StaDef.Init( rect.left, rect.top, 0, 0 ) ;
	m_StaAtk.Init( rect.left, rect.top, 0, 0 ) ;
	m_StaMana.Init( rect.left, rect.top, 0, 0 ) ;
	m_StaLife.Init( rect.left, rect.top, 0, 0 ) ;
	m_StaMagicDef.Init( rect.left, rect.top, 0, 0 ) ;
	m_StaMagicAtk.Init( rect.left, rect.top, 0, 0 ) ;

	m_MpcGoodsCloseBtn.Init ( rect.left, rect.top, "Button540" ) ;
	m_MpcGoodsMoneyBtn.Init ( rect.left, rect.top, "Button120" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "Button4" ) ;

	m_ImgShoe.Init ( rect.left, rect.top, NULL, ITEM_IMAGE, -1 ) ;
	m_ImgShoe.SetItemPos ( 8 ) ;
	m_ImgRWeapon.Init ( rect.left, rect.top, NULL, ITEM_IMAGE, -1 ) ;
	m_ImgRWeapon.SetItemPos ( 4 ) ;
	m_ImgMount.Init ( rect.left, rect.top, NULL, ITEM_IMAGE, -1 ) ;
	m_ImgMount.SetItemPos ( 9 ) ;
	m_ImgOther.Init ( rect.left, rect.top, NULL, ITEM_IMAGE, -1 ) ;
	m_ImgOther.SetItemPos ( 7 ) ;
	m_ImgSprite.Init ( rect.left, rect.top, NULL, ITEM_IMAGE, -1 ) ;
	m_ImgSprite.SetItemPos ( 10 ) ;
	m_ImgNeck.Init ( rect.left, rect.top, NULL, ITEM_IMAGE, -1 ) ;
	m_ImgNeck.SetItemPos ( 2 ) ;
	m_ImgLWeapon.Init ( rect.left, rect.top, NULL, ITEM_IMAGE, -1 ) ;
	m_ImgLWeapon.SetItemPos ( 5 ) ;
	m_ImgHead.Init ( rect.left, rect.top, NULL, ITEM_IMAGE, -1 ) ;
	m_ImgHead.SetItemPos ( 1 ) ;
	m_ImgRing.Init ( rect.left, rect.top, NULL, ITEM_IMAGE, -1 ) ;
	m_ImgRing.SetItemPos ( 6 ) ;
	m_ImgBody.Init ( rect.left, rect.top, NULL, ITEM_IMAGE, -1 ) ;
	m_ImgBody.SetItemPos ( 3 ) ;

	m_ChkPage3.Init ( rect.left, rect.top, "Check122", 2 ) ;
	m_ChkPage2.Init ( rect.left, rect.top, "Check121", 2 ) ;
	m_ChkPage1.Init ( rect.left, rect.top, "Check120", 2 ) ;
	m_ChkPage1.SetCheckValue ( 1 ) ;

	m_DlgBag.Create ( IDD_DIALOG_BAG, CDlgMpcGoods::GetParent () ) ;
	CRect rectBag ;
	m_DlgBag.GetWindowRect ( rectBag ) ;
	m_DlgBag.MoveWindow ( 768, 480, rectBag.Width (), rectBag.Height (), true ) ;
	m_DlgBag.ShowWindow ( SW_SHOW ) ;
	m_DlgBag.EnableWindow ( false ) ;

	return TRUE;
}

void CDlgMpcGoods::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_nPntX = x ;
	m_Pnt.y = y ;
}

void CDlgMpcGoods::Show()
{
	if ( m_bShow )
	{
		if ( m_nFrameMode )
		{
			if ( TimeGet () - m_dwLastShowTime <= 300 )
			{
				float fPntX = ( float )m_nPntX ;
				m_Pnt.x = ( int )( fPntX - ( TimeGet () - m_dwLastShowTime ) / 15 * m_fFrameStep ) ;
			}
			else
			{
				CRect rect ;
				CDlgMpcGoods::GetWindowRect ( rect ) ;
				m_Pnt.x = _SCR_WIDTH - rect.right + rect.left ;
				m_nFrameMode = 0 ;
			}
		}
		CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
													  "Dialog12",
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni == NULL )
			return ;
		ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

		m_MpcGoodsGri.Show ( m_Pnt.x, m_Pnt.y ) ;

		static DWORD dwShowTimes = 0 ;
		if ( ( BYTE )( ++dwShowTimes & 0x1f ) == 1 )
		{
			char szMsg[256] = "" ;
			sprintf ( szMsg, "%u", g_objHero.GetMoney () ) ;
			m_MpcGoodsMoneySta.SetWindowText ( szMsg ) ;
			sprintf ( szMsg, "%d/%d", g_objHero.GetItemTotalWeight (), g_objHero.GetCarryingCapacity () ) ;
			m_MpcGoodsHeavySta.SetWindowText ( szMsg ) ;
		}
		m_MpcGoodsMoneySta.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MpcGoodsHeavySta.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaDef.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaAtk.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaMana.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaLife.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaMagicDef.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaMagicAtk.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_MpcGoodsCloseBtn.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MpcGoodsMoneyBtn.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_ImgShoe.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgRWeapon.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgMount.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgOther.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgSprite.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgNeck.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgLWeapon.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgHead.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgRing.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgBody.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_ChkPage2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkPage1.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_DlgBag.Show () ;
	}
}

void CDlgMpcGoods::SetGridContain()
{
	m_MpcGoodsGri.RemoveIcon ( 0, 0, true ) ;

	char strText[32] ;
	itoa ( g_objHero.GetMoney (), strText, 10 ) ;
	m_MpcGoodsMoneySta.SetWindowText ( strText ) ;
	sprintf ( strText, "%d/%d", g_objHero.GetItemTotalWeight (), g_objHero.GetCarryingCapacity () ) ;
	m_MpcGoodsHeavySta.SetWindowText ( strText ) ;

	int nItemAmount = g_objHero.GetItemAmount () ;
	if ( nItemAmount <= m_btCurPage * MPCGOODS_PAGE_AMOUNT )
		return ;
	int nAmount ;
	if ( nItemAmount > ( m_btCurPage + 1 ) * MPCGOODS_PAGE_AMOUNT )
		nAmount = MPCGOODS_PAGE_AMOUNT ;
	else
		nAmount = nItemAmount - m_btCurPage * MPCGOODS_PAGE_AMOUNT ;
	for ( int i = 0; i < nAmount; i++ )
	{
		CItem* pItem = g_objHero.GetItemByIndex ( m_btCurPage * MPCGOODS_PAGE_AMOUNT + i ) ;
		if ( pItem != NULL )
		{
			int nIndex = m_MpcGoodsGri.InsertIcon ( 1, 1, pItem->GetTypeID (), m_btCurPage * MPCGOODS_PAGE_AMOUNT + i, ICON_TYPE_ITEM, true ) ;
			m_MpcGoodsGri.SetIconRealID ( nIndex, pItem->GetID () ) ;
		}
	}
}

void CDlgMpcGoods::OnMpcgoodsBtnClose()
{
	DXPlaySound ( "Sound/delete.wav" ) ;
	CDlgMpcGoods::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MPCGOODS_CLOSE ) ;
}

void CDlgMpcGoods::OnMpcgoodsBtnMoney()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	CDlgMpcGoods::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MPCGOODS_MONEYDROP ) ;
}

void CDlgMpcGoods::OnBtnHelp()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	CDlgMpcGoods::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_HELPDLG_SHOW, DLG_MPCGOODS ) ;
}

#define SHINKOU_FLASH_EQUIP( image, position )	\
	{	\
		image.RemoveImage () ;	\
		CItem* pItem = g_objHero.GetEquipment ( position ) ;	\
		if ( pItem != NULL )	\
			image.InsertImage ( NULL, pItem->GetID (), 0, false, 0 ) ;	\
	}

void CDlgMpcGoods::FlashEquip()
{
	SHINKOU_FLASH_EQUIP ( m_ImgShoe, 8 ) ;
	SHINKOU_FLASH_EQUIP ( m_ImgRWeapon, 4 ) ;
	SHINKOU_FLASH_EQUIP ( m_ImgMount, 9 ) ;
	SHINKOU_FLASH_EQUIP ( m_ImgOther, 7 ) ;
	SHINKOU_FLASH_EQUIP ( m_ImgSprite, 10 ) ;
	SHINKOU_FLASH_EQUIP ( m_ImgNeck, 2 ) ;
	SHINKOU_FLASH_EQUIP ( m_ImgLWeapon, 5 ) ;
	SHINKOU_FLASH_EQUIP ( m_ImgHead, 1 ) ;
	SHINKOU_FLASH_EQUIP ( m_ImgRing, 6 ) ;
	SHINKOU_FLASH_EQUIP ( m_ImgBody, 3 ) ;

	char strText[32] ;
	if ( g_objHero.GetAdditionAtk () > 0 )
		sprintf ( strText, "%d-%d +%d", g_objHero.GetMinAtk (), g_objHero.GetMaxAtk (), g_objHero.GetAdditionAtk () ) ;
	else
		sprintf ( strText, "%d-%d", g_objHero.GetMinAtk (), g_objHero.GetMaxAtk () ) ;
	m_StaAtk.SetWindowText ( strText ) ;

	if ( g_objHero.GetAdditionDef () > 0 )
		sprintf ( strText, "%d +%d", g_objHero.GetDef (), g_objHero.GetAdditionDef () ) ;
	else
		itoa ( g_objHero.GetDef (), strText, 10 ) ;
	m_StaDef.SetWindowText ( strText ) ;

	if ( g_objHero.GetAdditionMAtk () > 0 )
		sprintf ( strText, "%d-%d +%d", g_objHero.GetMinMagicAtk (), g_objHero.GetMaxMagicAtk (), g_objHero.GetAdditionMAtk () ) ;
	else
		sprintf ( strText, "%d-%d", g_objHero.GetMinMagicAtk (), g_objHero.GetMaxMagicAtk () ) ;
	m_StaMagicAtk.SetWindowText ( strText ) ;

	if ( g_objHero.GetAdditionMDef () > 0 )
		sprintf ( strText, "%d +%d", g_objHero.GetMagicDef (), g_objHero.GetAdditionMDef () ) ;
	else
		sprintf ( strText, "%d", g_objHero.GetMagicDef () ) ;
	m_StaMagicDef.SetWindowText ( strText ) ;

	itoa ( g_objHero.GetMaxLife (), strText, 10 ) ;
	m_StaLife.SetWindowText ( strText ) ;
	itoa ( g_objHero.GetMaxMana (), strText, 10 ) ;
	m_StaMana.SetWindowText ( strText ) ;
}

void CDlgMpcGoods::HeroEquipItem( int nPosition )
{
	CItem* pItem = g_objHero.GetItem ( m_nPickUpItemID ) ;
	if ( pItem != NULL )
	{
		switch ( pItem->GetSort () )
		{
		case 4:
		case 5:
			DXPlaySound ( "Sound/equipweapon.wav" ) ;
			break ;
		case 1:
		case 3:
		case 6:
		case 8:
			DXPlaySound ( "Sound/equiploricae.wav" ) ;
			break ;
		case 2:
		case 7:
			DXPlaySound ( "Sound/equipaccouterment.wav" ) ;
			break ;
		default:
			break ;
		}
	}
	if ( !g_objHero.EquipItem ( nPosition, m_nPickUpItemID ) )
		g_objGameMsg.AddMsg ( g_objGameDataSet.GetStr ( 10659 ), 2005, 0xFF0000, 0, false ) ;
	g_bPickUp = false ;
	m_nPickUpItemID = 0 ;
	CDlgMpcGoods::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_ICON_DROP, DLG_ALL ) ;
}

#define SHINKOU_GOODS_PAGE( btPage )	\
	DXPlaySound ( "Sound/pagelayout.wav" ) ;	\
	if ( g_bPickUp )	\
	{	\
		g_objGameMsg.AddMsg ( "请先取下拾取的物品！", 2005, 0xFF0000, 0, false ) ;	\
		CDlgMpcGoods::SetPageCheck ( btPage, 0 ) ;	\
		CDlgMpcGoods::SetPageCheck ( m_btCurPage, 1 ) ;	\
		return ;	\
	}	\
	if ( m_btCurPage != btPage )	\
	{	\
		CDlgMpcGoods::SetPageCheck ( m_btCurPage, 0 ) ;	\
		m_btCurPage = btPage ;	\
		CDlgMpcGoods::SetPageCheck ( btPage, 1 ) ;	\
		CDlgMpcGoods::SetGridContain () ;	\
	}	\
	else	\
		CDlgMpcGoods::SetPageCheck ( btPage, 1 ) ;

void CDlgMpcGoods::OnChkPage1()
{
	SHINKOU_GOODS_PAGE ( 0 ) ;
}

void CDlgMpcGoods::OnChkPage2()
{
	SHINKOU_GOODS_PAGE ( 1 ) ;
}

void CDlgMpcGoods::OnChkPage3()
{
	SHINKOU_GOODS_PAGE ( 2 ) ;
}

void CDlgMpcGoods::SetPageCheck( BYTE btPage, BYTE btValue )
{
	switch ( btPage )
	{
	case 0:
		m_ChkPage1.SetCheckValue ( btValue ) ;
		break ;
	case 1:
		m_ChkPage2.SetCheckValue ( btValue ) ;
		break ;
	case 2:
		m_ChkPage3.SetCheckValue ( btValue ) ;
		break ;
	}
}
