#if !defined(AFX_DLGMAIN_H__7BCFAE77_739A_4B63_8203_299C48F01BF0__INCLUDED_)
#define AFX_DLGMAIN_H__7BCFAE77_739A_4B63_8203_299C48F01BF0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyList.h"
#include "MySlider.h"
#include "MyStatic.h"
#include "MyGrid.h"
#include "MyCheck.h"
#include "MyImage.h"

#include "DlgQuery.h"
#include "DlgContact.h"
#include "DlgFriend.h"
#include "DlgMpcGoods.h"
#include "DlgTrade.h"
#include "DlgSetup.h"
#include "DlgGroup.h"
#include "DlgTalk.h"
#include "DlgNpcBuy.h"
#include "DlgDepot.h"
#include "DlgMagic.h"
#include "DlgXp.h"
#include "DlgKongfu.h"
#include "DlgPk.h"
#include "DlgImprove.h"
#include "DlgNpcFace.h"
#include "DlgEmbed.h"
#include "DlgMsgSend.h"
#include "DlgMsgReceive.h"
#include "DlgMpcBooth.h"
#include "DlgHawk.h"
#include "DlgLevWord.h"
#include "DlgEffigy.h"
#include "DlgLay.h"
#include "DlgOther.h"
#include "DlgNpcEquip.h"
#include "DlgDice.h"
#include "DlgDiceList.h"
#include "DlgEnemy.h"
#include "DlgInsHelp.h"
#include "DlgMipmap.h"
#include "DlgMsg.h"
#include "DlgSkill.h"
#include "DlgIdentify.h"
#include "DlgProgress.h"
#include "DlgEmblemBuy.h"
#include "DlgQuest.h"
#include "DlgMountDye.h"
#include "DlgGemRepair.h"

class CDlgMain : public CDialog
{
public:
	void CloseCurDlg ( int nPos );
	void ShowChildDlg ();
	void Show ();
	CDlgMain(CWnd* pParent = NULL);
	BOOL		m_bNoMana ;

	BOOL		m_bLevRead ;

	BOOL		m_bFactionRead ;
	BOOL		m_bUpHide ;
	BOOL		m_bLeftHide ;
private:
	POINT		m_DlgPnt ;
	RECT		m_rcTip[16] ;
	BYTE		m_btCurTip ;
	CPoint		m_ActPnt ;
	BOOL		m_bItemAct ;
	int			m_nActAmount ;
	DWORD		m_dwLastActTime ;

	BOOL		m_bXpAct ;
	DWORD		m_dwLastXpTime ;

	char		m_strOwnerIni[128] ;

public:
	UINT			m_uCurLDlgID ;
	UINT			m_uCurRDlgID ;
	UINT			m_uCurMDlgID ;
	BOOL			m_bCreate ;

	CDlgQuery			m_DlgQuery ;
	CDlgContact			m_DlgContact ;
	CDlgFriend			m_DlgFriend ;
	CDlgMpcGoods		m_DlgMpcGoods ;
	CDlgTrade			m_DlgTrade ;
	CDlgSetup			m_DlgSetup ;
	CDlgGroup			m_DlgGroup ;
	CDlgTalk			m_DlgTalk ;
	CDlgNpcBuy			m_DlgNpcBuy ;
	CDlgDepot			m_DlgDepot ;
	CDlgMagic			m_DlgMagic ;
	CDlgXp				m_DlgXp ;
	CDlgKongfu			m_DlgKongfu ;
	CDlgPk				m_DlgPk ;
	CDlgImprove			m_DlgImprove ;
	CDlgNpcFace			m_DlgNpcFace ;
	CDlgEmbed			m_DlgEmbed ;
	CDlgMsgSend			m_DlgMsgSend ;
	CDlgMsgReceive		m_DlgMsgReceive ;
	CDlgMpcBooth		m_DlgMpcBooth ;
	CDlgHawk			m_DlgHawk ;
	CDlgLevWord			m_DlgLevWord ;
	CDlgEffigy			m_DlgEffigy ;
	CDlgLay				m_DlgLay ;
	CDlgOther			m_DlgOther ;
	CDlgNpcEquip		m_DlgNpcEquip ;
	CDlgDice			m_DlgDice ;
	CDlgDiceList		m_DlgDiceList ;
	CDlgEnemy			m_DlgEnemy ;
	CDlgInsHelp			m_DlgInsHelp ;
	CDlgMipmap			m_DlgMipmap ;
	CDlgMsg				m_DlgMsg ;
	CDlgSkill			m_DlgSkill ;
	CDlgIdentify		m_DlgIdentify ;
	CDlgProgress		m_DlgProgress ;
	CDlgEmblemBuy		m_DlgEmblemBuy ;
	CDlgQuest			m_DlgQuest ;
	CDlgMountDye		m_DlgMountDye ;
	CDlgGemRepair		m_DlgGemRepair ;

public:
	void OpenEmbed();
	void OpenNpcFace();
	void OpenImprove();
	void HeroDie();
	void HeroReborn();
	void PlayXp();
	void OnXpFull();
	void SetRecord( const char* strIniFile );
	void OpenDepot( int nNpcType, OBJID idNpc );
	void OnShellEnter();
	void OpenNpcShop ( int nNpcType, OBJID idNpc );
	enum { IDD = IDD_MAIN_DIALOG };
	CMyButton	m_BtnUpHide ;
	CMyButton	m_BtnLeftHide ;
	CMyCheck	m_RunChk ;
	CMyCheck	m_PkChk ;
	CMyCheck	m_HeadChk ;
	CMyCheck	m_StandChk ;
	CMyGrid		m_GoodBox ;
	CMyButton	m_EquipBtn ;
	CMyButton	m_QueryBtn ;
	CMyButton	m_GoodBtn ;
	CMyButton	m_SetupBtn ;
	CMyButton	m_ActBtn ;
	CMyButton	m_ChatBtn ;
	CMyButton	m_GroupBtn ;
	CMyButton	m_FriendBtn ;
	CMyImage	m_MagicImg ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

public:
	void WriteRecord();
	void OpenDice( BOOL bOpen );
	void OpenLay();
	void OpenEffigy();
	void OpenBooth( BOOL bOwner );

	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnMove(int x, int y);
	afx_msg void OnMainQuery();
	afx_msg void OnMainGood();
	afx_msg void OnMainSetup();
	afx_msg void OnMainChat();
	afx_msg void OnMainGroup();
	afx_msg void OnMainMagic();
	afx_msg void OnMainFriend();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMainAct();
	afx_msg void OnMainRun();
	afx_msg void OnMainMap();
	afx_msg void OnMainGoodbox();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnChkHead();
	afx_msg void OnChkRun();
	afx_msg void OnMainStand();
	afx_msg void OnChkPk();
	afx_msg void OnBtnLeftHide();
	afx_msg void OnBtnUpHide();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	void HideTip();
	DECLARE_MESSAGE_MAP()
};

#endif
