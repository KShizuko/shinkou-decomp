#include "stdafx.h"
#include "MyShell.h"
#include "DlgMain.h"
#include "GameMsg.h"

#include "Hero.h"
#include "3DGamemap.h"
#include "GameMsg.h"
#include <stdlib.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifdef _SOUND_DISABLE
	#define DXPlaySound
#endif

CDlgMain::CDlgMain(CWnd* pParent )
	: CDialog(CDlgMain::IDD, pParent)
{
	m_bItemAct = false ;
	m_bLevRead = false ;
	m_bFactionRead = false ;
	m_bCreate = false ;
	m_bLeftHide = false ;
	m_bUpHide = false ;
	m_uCurLDlgID = -1 ;
	m_uCurRDlgID = -1 ;
	m_uCurMDlgID = -1 ;
	m_btCurTip = 0xFF ;
	m_bNoMana = true ;
}


void CDlgMain::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_UP_HIDE, m_BtnUpHide);
	DDX_Control(pDX, IDC_BTN_LEFT_HIDE, m_BtnLeftHide);
	DDX_Control(pDX, IDC_CHK_RUN, m_RunChk);
	DDX_Control(pDX, IDC_CHK_PK, m_PkChk);
	DDX_Control(pDX, IDC_CHK_HEAD, m_HeadChk);
	DDX_Control(pDX, IDC_CHK_EQUIP, m_StandChk);
	DDX_Control(pDX, IDC_MAIN_GOODBOX, m_GoodBox);
	DDX_Control(pDX, IDC_MAIN_PK, m_EquipBtn);
	DDX_Control(pDX, IDC_MAIN_QUERY, m_QueryBtn);
	DDX_Control(pDX, IDC_MAIN_GOOD, m_GoodBtn);
	DDX_Control(pDX, IDC_MAIN_SETUP, m_SetupBtn);
	DDX_Control(pDX, IDC_MAIN_ACT, m_ActBtn);
	DDX_Control(pDX, IDC_MAIN_CHAT, m_ChatBtn);
	DDX_Control(pDX, IDC_MAIN_GROUP, m_GroupBtn);
	DDX_Control(pDX, IDC_MAIN_FRIEND, m_FriendBtn);
	DDX_Control(pDX, IDC_MAIN_MAGIC, m_MagicImg);
}


BEGIN_MESSAGE_MAP(CDlgMain, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_MAIN_GOODBOX, OnMainGoodbox)
	ON_BN_CLICKED(IDC_MAIN_QUERY, OnMainQuery)
	ON_BN_CLICKED(IDC_MAIN_GOOD, OnMainGood)
	ON_BN_CLICKED(IDC_MAIN_SETUP, OnMainSetup)
	ON_BN_CLICKED(IDC_MAIN_ACT, OnMainAct)
	ON_BN_CLICKED(IDC_MAIN_CHAT, OnMainChat)
	ON_BN_CLICKED(IDC_MAIN_GROUP, OnMainGroup)
	ON_BN_CLICKED(IDC_MAIN_RUN, OnMainRun)
	ON_BN_CLICKED(IDC_MAIN_PK, OnMainGood)
	ON_BN_CLICKED(IDC_MAIN_MAP, OnMainMap)
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(IDC_MAIN_MAGIC, OnMainMagic)
	ON_BN_CLICKED(IDC_MAIN_FRIEND, OnMainFriend)
	ON_WM_LBUTTONDOWN()
	ON_BN_CLICKED(IDC_CHK_HEAD, OnChkHead)
	ON_BN_CLICKED(IDC_CHK_RUN, OnChkRun)
	ON_BN_CLICKED(IDC_CHK_EQUIP, OnMainStand)
	ON_BN_CLICKED(IDC_CHK_PK, OnChkPk)
	ON_BN_CLICKED(IDC_BTN_LEFT_HIDE, OnBtnLeftHide)
	ON_BN_CLICKED(IDC_BTN_UP_HIDE, OnBtnUpHide)
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
END_MESSAGE_MAP()

BOOL CDlgMain::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgMain::GetWindowRect ( rect ) ;

	CRect rectGrid ;
	m_GoodBox.GetWindowRect ( rectGrid ) ;
	m_GoodBox.MoveWindow ( rectGrid.left - rect.left + 1, rectGrid.top - rect.top, 287, 34, true ) ;
	m_GoodBox.Init ( rect.left, rect.top, 1, 8, DLG_MAIN ) ;

	m_QueryBtn.Init ( rect.left, rect.top, "Button40" ) ;
	m_FriendBtn.Init ( rect.left, rect.top, "Button41" ) ;
	m_GoodBtn.Init ( rect.left, rect.top, "Button42" ) ;
	m_SetupBtn.Init ( rect.left, rect.top, "Button43" ) ;
	m_ActBtn.Init ( rect.left, rect.top, "Button44" ) ;
	m_ChatBtn.Init ( rect.left, rect.top, "Button45" ) ;
	m_GroupBtn.Init ( rect.left, rect.top, "Button46" ) ;
	m_EquipBtn.Init ( rect.left, rect.top, "Button47" ) ;
	m_BtnUpHide.Init ( rect.left, rect.top, "Button415" ) ;
	m_BtnLeftHide.Init ( rect.left, rect.top, "Button416" ) ;

	m_RunChk.Init ( rect.left, rect.top, "Check40", 2 ) ;
	m_PkChk.Init ( rect.left, rect.top, "Check42", 4 ) ;
	m_HeadChk.Init ( rect.left, rect.top, "Check44", 2 ) ;
	m_StandChk.Init ( rect.left, rect.top, "Check41", 2 ) ;

	m_MagicImg.Init ( rect.left, rect.top, NULL, 5, -1 ) ;

	m_DlgLevWord.Create ( IDD_DIALOG_LEVWORD, CDlgMain::GetParent () ) ;
	m_DlgLevWord.GetWindowRect ( rect ) ;
	m_DlgLevWord.MoveWindow ( ( _SCR_WIDTH - rect.Width () ) / 2,
		( _SCR_HEIGHT - rect.Height () ) / 2, rect.Width (), rect.Height () ) ;

	m_DlgTalk.Create ( IDD_DIALOG_TALK, CDlgMain::GetParent () ) ;
	m_DlgTalk.GetWindowRect ( rect ) ;
	m_DlgTalk.MoveWindow ( 0, _SCR_HEIGHT - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgTalk.ShowWindow ( SW_SHOW ) ;
	m_DlgTalk.EnableWindow ( false ) ;
	m_DlgTalk.m_MenuTalk.GetWindowRect ( rect ) ;
	m_DlgTalk.m_MenuTalk.MoveWindow ( 0, _SCR_HEIGHT - rect.Height () - 40, rect.Width (), rect.Height () ) ;
	m_DlgTalk.m_MenuTalk.ShowWindow ( SW_SHOW ) ;
	m_DlgTalk.m_MenuTalk.EnableWindow ( false ) ;

	m_DlgQuery.Create ( IDD_DIALOG_QUERY, CDlgMain::GetParent () ) ;
	m_DlgQuery.GetWindowRect ( rect ) ;
	m_DlgQuery.MoveWindow ( 0, 128, rect.Width (), rect.Height () ) ;
	m_DlgQuery.ShowWindow ( SW_SHOW ) ;
	m_DlgQuery.EnableWindow ( false ) ;

	m_DlgContact.Create ( IDD_DIALOG_CONTACT, CDlgMain::GetParent () ) ;
	m_DlgContact.GetWindowRect ( rect ) ;
	m_DlgContact.MoveWindow ( _SCR_WIDTH - rect.Width (), 33, rect.Width (), rect.Height () ) ;
	m_DlgContact.ShowWindow ( SW_SHOW ) ;
	m_DlgContact.EnableWindow ( false ) ;

	m_DlgFriend.Create ( IDD_DIALOG_FRIEND, CDlgMain::GetParent () ) ;
	m_DlgFriend.GetWindowRect ( rect ) ;
	m_DlgFriend.MoveWindow ( _SCR_WIDTH - rect.Width (), 184, rect.Width (), rect.Height () ) ;
	m_DlgFriend.ShowWindow ( SW_SHOW ) ;
	m_DlgFriend.EnableWindow ( false ) ;

	m_DlgMagic.Create ( IDD_DIALOG_MAGIC, CDlgMain::GetParent () ) ;
	m_DlgXp.Create ( IDD_DIALOG_XP, CDlgMain::GetParent () ) ;
	m_DlgKongfu.Create ( IDD_DIALOG_KONGFU, CDlgMain::GetParent () ) ;

	m_DlgMpcGoods.Create ( IDD_DIALOG_MPCGOODS, CDlgMain::GetParent () ) ;
	m_DlgMpcGoods.GetWindowRect ( rect ) ;
	int nGoodsWidth = rect.Width () ;
	m_DlgMpcGoods.MoveWindow ( _SCR_WIDTH - rect.Width (), 33, rect.Width (), rect.Height () ) ;
	m_DlgMpcGoods.ShowWindow ( SW_SHOW ) ;
	m_DlgMpcGoods.EnableWindow ( false ) ;

	m_DlgTrade.Create ( IDD_DIALOG_TRADE, CDlgMain::GetParent () ) ;
	m_DlgTrade.GetWindowRect ( rect ) ;
	m_DlgTrade.MoveWindow ( _SCR_WIDTH - rect.Width () - nGoodsWidth, 0, rect.Width (), rect.Height () ) ;
	m_DlgTrade.ShowWindow ( SW_SHOW ) ;
	m_DlgTrade.EnableWindow ( false ) ;

	m_DlgSetup.Create ( IDD_DIALOG_SETUP, CDlgMain::GetParent () ) ;
	m_DlgSetup.GetWindowRect ( rect ) ;
	m_DlgSetup.MoveWindow ( ( _SCR_WIDTH - rect.Width () ) / 2,
		( _SCR_HEIGHT - rect.Height () ) / 2 - 76, rect.Width (), rect.Height () ) ;
	m_DlgSetup.ShowWindow ( SW_SHOW ) ;
	m_DlgSetup.EnableWindow ( false ) ;

	m_DlgNpcBuy.Create ( IDD_DIALOG_NPCBUY, CDlgMain::GetParent () ) ;
	m_DlgNpcBuy.GetWindowRect ( rect ) ;
	m_DlgNpcBuy.MoveWindow ( 356, 128, rect.Width (), rect.Height () ) ;
	m_DlgNpcBuy.ShowWindow ( SW_SHOW ) ;
	m_DlgNpcBuy.EnableWindow ( false ) ;

	m_DlgDepot.Create ( IDD_DIALOG_DEPOT, CDlgMain::GetParent () ) ;
	m_DlgDepot.GetWindowRect ( rect ) ;
	m_DlgDepot.MoveWindow ( 356, 128, rect.Width (), rect.Height () ) ;
	m_DlgDepot.ShowWindow ( SW_SHOW ) ;
	m_DlgDepot.EnableWindow ( false ) ;

	m_DlgMpcBooth.Create ( IDD_DIALOG_MPCBOOTH, CDlgMain::GetParent () ) ;
	m_DlgMpcBooth.GetWindowRect ( rect ) ;
	m_DlgMpcBooth.MoveWindow ( 356, 128, rect.Width (), rect.Height () ) ;
	m_DlgMpcBooth.ShowWindow ( SW_SHOW ) ;
	m_DlgMpcBooth.EnableWindow ( false ) ;

	m_DlgEmblemBuy.Create ( IDD_DIALOG_EMBLEMBUY, CDlgMain::GetParent () ) ;
	m_DlgEmblemBuy.GetWindowRect ( rect ) ;
	m_DlgEmblemBuy.MoveWindow ( 356, 128, rect.Width (), rect.Height () ) ;
	m_DlgEmblemBuy.ShowWindow ( SW_SHOW ) ;
	m_DlgEmblemBuy.EnableWindow ( false ) ;

	m_DlgQuest.Create ( IDD_DIALOG_QUEST, CDlgMain::GetParent () ) ;
	m_DlgQuest.GetWindowRect ( rect ) ;
	m_DlgQuest.MoveWindow ( _SCR_WIDTH - rect.Width (), 33, rect.Width (), rect.Height () ) ;
	m_DlgQuest.ShowWindow ( SW_SHOW ) ;
	m_DlgQuest.EnableWindow ( false ) ;

	m_DlgIdentify.Create ( IDD_DIALOG_IDENTIFY, CDlgMain::GetParent () ) ;
	m_DlgIdentify.GetWindowRect ( rect ) ;
	m_DlgIdentify.MoveWindow ( 356, 128, rect.Width (), rect.Height () ) ;
	m_DlgIdentify.ShowWindow ( SW_SHOW ) ;
	m_DlgIdentify.EnableWindow ( false ) ;

	m_DlgMountDye.Create ( IDD_DIALOG_FACTION, CDlgMain::GetParent () ) ;
	m_DlgMountDye.GetWindowRect ( rect ) ;
	m_DlgMountDye.MoveWindow ( 356, 128, rect.Width (), rect.Height () ) ;
	m_DlgMountDye.ShowWindow ( SW_SHOW ) ;
	m_DlgMountDye.EnableWindow ( false ) ;

	m_DlgGemRepair.Create ( IDD_DIALOG_KNIGHTAGE, CDlgMain::GetParent () ) ;
	m_DlgGemRepair.GetWindowRect ( rect ) ;
	m_DlgGemRepair.MoveWindow ( 356, 128, rect.Width (), rect.Height () ) ;
	m_DlgGemRepair.ShowWindow ( SW_SHOW ) ;
	m_DlgGemRepair.EnableWindow ( false ) ;

	m_DlgImprove.Create ( IDD_DIALOG_IMPROVE, CDlgMain::GetParent () ) ;
	m_DlgImprove.GetWindowRect ( rect ) ;
	m_DlgImprove.MoveWindow ( 356, 128, rect.Width (), rect.Height () ) ;
	m_DlgImprove.ShowWindow ( SW_SHOW ) ;
	m_DlgImprove.EnableWindow ( false ) ;

	m_DlgPk.Create ( IDD_DIALOG_PK, CDlgMain::GetParent () ) ;
	m_DlgPk.MoveWindow ( _SCR_WIDTH - 200, _SCR_HEIGHT - 98, 200, 50 ) ;

	m_DlgNpcFace.Create ( IDD_DIALOG_NPCFACE, CDlgMain::GetParent () ) ;
	m_DlgNpcFace.GetWindowRect ( rect ) ;
	m_DlgNpcFace.MoveWindow ( 0, 65, rect.Width (), rect.Height () ) ;

	m_DlgEmbed.Create ( IDD_DIALOG_EMBED, CDlgMain::GetParent () ) ;
	m_DlgEmbed.GetWindowRect ( rect ) ;
	m_DlgEmbed.MoveWindow ( 0, 65, rect.Width (), rect.Height () ) ;

	m_DlgEffigy.Create ( IDD_DIALOG_EFFIGY, CDlgMain::GetParent () ) ;
	m_DlgEffigy.GetWindowRect ( rect ) ;
	m_DlgEffigy.MoveWindow ( 0, 65, rect.Width (), rect.Height () ) ;

	m_DlgMsgSend.Create ( IDD_DIALOG_MSGSEND, CDlgMain::GetParent () ) ;
	m_DlgMsgSend.GetWindowRect ( rect ) ;
	m_DlgMsgSend.MoveWindow ( ( _SCR_WIDTH - rect.Width () ) / 2,
		( _SCR_HEIGHT - rect.Height () ) / 2, rect.Width (), rect.Height () ) ;
	m_DlgMsgSend.ShowWindow ( SW_SHOW ) ;
	m_DlgMsgSend.EnableWindow ( false ) ;

	m_DlgMsgReceive.Create ( IDD_DIALOG_MSGRECEIVE, CDlgMain::GetParent () ) ;
	m_DlgMsgReceive.GetWindowRect ( rect ) ;
	m_DlgMsgReceive.MoveWindow ( ( _SCR_WIDTH - rect.Width () ) / 2,
		( _SCR_HEIGHT - rect.Height () ) / 2, rect.Width (), rect.Height () ) ;
	m_DlgMsgReceive.ShowWindow ( SW_SHOW ) ;
	m_DlgMsgReceive.EnableWindow ( false ) ;

	m_DlgHawk.Create ( IDD_DIALOG_HAWK, CDlgMain::GetParent () ) ;
	m_DlgHawk.GetWindowRect ( rect ) ;
	m_DlgHawk.MoveWindow ( 0, ( _SCR_HEIGHT - rect.Height () ) / 2 + 80, rect.Width (), rect.Height () ) ;

	m_DlgLay.Create ( IDD_DIALOG_LAY, CDlgMain::GetParent () ) ;
	m_DlgLay.GetWindowRect ( rect ) ;
	m_DlgLay.MoveWindow ( 0, 65, rect.Width (), rect.Height () ) ;

	m_DlgOther.Create ( IDD_DIALOG_OTHER, CDlgMain::GetParent () ) ;
	m_DlgOther.GetWindowRect ( rect ) ;
	m_DlgOther.MoveWindow ( ( _SCR_WIDTH - rect.Width () ) / 2,
		( _SCR_HEIGHT - rect.Height () ) / 2, rect.Width (), rect.Height () ) ;

	m_DlgNpcEquip.Create ( IDD_DIALOG_NPCEQUIP, CDlgMain::GetParent () ) ;
	m_DlgNpcEquip.GetWindowRect ( rect ) ;
	m_DlgNpcEquip.MoveWindow ( _SCR_WIDTH - rect.Width (), 33, rect.Width (), rect.Height () ) ;
	m_DlgNpcEquip.ShowWindow ( SW_SHOW ) ;
	m_DlgNpcEquip.EnableWindow ( false ) ;

	m_DlgDice.Create ( IDD_DIALOG_DICE, CDlgMain::GetParent () ) ;
	m_DlgDice.GetWindowRect ( rect ) ;
	m_DlgDice.MoveWindow ( _SCR_WIDTH - rect.Width (), 0, rect.Width (), rect.Height () ) ;

	m_DlgDiceList.Create ( IDD_DIALOG_DICELIST, CDlgMain::GetParent () ) ;
	m_DlgDiceList.GetWindowRect ( rect ) ;
	m_DlgDiceList.MoveWindow ( _SCR_WIDTH - rect.Width () - 316, 0, rect.Width (), rect.Height () ) ;

	m_DlgEnemy.Create ( IDD_DIALOG_ENEMY, CDlgMain::GetParent () ) ;
	m_DlgEnemy.GetWindowRect ( rect ) ;
	m_DlgEnemy.MoveWindow ( rect.Width (), 65, rect.Width (), rect.Height () ) ;

	m_DlgProgress.Create ( IDD_DIALOG_PROGRESS, CDlgMain::GetParent () ) ;
	m_DlgProgress.ShowWindow ( SW_SHOW ) ;
	m_DlgProgress.EnableWindow ( false ) ;

	m_DlgSkill.Create ( IDD_DIALOG_SKILL, CDlgMain::GetParent () ) ;
	m_DlgSkill.GetWindowRect ( rect ) ;
	m_DlgSkill.MoveWindow ( _SCR_WIDTH - rect.Width (), 33, rect.Width (), rect.Height () ) ;
	m_DlgSkill.ShowWindow ( SW_SHOW ) ;
	m_DlgSkill.EnableWindow ( false ) ;

	m_DlgMipmap.Create ( IDD_DIALOG_MIPMAP, CDlgMain::GetParent () ) ;
	m_DlgMipmap.GetWindowRect ( rect ) ;
	m_DlgMipmap.MoveWindow ( _SCR_WIDTH - rect.Width (), 0, rect.Width (), rect.Height () ) ;
	m_DlgMipmap.ShowWindow ( SW_SHOW ) ;
	m_DlgMipmap.EnableWindow ( false ) ;

	m_DlgMsg.Create ( IDD_DIALOG_MSG, CDlgMain::GetParent () ) ;
	m_DlgMsg.GetWindowRect ( rect ) ;
	m_DlgMsg.MoveWindow ( 256, _SCR_HEIGHT - rect.Height () - 36, rect.Width (), rect.Height () ) ;
	m_DlgMsg.ShowWindow ( SW_SHOW ) ;
	m_DlgMsg.EnableWindow ( false ) ;

	m_DlgGroup.Create ( IDD_DIALOG_GROUP, CDlgMain::GetParent () ) ;
	m_DlgGroup.GetWindowRect ( rect ) ;
	m_DlgGroup.MoveWindow ( 0, 128, rect.Width (), rect.Height () ) ;
	m_DlgGroup.ShowWindow ( SW_SHOW ) ;
	m_DlgGroup.EnableWindow ( false ) ;

	CRect Drect ;
	CDlgMain::GetWindowRect ( Drect ) ;
	CWnd* pTipWnd[16] = { &m_RunChk, &m_PkChk, NULL, &m_ChatBtn, NULL, &m_StandChk, &m_ActBtn, &m_FriendBtn,
						  NULL, NULL, &m_SetupBtn, NULL, &m_QueryBtn, &m_EquipBtn, &m_GroupBtn, &m_HeadChk } ;
	for ( int nTip = 0; nTip < 16; nTip++ )
	{
		if ( pTipWnd[nTip] == NULL )
		{
			m_rcTip[nTip].left = m_rcTip[nTip].top = m_rcTip[nTip].right = m_rcTip[nTip].bottom = 0 ;
			continue ;
		}
		pTipWnd[nTip]->GetWindowRect ( rect ) ;
		m_rcTip[nTip].left = rect.left - Drect.left ; m_rcTip[nTip].top = rect.top - Drect.top ;
		m_rcTip[nTip].right = rect.right - Drect.left ; m_rcTip[nTip].bottom = rect.bottom - Drect.top ;
	}

	m_bCreate = true ;
	return TRUE;
}

HBRUSH CDlgMain::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;

	return g_StockBrush ;
}

void CDlgMain::Show()
{
	if ( m_btCurTip != 0xFF )
		CDlgMain::HideTip () ;

	if ( g_objHero.m_objBoothManager.BeShowCloseDialog () )
	{
		if ( !m_DlgXp.m_bShow || ( m_DlgXp.m_bTransform && m_DlgXp.m_btBoothType != 2 ) )
		{
			m_DlgKongfu.ShowWindow ( SW_HIDE ) ;
			m_DlgMagic.ShowWindow ( SW_HIDE ) ;
			m_DlgXp.SetBooth ( false ) ;
		}
	}
	if ( !g_objHero.m_objBoothManager.BeShowOpenDialog () && !g_objHero.m_objBoothManager.BeShowCloseDialog () )
	{
		if ( m_DlgXp.m_bShow && m_DlgXp.m_btBoothType != 0 )
		{
			m_DlgXp.m_btBoothType = 0 ;
			m_DlgXp.ShowWindow ( SW_HIDE ) ;
		}
	}

	CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
												  "Dialog4",
												  EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return ;
	if ( !m_bLeftHide )
	{
		ShowAni->Show ( 0, m_DlgPnt.x + 12, m_DlgPnt.y + 248 ) ;
		ShowAni->Show ( 1, m_DlgPnt.x + 140, m_DlgPnt.y + 248 ) ;
		ShowAni->Show ( 2, m_DlgPnt.x + 268, m_DlgPnt.y + 248 ) ;
		ShowAni->Show ( 3, m_DlgPnt.x + 396, m_DlgPnt.y + 248 ) ;
		m_GoodBox.Show ( m_DlgPnt.x, m_DlgPnt.y ) ;
		m_MagicImg.Show ( m_DlgPnt.x, m_DlgPnt.y ) ;
		m_RunChk.Show ( m_DlgPnt.x, m_DlgPnt.y ) ;
		m_ChatBtn.Show ( m_DlgPnt.x, m_DlgPnt.y ) ;
		m_StandChk.Show ( m_DlgPnt.x, m_DlgPnt.y ) ;
	}
	if ( !m_bUpHide )
	{
		ShowAni->Show ( 4, m_DlgPnt.x + 440, m_DlgPnt.y + 12 ) ;
		m_QueryBtn.Show ( m_DlgPnt.x, m_DlgPnt.y ) ;
		m_SetupBtn.Show ( m_DlgPnt.x, m_DlgPnt.y ) ;
		m_EquipBtn.Show ( m_DlgPnt.x, m_DlgPnt.y ) ;
		m_HeadChk.Show ( m_DlgPnt.x, m_DlgPnt.y ) ;
		m_GroupBtn.Show ( m_DlgPnt.x, m_DlgPnt.y ) ;
		m_ActBtn.Show ( m_DlgPnt.x, m_DlgPnt.y ) ;
		m_FriendBtn.Show ( m_DlgPnt.x, m_DlgPnt.y ) ;
	}
	ShowAni->Show ( 5, m_DlgPnt.x + 440, m_DlgPnt.y + 248 ) ;
	m_PkChk.Show ( m_DlgPnt.x, m_DlgPnt.y ) ;
	m_BtnUpHide.Show ( m_DlgPnt.x, m_DlgPnt.y ) ;
	m_BtnLeftHide.Show ( m_DlgPnt.x, m_DlgPnt.y ) ;

	ShowChildDlg () ;
}

void CDlgMain::ShowChildDlg()
{
	if ( m_DlgMsg.m_bShow )
		m_DlgMsg.Show () ;

	switch ( m_uCurLDlgID )
	{
	case DLG_GROUP:
		m_DlgGroup.Show () ;
	case DLG_QUERY:
		m_DlgQuery.Show () ;
		break ;
	default:
		break ;
	}

	switch ( m_uCurMDlgID )
	{
	case DLG_NPCBUY:
		m_DlgNpcBuy.Show () ;
		break ;
	case DLG_TRADE:
		m_DlgTrade.Show () ;
		break ;
	case DLG_DEPOT:
		m_DlgDepot.Show () ;
		break ;
	case DLG_SETUP:
		m_DlgSetup.Show () ;
		break ;
	case DLG_IMPROVE:
		m_DlgImprove.Show () ;
		break ;
	case DLG_MSGSEND:
		m_DlgMsgSend.Show () ;
		break ;
	case DLG_MSGRECEIVE:
		m_DlgMsgReceive.Show () ;
		break ;
	case DLG_MPCBOOTH:
		m_DlgMpcBooth.Show () ;
		break ;
	case DLG_IDENTIFY:
		m_DlgIdentify.Show () ;
		break ;
	case DLG_EMBLEMBUY:
		m_DlgEmblemBuy.Show () ;
		break ;
	case DLG_MOUNTDYE:
		m_DlgMountDye.Show () ;
		break ;
	case DLG_GEMREPAIR:
		m_DlgGemRepair.Show () ;
		break ;
	default:
		break ;
	}

	if ( m_DlgMipmap.m_bShow )
		m_DlgMipmap.Show () ;

	switch ( m_uCurRDlgID )
	{
	case DLG_FRIEND:
		m_DlgFriend.Show () ;
		break ;
	case DLG_CONTACT:
		m_DlgContact.Show () ;
		break ;
	case DLG_MPCGOODS:
		m_DlgMpcGoods.Show () ;
		break ;
	case DLG_NPCEQUIP:
		m_DlgNpcEquip.Show () ;
		break ;
	case DLG_REALSKILL:
		m_DlgSkill.Show () ;
		break ;
	case DLG_QUEST:
		m_DlgQuest.Show () ;
		break ;
	default:
		break ;
	}

	if ( m_DlgMagic.m_bShow )
		m_DlgMagic.Show () ;
	if ( m_DlgXp.m_bShow )
		m_DlgXp.Show () ;
	if ( m_DlgKongfu.m_bShow )
		m_DlgKongfu.Show () ;
	if ( m_DlgProgress.m_bShow )
		m_DlgProgress.Show () ;
	if ( m_DlgTalk.m_bShow )
		m_DlgTalk.Show () ;
}

void CDlgMain::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_DlgPnt.x = x ;
 	m_DlgPnt.y = y ;
}

void CDlgMain::OnMainQuery()
{
	if ( m_uCurLDlgID != DLG_QUERY )
	{
		CDlgMain::CloseCurDlg ( 0 ) ;
		m_DlgQuery.EnableWindow ( true ) ;
		m_uCurLDlgID = DLG_QUERY ;
	}
	else if ( !m_DlgQuery.m_bShow )
		m_DlgQuery.EnableWindow ( true ) ;
	else
	{
		m_DlgQuery.EnableWindow ( false ) ;
		m_uCurLDlgID = -1 ;
	}
}

void CDlgMain::OnMainFriend()
{
	if ( m_uCurRDlgID != DLG_CONTACT )
	{
		CDlgMain::CloseCurDlg ( 2 ) ;
		m_DlgContact.EnableWindow ( true ) ;
		m_uCurRDlgID = DLG_CONTACT ;
		if ( m_bLevRead )
		{
			CDlgMain::CloseCurDlg ( 1 ) ;
			m_DlgMsgReceive.EnableWindow ( true ) ;
			m_uCurMDlgID = DLG_MSGRECEIVE ;
			m_bLevRead = false ;
		}
	}
	else if ( !m_DlgContact.m_bShow )
		m_DlgContact.EnableWindow ( true ) ;
	else
	{
		m_DlgContact.EnableWindow ( false ) ;
		m_uCurRDlgID = -1 ;
	}
}

void CDlgMain::OnMainGood()
{
	if ( !m_DlgMpcGoods.m_bShow )
	{
		CDlgMain::CloseCurDlg ( 2 ) ;
		m_uCurRDlgID = DLG_MPCGOODS ;
		m_DlgMpcGoods.EnableWindow ( true ) ;
		return ;
	}
	else
	{
		m_uCurRDlgID = -1 ;
		m_DlgMpcGoods.EnableWindow ( false ) ;
		return ;
	}
}

void CDlgMain::OnMainSetup()
{
	if ( !m_DlgSetup.m_bShow )
	{
		CDlgMain::CloseCurDlg ( 1 ) ;
		m_uCurMDlgID = DLG_SETUP ;
		m_DlgSetup.EnableWindow ( true ) ;
		return ;
	}
	else
	{
		m_uCurMDlgID = -1 ;
		m_DlgSetup.OnSetupBtnCloses () ;
		return ;
	}
}

void CDlgMain::OnMainAct()
{
	if ( !m_DlgSkill.m_bShow )
	{
		CDlgMain::CloseCurDlg ( 2 ) ;
		m_uCurRDlgID = DLG_REALSKILL ;
		m_DlgSkill.EnableWindow ( true ) ;
	}
	else
	{
		m_uCurRDlgID = -1 ;
		m_DlgSkill.EnableWindow ( false ) ;
	}
}

void CDlgMain::OnMainChat()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	CDlgMain::GetParent()->PostMessage( WM_MY_MESSAGE, ON_MAIN_TRADE ) ;
}

void CDlgMain::OnMainGroup()
{
	if ( !m_DlgGroup.m_bShow )
	{
		CDlgMain::CloseCurDlg ( 0 ) ;
		m_uCurLDlgID = DLG_GROUP ;
		m_DlgGroup.EnableWindow ( true ) ;
		return ;
	}
	else
	{
		m_uCurLDlgID = -1 ;
		m_DlgGroup.EnableWindow ( false ) ;
		return ;
	}
}

void CDlgMain::CloseCurDlg( int nPos )
{
	if ( !m_bCreate )
		return ;

	if ( nPos == 0 )
	{
		switch ( m_uCurLDlgID )
		{
		case DLG_QUERY:
			m_DlgQuery.EnableWindow ( false ) ;
			break ;
		case DLG_GROUP:
			m_DlgGroup.EnableWindow ( false ) ;
			break ;
		default:
			break ;
		}
		m_uCurLDlgID = -1 ;
	}
	else if ( nPos == 1 )
	{
		switch ( m_uCurMDlgID )
		{
		case DLG_NPCBUY:
			m_DlgNpcBuy.EnableWindow ( false ) ;
			m_DlgNpcBuy.CloseShop () ;
			if ( m_DlgMpcGoods.m_bShow )
				m_DlgMpcGoods.EnableWindow ( false ) ;
			break ;
		case DLG_TRADE:
			g_objHero.QuitTrade () ;
			m_DlgTrade.EnableWindow ( false ) ;
			break ;
		case DLG_DEPOT:
			m_DlgDepot.EnableWindow ( false ) ;
			break ;
		case DLG_SETUP:
			m_DlgSetup.EnableWindow ( false ) ;
			break ;
		case DLG_IMPROVE:
			m_DlgImprove.EnableWindow ( false ) ;
			break ;
		case DLG_MSGSEND:
			m_DlgMsgSend.EnableWindow ( false ) ;
			break ;
		case DLG_MSGRECEIVE:
			m_DlgMsgReceive.EnableWindow ( false ) ;
			break ;
		case DLG_MPCBOOTH:
			m_DlgMpcBooth.EnableWindow ( false ) ;
			break ;
		case DLG_IDENTIFY:
			m_DlgIdentify.EnableWindow ( false ) ;
			break ;
		case DLG_EMBLEMBUY:
			m_DlgEmblemBuy.EnableWindow ( false ) ;
			break ;
		case DLG_MOUNTDYE:
			m_DlgMountDye.EnableWindow ( false ) ;
			break ;
		case DLG_GEMREPAIR:
			m_DlgGemRepair.EnableWindow ( false ) ;
			break ;
		default:
			break ;
		}
		m_uCurMDlgID = -1 ;
	}
	else if ( nPos == 2 )
	{
		switch ( m_uCurRDlgID )
		{
		case DLG_FRIEND:
			m_DlgFriend.EnableWindow ( false ) ;
			break ;
		case DLG_CONTACT:
			m_DlgContact.EnableWindow ( false ) ;
			break ;
		case DLG_MPCGOODS:
			m_DlgMpcGoods.EnableWindow ( false ) ;
			break ;
		case DLG_NPCEQUIP:
			m_DlgNpcEquip.EnableWindow ( false ) ;
			break ;
		case DLG_REALSKILL:
			m_DlgSkill.EnableWindow ( false ) ;
			break ;
		case DLG_QUEST:
			m_DlgQuest.EnableWindow ( false ) ;
			if ( m_HeadChk.GetCheckValue () )
				m_HeadChk.SetCheckValue ( 0 ) ;
			break ;
		default:
			break ;
		}
		m_uCurRDlgID = -1 ;
	}
	else if ( nPos == 3 )
	{
		if ( m_DlgGroup.IsWindowEnabled () )
			m_DlgGroup.EnableWindow ( false ) ;
		if ( m_DlgMagic.IsWindowEnabled () )
			m_DlgMagic.ShowWindow ( SW_HIDE ) ;
	}
}

void CDlgMain::OnMainMap()
{
	g_objGameMap.m_bShowMiniMap = !g_objGameMap.m_bShowMiniMap ;
}

void CDlgMain::OnMouseMove(UINT nFlags, CPoint point)
{
	if ( m_btCurTip == 0xFF )
	{
		for ( int i = 0; i < 16; i++ )
		{
			if ( i < 6 )
			{
				if ( m_bLeftHide && i != 1 )
					continue ;
			}
			else if ( m_bUpHide )
				continue ;
			if ( ::PtInRect ( &m_rcTip[i], point ) )
			{
				m_btCurTip = ( BYTE ) i ;
				CDlgMain::GetParent()->PostMessage ( WM_MY_MESSAGE, ON_MSGDLG_STATIC, i ) ;
				break ;
			}
		}
	}
	CDialog::OnMouseMove(nFlags, point);
}

void CDlgMain::HideTip()
{
	CPoint point ;
	::GetCursorPos ( &point ) ;
	CRect rect ;
	CDlgMain::GetWindowRect ( rect ) ;
	point.x -= rect.left ;
	point.y -= rect.top ;
	if ( !::PtInRect ( &m_rcTip[m_btCurTip], point ) )
	{
		m_btCurTip = 0xFF ;
		CDlgMain::GetParent()->PostMessage ( WM_MY_MESSAGE, ON_MSGDLG_HIDE, 0 ) ;
	}
}

LRESULT CDlgMain::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch(message)
	{
	case  WM_COMMAND:
		{
			if ( wParam == 1 || wParam == 2 )
				return true ;
		}
		break;
	default:
		break;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

void CDlgMain::OpenNpcShop(int nNpcType, OBJID idNpc)
{
	if ( m_DlgTrade.m_bShow )
		return ;
	CDlgMain::CloseCurDlg ( 1 ) ;
	if ( nNpcType != _ROLE_STORAGE_NPC )
	{
		m_DlgNpcBuy.OpenShop ( idNpc ) ;
		m_DlgNpcBuy.EnableWindow ( true ) ;
		if ( !m_DlgMpcGoods.m_bShow )
		{
			CDlgMain::CloseCurDlg ( 2 ) ;
			m_uCurRDlgID = DLG_MPCGOODS ;
			m_DlgMpcGoods.EnableWindow ( true ) ;
		}
		m_uCurMDlgID = DLG_NPCBUY ;
	}
}

void CDlgMain::OpenDepot(int nNpcType, OBJID idNpc)
{
	if ( m_DlgTrade.m_bShow )
		return ;
	if ( m_DlgMpcGoods.m_DlgBag.m_bShow )
		m_DlgMpcGoods.m_DlgBag.EnableWindow ( false ) ;
	CDlgMain::CloseCurDlg ( 1 ) ;
	m_DlgDepot.OpenDepot ( idNpc ) ;
	m_DlgDepot.EnableWindow ( true ) ;
	if ( !m_DlgMpcGoods.m_bShow )
	{
		CDlgMain::CloseCurDlg ( 2 ) ;
		m_uCurRDlgID = DLG_MPCGOODS ;
		m_DlgMpcGoods.EnableWindow ( true ) ;
	}
	m_uCurMDlgID = DLG_DEPOT ;
}

void CDlgMain::OnShellEnter()
{
	m_DlgTalk.m_TalkDataCob.SetFocus () ;
}

void CDlgMain::OnMainMagic()
{
	int nAmount = g_objHero.GetMagicAmount () ;
	if ( m_DlgMagic.m_bShow )
	{
		m_DlgMagic.ShowWindow ( SW_HIDE ) ;
		return ;
	}
	if ( nAmount > 0 )
	{
		if ( nAmount > 10 )
			m_DlgMagic.MoveWindow ( _SCR_WIDTH - 378, _SCR_HEIGHT - 136, 338, 32 ) ;
		else
			m_DlgMagic.MoveWindow ( _SCR_WIDTH - nAmount * 32 - 58, _SCR_HEIGHT - 136, nAmount * 32 + 18, 32 ) ;
		m_DlgMagic.InitMagicDialog () ;
	}
}

void CDlgMain::WriteRecord()
{
	if ( g_objHero.GetName () == NULL || strlen ( g_objHero.GetName () ) == 0 )
		return ;

	char strAppName[32] ;
	sprintf ( strAppName, "%sRecord", g_objHero.GetName () ) ;

	char* pstrTemp = strchr ( strAppName, '[' ) ;
	if ( pstrTemp != NULL )
	{
		strncpy ( pstrTemp, "(", 1 ) ;
		pstrTemp = NULL ;
	}
	pstrTemp = strchr ( strAppName, ']' ) ;
	if ( pstrTemp != NULL )
	{
		strncpy ( pstrTemp, ")", 1 ) ;
		pstrTemp = NULL ;
	}

	char strMode[4];
	itoa ( m_RunChk.GetCheckValue (), strMode, 10 ) ;
	WritePrivateProfileString ( strAppName, "RunModeRecord", strMode, m_strOwnerIni ) ;

	char strTypeID[32] ;
	char strKeyName[16] ;
	int i=0;
	for ( i = 1; i <= GRID_ICONQUICK_NUM; i++ )
	{
		sprintf ( strKeyName, "QItem%dRecord", i ) ;
		if ( m_GoodBox.GetGridAble ( CPoint ( i, 1 ) ) )
		{
			switch ( m_GoodBox.GetIconType ( i - 1 ) )
			{
			case ICON_TYPE_QUSE:
				itoa ( m_GoodBox.GetIconTypeID ( i - 1 ) * 10 + ICON_TYPE_QUSE, strTypeID, 10 ) ;
				break ;
			case ICON_TYPE_SKILL:
				itoa ( m_GoodBox.GetIconTypeID ( i - 1 ) * 10 + ICON_TYPE_SKILL, strTypeID, 10 ) ;
				break ;
			default:
				continue ;
			}
			WritePrivateProfileString ( strAppName, strKeyName, strTypeID, m_strOwnerIni ) ;
		}
		else
			WritePrivateProfileString ( strAppName, strKeyName, "", m_strOwnerIni ) ;
	}

	for ( i = 0; i < 8; i++ )
	{
		if ( g_nHotkeyValue[i] != -1 )
		{
			char strHotkeyName[32] ;
			char strHotkeyValue[16] ;
			sprintf ( strHotkeyName, "HotKey%d%d", 0, i ) ;
			itoa ( g_nHotkeyValue[i], strHotkeyValue, 10 ) ;
			WritePrivateProfileString ( strAppName, strHotkeyName, strHotkeyValue, m_strOwnerIni ) ;
		}
	}

	char strInt[8] ;
	int nValue = m_DlgSetup.m_DlgMusic.m_SliderMusic.GetSliderValue () ;

	itoa ( nValue, strInt, 10 ) ;
	WritePrivateProfileString( strAppName, "MusicRecord", strInt, m_strOwnerIni ) ;

	nValue = m_DlgSetup.m_DlgMusic.m_SliderSound.GetSliderValue () ;
	itoa ( nValue, strInt, 10 ) ;
	WritePrivateProfileString( strAppName, "EffectRecord", strInt, m_strOwnerIni ) ;

	itoa ( m_DlgSetup.m_DlgGraph.m_ChkPlayerOn.GetCheckValue (), strInt, 10 ) ;
	WritePrivateProfileString ( strAppName, "PlayerNameRecord", strInt, m_strOwnerIni ) ;
	itoa ( m_DlgSetup.m_DlgGraph.m_ChkItemOn.GetCheckValue (), strInt, 10 ) ;
	WritePrivateProfileString ( strAppName, "ItemNameRecord", strInt, m_strOwnerIni ) ;

	strInt[0] = '1' ;
	for ( i = 0; i < 5; i++ )
		strInt[i + 1] = m_DlgSetup.m_DlgChat.m_nColorLog [i] + '0';
	strInt[6] = '\0' ;
	WritePrivateProfileString ( strAppName, "ChatColorRecord", strInt, m_strOwnerIni ) ;
}

void CDlgMain::SetRecord( const char* strIniFile )
{
	if ( strIniFile != NULL )
		strcpy ( m_strOwnerIni, strIniFile ) ;
	else
		return ;

	char strAppName[32] ;
	sprintf ( strAppName, "%sRecord", g_objHero.GetName () ) ;

	char* pstrTemp = strchr ( strAppName, '[' ) ;
	if ( pstrTemp != NULL )
	{
		strncpy ( pstrTemp, "(", 1 ) ;
		pstrTemp = NULL ;
	}
	pstrTemp = strchr ( strAppName, ']' ) ;
	if ( pstrTemp != NULL )
	{
		strncpy ( pstrTemp, ")", 1 ) ;
		pstrTemp = NULL ;
	}

	int nReturn = GetPrivateProfileInt ( strAppName, "RecordAmount", -1, m_strOwnerIni ) ;
	if ( nReturn != -1 )
	{
		int nMusic = GetPrivateProfileInt ( strAppName, "MusicRecord", -1, m_strOwnerIni ) ;
		if ( nMusic != -1 )
		{
			m_DlgSetup.m_DlgMusic.m_SliderMusic.SetSliderValue ( nMusic ) ;
			DXSetMusicVolume ( nMusic ) ;
		}
		else
		{
			m_DlgSetup.m_DlgMusic.m_SliderMusic.SetSliderValue ( 80 ) ;
			DXSetMusicVolume ( 80 ) ;
		}
		nMusic = GetPrivateProfileInt ( strAppName, "EffectRecord", -1, m_strOwnerIni ) ;
		if ( nMusic != -1 )
		{
			m_DlgSetup.m_DlgMusic.m_SliderSound.SetSliderValue ( nMusic ) ;
			DXSetSoundVolume ( nMusic ) ;
		}
		else
		{
			m_DlgSetup.m_DlgMusic.m_SliderSound.SetSliderValue ( 80 ) ;
			DXSetSoundVolume ( 80 ) ;
		}

		g_objHero.SetPkMode ( PKMODE_MONSTERONLY, true ) ;

		nReturn = GetPrivateProfileInt ( strAppName, "RunModeRecord", -1, m_strOwnerIni ) ;
		if ( nReturn == 1 )
			m_RunChk.SetCheckValue ( 1 ) ;

		nReturn = GetPrivateProfileInt ( strAppName, "PlayerNameRecord", -1, m_strOwnerIni ) ;
		if ( nReturn != -1 )
		{
			if ( nReturn == 1 )
				m_DlgSetup.m_DlgGraph.OnChkPlayerOn () ;
			else
				m_DlgSetup.m_DlgGraph.OnChkPlayerOff () ;
		}
		nReturn = GetPrivateProfileInt ( strAppName, "ItemNameRecord", -1, m_strOwnerIni ) ;
		if ( nReturn != -1 )
		{
			if ( nReturn == 1 )
				m_DlgSetup.m_DlgGraph.OnChkItemOn () ;
			else
				m_DlgSetup.m_DlgGraph.OnChkItemOff () ;
		}

		nReturn = GetPrivateProfileInt ( strAppName, "ChatColorRecord", -1, m_strOwnerIni ) ;
		if ( nReturn != -1 )
		{
			CDlgChat& dlgChat = m_DlgSetup.m_DlgChat ;
			int nChannel = 0 ;
			for ( int j = 0; j < 5; j++ )
			{
				char strTemp[16] ;
				int nTemp = ( nReturn % ( int ) pow ( 10.0, 5 - j ) ) / ( int ) pow ( 10.0, 4 - j ) ;
				sprintf ( strTemp, "Image36%d", nTemp ) ;
				dlgChat.m_nColorLog [j] = nTemp ;
				switch ( j )
				{
				case 0:
					nChannel = _TXTATR_TALK ;
					dlgChat.m_ChatImgGc.InsertImage ( strTemp ) ;
					break ;
				case 1:
					nChannel = _TXTATR_FRIEND ;
					dlgChat.m_ChatImgHc.InsertImage ( strTemp ) ;
					break ;
				case 2:
					nChannel = _TXTATR_SYNDICATE ;
					dlgChat.m_ChatImgBc.InsertImage ( strTemp ) ;
					break ;
				case 3:
					nChannel = _TXTATR_TEAM ;
					dlgChat.m_ChatImgDc.InsertImage ( strTemp ) ;
					break ;
				case 4:
					nChannel = _TXTATR_PRIVATE ;
					dlgChat.m_ChatImgSc.InsertImage ( strTemp ) ;
					break ;
				}
				g_objGameMsg.SetChannelColor ( nChannel, dlgChat.m_dwColor [nTemp] ) ;
			}
		}

		int nItemTypeID ;
		char strKeyName[16] ;
		for ( int i = 1; i <= GRID_ICONQUICK_NUM; i++ )
		{
			sprintf ( strKeyName, "QItem%dRecord", i ) ;
			nItemTypeID = GetPrivateProfileInt ( strAppName, strKeyName, -1, m_strOwnerIni ) ;
			if ( nItemTypeID != -1 )
			{
				switch ( nItemTypeID % 10 )
				{
				case ICON_TYPE_QUSE:
					{
						for ( int j = 0; j < g_objHero.GetItemAmount (); j++ )
						{
							CItem* pItem = g_objHero.GetItemByIndex ( j ) ;
							if ( pItem != NULL )
							{
								if ( pItem->GetTypeID () == nItemTypeID / 10 )
								{
									m_GoodBox.InsertIcon( 1, i, nItemTypeID / 10, 0, ICON_TYPE_QUSE, true ) ;
									break ;
								}
							}
						}
					}
					break ;
				case ICON_TYPE_SKILL:
					m_GoodBox.InsertIcon( 1, i, nItemTypeID / 10, 0, ICON_TYPE_SKILL, true ) ;
					break ;
				}
			}
			else if ( m_GoodBox.GetGridAble ( CPoint ( i, 1 ) ) )
				m_GoodBox.RemoveIcon ( i, 1, false ) ;
		}
	}
	else
	{
		char strPath[128] ;
		strcpy ( strPath, m_strOwnerIni ) ;
		char* pSlash = strchr ( strchr ( m_strOwnerIni, '/' ) + 1, '/' ) ;
		strPath[pSlash - m_strOwnerIni] = '\0' ;
		::CreateDirectory ( strPath, NULL ) ;
		strcpy ( strPath, m_strOwnerIni ) ;
		pSlash = strrchr ( m_strOwnerIni, '/' ) ;
		strPath[pSlash - m_strOwnerIni] = '\0' ;
		::CreateDirectory ( strPath, NULL ) ;

		::WritePrivateProfileStruct( strAppName,
									 NULL,
									 NULL,
								     0,
								     m_strOwnerIni ) ;
		::WritePrivateProfileSection ( strAppName,
									   " RecordAmount=1\0 MusicRecord=\0 EffectRecord=\0 PkModeRecord=\0 RunModeRecord=\0 MapModeRecord=\0 TalkModeRecord=\0 QItem1Record=\0 QItem2Record=\0 QItem3Record=\0 QItem4Record=\0 QItem5Record=\0 QItem6Record=\0 QItem7Record=\0 QItem8Record=\0 QItem9Record=\0 QItem10Record=\0 TalkListRecord=\0 ShadowRecord=\0 LineRecord=\0 LogRecord=\0 FacWordRecord=\0 ItemNameRecord=\0 PlayerNameRecord =\0 ChatColorRecord=\0 ",
									   m_strOwnerIni ) ;

		m_DlgSetup.m_DlgMusic.m_SliderMusic.SetSliderValue ( 80 ) ;
		DXSetMusicVolume ( 80 ) ;
		m_DlgSetup.m_DlgMusic.m_SliderSound.SetSliderValue ( 80 ) ;
		DXSetSoundVolume ( 80 ) ;

		g_objHero.SetPkMode ( PKMODE_MONSTERONLY, true ) ;
	}
}

void CDlgMain::OnXpFull()
{
	if (m_DlgXp.m_bTransform)
		return;
	int nAmount = g_objHero.GetXpSkillAmount() ;
	if ( g_objHero.IsTransform () )
	{
		int nCount = 0 ;
		for ( int i = 0; i < nAmount; i++ )
		{
			CMagic* pMagic = g_objHero.GetXpSkillByIndex ( i ) ;
			if ( pMagic != NULL && pMagic->IsTransformMagic () )
				nCount ++ ;
		}
		nAmount = nCount ;
	}
	if ( nAmount > 0 )
	{
		if ( nAmount > 10 )
			m_DlgXp.MoveWindow ( _SCR_WIDTH - 518, _SCR_HEIGHT - 191, 518, 50 ) ;
		else
			m_DlgXp.MoveWindow ( _SCR_WIDTH - nAmount * 50 - 18,
				_SCR_HEIGHT - 191,
				nAmount * 50 + 18,
				50 ) ;
		m_DlgXp.InitXpDialog ( ) ;
	}
}

void CDlgMain::PlayXp()
{
	m_bXpAct = true ;
	m_dwLastXpTime = 0 ;
}

void CDlgMain::HeroDie()
{
	m_DlgXp.ShowWindow ( SW_HIDE ) ;
	m_DlgKongfu.ShowWindow ( SW_HIDE ) ;
	m_DlgMagic.ShowWindow ( SW_HIDE ) ;
	m_DlgXp.MoveWindow ( _SCR_WIDTH  - 90,
						 _SCR_HEIGHT - 72,
						 50,
						 32 ) ;
	m_DlgXp.SetReborn (true) ;
}

void CDlgMain::HeroReborn()
{
	m_DlgXp.SetReborn (false) ;
}

void CDlgMain::OpenImprove()
{
	if ( m_DlgTrade.m_bShow )
		return ;
	CDlgMain::CloseCurDlg ( 1 ) ;
	m_DlgImprove.EnableWindow ( true ) ;
	if ( !m_DlgMpcGoods.m_bShow )
	{
		CDlgMain::CloseCurDlg ( 2 ) ;
		m_uCurRDlgID = DLG_MPCGOODS ;
		m_DlgMpcGoods.EnableWindow ( true ) ;
	}
	m_uCurMDlgID = DLG_IMPROVE ;
}

void CDlgMain::OpenNpcFace()
{
	if ( m_DlgTrade.m_bShow )
		return ;
	CDlgMain::CloseCurDlg ( 0 ) ;
	m_DlgNpcFace.InitNpcFace ( ( BYTE ) g_objHero.GetSex () ) ;
	m_DlgNpcFace.ShowWindow ( SW_SHOW ) ;
}

void CDlgMain::OpenEmbed()
{
}

void CDlgMain::OpenBooth(BOOL bOwner)
{
	if ( bOwner )
	{
		if ( m_DlgTrade.m_bShow )
			return ;
		CDlgMain::CloseCurDlg ( 1 ) ;
		m_DlgMpcBooth.EnableWindow ( true ) ;
		if ( !m_DlgMpcGoods.m_bShow )
		{
			CDlgMain::CloseCurDlg ( 2 ) ;
			m_uCurRDlgID = DLG_MPCGOODS ;
			m_DlgMpcGoods.EnableWindow ( true ) ;
		}
		m_uCurMDlgID = DLG_MPCBOOTH ;
	}
	else
	{
		if ( m_DlgTrade.m_bShow )
			return ;
		CDlgMain::CloseCurDlg ( 1 ) ;
		m_DlgMpcBooth.EnableWindow ( true ) ;
		m_uCurMDlgID = DLG_MPCBOOTH ;
	}
}

void CDlgMain::OpenEffigy()
{
	CDlgMain::CloseCurDlg ( 0 ) ;
	m_DlgEffigy.ShowWindow ( SW_SHOW ) ;
}

void CDlgMain::OpenLay()
{
	CDlgMain::CloseCurDlg ( 0 ) ;
	m_DlgLay.ShowWindow ( SW_SHOW ) ;
}

void CDlgMain::OnMainStand()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	CDlgMain::GetParent()->PostMessage( WM_MY_MESSAGE, ON_MAIN_NPCEQUIP, m_StandChk.GetCheckValue () ) ;
}

void CDlgMain::OnLButtonDown(UINT nFlags, CPoint point)
{
	if ( ::PtInRect ( &m_rcTip[0], point ) )
		CDlgMain::GetParent()->PostMessage( WM_MY_MESSAGE, ON_MAIN_EXPDOWN, 0 ) ;
	if ( m_bUpHide || m_bLeftHide )
		CDlgMain::GetParent()->PostMessage( WM_LBUTTONDOWN, nFlags, MAKELONG ( point.x + m_DlgPnt.x, point.y + m_DlgPnt.y ) ) ;
	CDialog::OnLButtonDown(nFlags, point);
}

void CDlgMain::OpenDice(BOOL bOpen)
{
	if ( bOpen )
		m_DlgDice.ShowWindow ( SW_SHOW ) ;
	else
	{
		m_DlgDice.ResetDice () ;
		m_DlgDice.ShowWindow ( SW_HIDE ) ;
		if ( m_DlgDiceList.m_bShow )
			m_DlgDiceList.ShowWindow ( SW_HIDE ) ;
	}
}

void CDlgMain::OnMainRun()
{
}

void CDlgMain::OnMainGoodbox()
{
}

void CDlgMain::OnChkHead()
{
	if ( !m_DlgQuest.m_bShow )
	{
		if ( m_uCurRDlgID != DLG_QUEST )
			CDlgMain::CloseCurDlg ( 2 ) ;
		m_uCurRDlgID = DLG_QUEST ;
		m_DlgQuest.EnableWindow ( true ) ;
	}
	else
	{
		m_uCurRDlgID = -1 ;
		m_DlgQuest.EnableWindow ( false ) ;
	}
}

void CDlgMain::OnChkRun()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
}

void CDlgMain::OnChkPk()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	g_objHero.SetPkMode ( m_PkChk.GetCheckValue (), true ) ;
}

void CDlgMain::OnBtnLeftHide()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	m_bLeftHide = !m_bLeftHide ;
	CRect rect, rectBtn ;
	if ( m_bLeftHide )
	{
		m_GoodBox.EnableWindow ( false ) ;
		m_MagicImg.EnableWindow ( false ) ;
		m_RunChk.EnableWindow ( false ) ;
		m_ChatBtn.EnableWindow ( false ) ;
		m_StandChk.EnableWindow ( false ) ;
		CDlgMain::GetWindowRect ( rect ) ;
		m_BtnLeftHide.GetWindowRect ( rectBtn ) ;
		m_BtnLeftHide.MoveWindow ( rectBtn.left - rect.left + 426, rectBtn.top - rect.top, rectBtn.Width (), rectBtn.Height (), true ) ;
		m_BtnLeftHide.Init ( rect.left, rect.top, "Button414" ) ;
	}
	else
	{
		m_GoodBox.EnableWindow ( true ) ;
		m_MagicImg.EnableWindow ( true ) ;
		m_RunChk.EnableWindow ( true ) ;
		m_ChatBtn.EnableWindow ( true ) ;
		m_StandChk.EnableWindow ( true ) ;
		CDlgMain::GetWindowRect ( rect ) ;
		m_BtnLeftHide.GetWindowRect ( rectBtn ) ;
		m_BtnLeftHide.MoveWindow ( rectBtn.left - rect.left - 426, rectBtn.top - rect.top, rectBtn.Width (), rectBtn.Height (), true ) ;
		m_BtnLeftHide.Init ( rect.left, rect.top, "Button416" ) ;
	}
}

void CDlgMain::OnBtnUpHide()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	m_bUpHide = !m_bUpHide ;
	CRect rect, rectBtn ;
	if ( m_bUpHide )
	{
		m_QueryBtn.EnableWindow ( false ) ;
		m_FriendBtn.EnableWindow ( false ) ;
		m_SetupBtn.EnableWindow ( false ) ;
		m_ActBtn.EnableWindow ( false ) ;
		m_HeadChk.EnableWindow ( false ) ;
		m_GroupBtn.EnableWindow ( false ) ;
		m_EquipBtn.EnableWindow ( false ) ;
		CDlgMain::GetWindowRect ( rect ) ;
		m_BtnUpHide.GetWindowRect ( rectBtn ) ;
		m_BtnUpHide.MoveWindow ( rectBtn.left - rect.left, rectBtn.top - rect.top + 236, rectBtn.Width (), rectBtn.Height (), true ) ;
		m_BtnUpHide.Init ( rect.left, rect.top, "Button413" ) ;
	}
	else
	{
		m_QueryBtn.EnableWindow ( true ) ;
		m_FriendBtn.EnableWindow ( true ) ;
		m_SetupBtn.EnableWindow ( true ) ;
		m_ActBtn.EnableWindow ( true ) ;
		m_HeadChk.EnableWindow ( true ) ;
		m_GroupBtn.EnableWindow ( true ) ;
		m_EquipBtn.EnableWindow ( true ) ;
		CDlgMain::GetWindowRect ( rect ) ;
		m_BtnUpHide.GetWindowRect ( rectBtn ) ;
		m_BtnUpHide.MoveWindow ( rectBtn.left - rect.left, rectBtn.top - rect.top - 236, rectBtn.Width (), rectBtn.Height (), true ) ;
		m_BtnUpHide.Init ( rect.left, rect.top, "Button415" ) ;
	}
}

void CDlgMain::OnLButtonUp(UINT nFlags, CPoint point)
{
	if ( m_bUpHide || m_bLeftHide )
		CDlgMain::GetParent()->PostMessage( WM_LBUTTONUP, nFlags, MAKELONG ( point.x + m_DlgPnt.x, point.y + m_DlgPnt.y ) ) ;
	CDialog::OnLButtonUp(nFlags, point);
}

void CDlgMain::OnRButtonDown(UINT nFlags, CPoint point)
{
	if ( m_bUpHide || m_bLeftHide )
		CDlgMain::GetParent()->PostMessage( WM_RBUTTONDOWN, nFlags, MAKELONG ( point.x + m_DlgPnt.x, point.y + m_DlgPnt.y ) ) ;
	CDialog::OnRButtonDown(nFlags, point);
}

void CDlgMain::OnRButtonUp(UINT nFlags, CPoint point)
{
	if ( m_bUpHide || m_bLeftHide )
		CDlgMain::GetParent()->PostMessage( WM_RBUTTONUP, nFlags, MAKELONG ( point.x + m_DlgPnt.x, point.y + m_DlgPnt.y ) ) ;
	CDialog::OnRButtonUp(nFlags, point);
}
