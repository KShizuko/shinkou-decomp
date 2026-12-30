#if !defined(AFX_DLGMPCGOODS_H__93A5C16D_1A12_482A_8C65_E2BB4658DAEE__INCLUDED_)
#define AFX_DLGMPCGOODS_H__93A5C16D_1A12_482A_8C65_E2BB4658DAEE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyGrid.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyCheck.h"
#include "MyImage.h"
#include "DlgBag.h"

class CDlgMpcGoods : public CDialog
{
public:
	void Show();
	CDlgMpcGoods(CWnd* pParent = NULL);
	BOOL	m_bShow ;
	CDlgBag	m_DlgBag ;
private:
	CPoint		m_Pnt ;
	int 		m_nPntX ;
	BYTE		m_btCurPage ;
	DWORD				m_dwLastShowTime ;
	float				m_fFrameStep ;
	BOOL				m_nFrameMode ;
	CPoint		m_PickUpMousePnt ;
	int			m_nPickUpItemPosition ;
	OBJID		m_nPickUpItemID ;
	int			m_nMouseMovePosition ;
public:
	void SetGridContain ();
	void FlashEquip ();
	void SetPickUpItemID ( OBJID nItemID ) { m_nPickUpItemID = nItemID ; }
	CPoint GetPickUpMousePnt () { return m_PickUpMousePnt ; }
	int GetPickUpPosition () { return m_nPickUpItemPosition ; }
	int GetMouseMovePosition () { return m_nMouseMovePosition ; }
	void HeroEquipItem ( int nPosition );
	afx_msg void OnChkPage1 ();
	void SetPageCheck ( BYTE btPage, BYTE btValue );
	enum { IDD = IDD_DIALOG_MPCGOODS };
	CMyStatic	m_StaDef ;
	CMyStatic	m_StaAtk ;
	CMyStatic	m_StaMana ;
	CMyStatic	m_StaLife ;
	CMyStatic	m_StaMagicDef ;
	CMyStatic	m_StaMagicAtk ;
	CMyCheck	m_ChkPage3 ;
	CMyCheck	m_ChkPage2 ;
	CMyCheck	m_ChkPage1 ;
	CMyStatic	m_MpcGoodsHeavySta ;
	CMyGrid		m_MpcGoodsGri;
	CMyStatic	m_MpcGoodsMoneySta ;
	CMyButton	m_MpcGoodsCloseBtn ;
	CMyButton	m_MpcGoodsMoneyBtn ;
	CMyButton	m_BtnHelp ;
	CMyImage	m_ImgShoe ;
	CMyImage	m_ImgRWeapon ;
	CMyImage	m_ImgMount ;
	CMyImage	m_ImgOther ;
	CMyImage	m_ImgSprite ;
	CMyImage	m_ImgNeck ;
	CMyImage	m_ImgLWeapon ;
	CMyImage	m_ImgHead ;
	CMyImage	m_ImgRing ;
	CMyImage	m_ImgBody ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnMpcgoodsBtnClose();
	afx_msg void OnMpcgoodsBtnMoney();
	afx_msg void OnBtnHelp();
	afx_msg void OnChkPage2();
	afx_msg void OnChkPage3();
	DECLARE_MESSAGE_MAP()
};

#endif
