#if !defined(AFX_MYSHELLDLG_H__61E22FCF_BADA_42B3_A353_20C540D23727__INCLUDED_)
#define AFX_MYSHELLDLG_H__61E22FCF_BADA_42B3_A353_20C540D23727__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "Item.h"
#include "Ani.h"
#include "TestStatic.h"

#include "DlgLogin.h"
#include "DlgRoleCreate.h"
#include "DlgMain.h"
#include "DlgConfirm.h"
#include "DlgTask.h"
#include "DlgTitleBar.h"
#include "MyImage.h"
#include "MyButton.h"
#include "DlgLog.h"
#include "DlgLogo.h"

inline BOOL ShellTipJobFits ( int nRequired, DWORD dwProfession )
{
	BOOL bMatch = true ;
	int nClass = ( nRequired % 1000 ) / 10 ;
	if ( nClass == 19 )
	{
		if ( ( dwProfession % 1000 ) / 10 < 10 )
			bMatch = false ;
	}
	else if ( nClass != ( ( int )dwProfession % 1000 ) / 10 )
		bMatch = false ;
	return ( ( int )dwProfession % 10 >= nRequired % 10 ) && bMatch ;
}

inline int ShellTipWrapDesc ( const char* pszDesc, BOOL bEnglish, int* pnCharIndex )
{
	if ( strlen ( pszDesc ) == 0 )
		return 0 ;
	int nDescLine = 0 ;
	int nDouble = 0 ;
	int nChars = 0 ;
	int i = 0 ;
	do
	{
		if ( ( signed char )pszDesc[i] < 0 )
			nDouble++ ;
		nChars++ ;
		if ( nChars >= 20 )
		{
			if ( bEnglish )
			{
				for ( int j = i; j >= 0; j-- )
				{
					if ( pszDesc[j] == '~' )
					{
						i = j ;
						break ;
					}
				}
			}
			nDescLine++ ;
			pnCharIndex[nDescLine] = ( nDouble % 2 == 0 ) ? i + 1 : i ;
			nChars = 0 ;
			nDouble = 0 ;
		}
		i++ ;
	}
	while ( ( UINT )i < strlen ( pszDesc ) ) ;
	if ( nChars < 20 && nChars != 0 )
	{
		nDescLine++ ;
		pnCharIndex[nDescLine] = i ;
	}
	return nDescLine ;
}

class CPlayer ;
class CMyShellDlg : public CDialog
{
public:
	void RealExit();
	BOOL ProcessHotkey ( int nKey );
	void MoveDlg();
	void SetQUseItemNum();
	void FlashQUseMagic();
	void SetScreenMode( BYTE btType, BOOL bBegin = true );
	void OnIconQUse ( LPARAM lParam );
	void ShowMessage( CItem* pItem, int nItemNum = 0 , BOOL bShowDur = true);
	void ShowHelpDlg( LPARAM lParam );
	void OnIconBuy(LPARAM lParam );
	void OnIconUse ( LPARAM lParam );
	void PickMapItem ( OBJID ItemID, int nPosx, int nPosy);
	void DropMapItem( int nPosx, int nPosy );
	void OnExit ( UINT uType = 0 );
	void OnMpcGoodsClose();
	void OnIconTrade( LPARAM lParam );
	void OnIconDrop( LPARAM lParam );
	void ShowPickUpIcon();
	void OnIconPickUp( LPARAM lParam );
	void ShowMsgDlg ();
	void SetMsgDlgPnt ( LPARAM lParam, int nWidth );
	void CreateRole( BYTE btRoleType ) ;
	void StartGame();
	void ProcessMouseHold();
	void HideAllDlg();
	void ShowNoticeImg();
	BOOL IsEquipmentLow();
	CDlgLogin	m_DlgLogin ;
	CDlgRoleCreate m_DlgRoleCreate ;
	CDlgMain	m_DlgMain ;
	CDlgConfirm	m_DlgConfirm ;
	CDlgTask	m_DlgTask ;
	CDlgTitleBar m_DlgTitleBar ;
	CDlgLog		m_DlgLog ;
	BOOL		m_bLogin ;
	BOOL		m_bWait ;
	BOOL		m_bRoleCreate ;
	DWORD		m_dwReserved ;
	CPoint		m_MsgDlgPnt ;
	CPoint		m_StaticPoint[23] ;
	UINT		m_uMsgDlgType ;
	DWORD		m_dwMsgDlgOwner ;
	BYTE		m_btStaticID ;
	BOOL		m_bIconFix ;
	CRect		m_InitDlgRect ;
	BOOL		m_bDlgMove ;
	int			m_nScreenMode ;
	DEVMODE		m_OldDeviceMode ;
	CPoint		m_IconMousePnt ;
	CPoint		m_IconShowPnt ;
	OBJID		m_IconTypeID ;
	OBJID		m_IconRealID ;
	DWORD		m_IconIndex ;
	UINT		m_PickUpDlgID ;
	BYTE		m_btIconType ;
	OBJID		m_MagicID ;
	OBJID		m_DisMagicID ;
	OBJID		m_XpID ;
	UINT		m_uCurSkill ;
	CFont*		m_pGameFont ;
	char		m_strOwnerIni[128] ;
	DWORD		m_dwScale ;
	BOOL		m_bAutoMagicAtk ;
	OBJID		m_AutoMagicID ;
	OBJID		m_AutoTargetID ;
	int			m_nFacWordValue ;
	int			m_nImptIndex ;
	int			m_nDropIndex ;
	CPoint		m_DropPnt ;
	BOOL		m_bExpShow ;
	BOOL		m_bExit ;
	BOOL		m_bLbuttonDown ;
	BOOL		m_bLbuttonHold ;
	DWORD		m_dwLastBtnDTime ;
	BOOL		m_bInitSuc ;
	BOOL		m_bSysMsg ;
	BOOL		m_bHeadClosed ;
	DWORD		m_dwMapWasHidden ;
	DWORD		m_dwItemUsed ;
	int			m_nRequestKind ;
	DWORD		m_dwRequestTime ;
	DWORD		m_dwUplevTime ;
	HANDLE		m_hReserved ;
	UINT		m_uCmd ;
	HCURSOR		m_hCursorHand ;
	HCURSOR		m_hCursorPk ;
	HCURSOR		m_hCursorFriend ;
	HCURSOR		m_hCursorPoint ;
	HCURSOR		m_hCursorNpc ;
	CMyImage	m_ImgWarn ;
	CMyImage	m_ImgUplev ;
	CMyImage	m_ImgRequest ;
	CMyImage	m_ImgHelp ;
	CMyButton	m_BtnSysHide ;
	CMyButton	m_BtnMsgHide ;
	CMyShellDlg(CWnd* pParent = NULL);
	enum {CMD_NORMAL=0, CMD_MARRIAGE, CMD_DIVORCE,
			CMD_ATK, CMD_FRDMAKE, CMD_FRDBREAK,
				CMD_TEMJOIN, CMD_TEMINVITE,
					CMD_FACJOIN, CMD_FACINVITE,
						CMD_TALK,
							CMD_FREEZE, CMD_UNFREEZE, CMD_SELFUNFREEZE,
								CMD_TRADE, CMD_LAY, CMD_MPCCOURT, CMD_DELNPC,
									CMD_NPCEQUIP,
										CMD_ESCORT, CMD_ADDALLY, CMD_TEACHERREQ};private:
	enum { IDD = IDD_MYSHELL_DIALOG };
	CTestStatic	m_stcBg;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
public:
	afx_msg void OnTimer(UINT_PTR nIDEvent);
protected:
	HICON m_hIcon;
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg LRESULT OnMyMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMove(int x, int y);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnBtnSyshide();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnBtnMsghide();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnImgRequest();
	afx_msg void OnImgUplev();
	afx_msg void OnImgWarn();
	DECLARE_MESSAGE_MAP()

public:
};

#endif
