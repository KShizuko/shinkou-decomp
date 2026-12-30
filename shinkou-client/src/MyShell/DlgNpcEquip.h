#if !defined(AFX_DLGNPCEQUIP_H__46045E5D_C390_4D48_9FB2_AC710C9C9CFC__INCLUDED_)
#define AFX_DLGNPCEQUIP_H__46045E5D_C390_4D48_9FB2_AC710C9C9CFC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyImage.h"
#include "MyStatic.h"

class CDlgNpcEquip : public CDialog
{
public:
	void Show();
	CDlgNpcEquip(CWnd* pParent = NULL);
	BOOL	m_bShow ;
private:
	CPoint		m_Pnt ;
	int 		m_nPntX ;
	DWORD				m_dwLastShowTime ;
	float				m_fFrameStep ;
	int					m_nFrameMode ;

	int					m_nMouseMovePosition ;

public:
	int GetMouseMovePosition();
	void SetNpcEquip();
	void SetNpcInfo();
	enum { IDD = IDD_DIALOG_NPCEQUIP };
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaName;
	CMyStatic	m_StaDuke;
	CMyImage	m_ImgFace;
	CMyImage	m_ImgShoe;
	CMyImage	m_ImgWeapon;
	CMyImage	m_ImgMount;
	CMyImage	m_ImgOther;
	CMyImage	m_ImgNumen;
	CMyImage	m_ImgNeck;
	CMyImage	m_ImgLWeapon;
	CMyImage	m_ImgHead;
	CMyImage	m_ImgGear;
	CMyImage	m_ImgBody;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnNpcequipClose();
	DECLARE_MESSAGE_MAP()
};

#endif