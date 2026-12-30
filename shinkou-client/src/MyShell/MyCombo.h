#if !defined(AFX_MYCOMBO_H__055278BE_217C_49C2_947E_54B6D33E54A7__INCLUDED_)
#define AFX_MYCOMBO_H__055278BE_217C_49C2_947E_54B6D33E54A7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyScrollButton.h"

class CMyCombo : public CEdit
{
public:
	CMyCombo();

public:
	struct MyComboParameter
	{
		CPoint m_Pnt ;
		CPoint m_IntPnt ;
		CMyBitmap m_Bmp ;
		int m_nWidth ;
		int m_nHeight ;
		BYTE m_btRightLeft ;
		BYTE m_btEndCharPos ;
		int m_nSelNum ;
		BOOL m_bBorder ;
		BOOL m_bChinese;
	} m_CobPar ;
	struct MyComboFont
	{
		BYTE m_btFontWidth ;
		CPoint m_StartPoint ;
		CPoint m_EndPoint ;
		CPoint m_OffsetPoint ;
		DWORD  m_dwFontColor ;
		DWORD  m_dwBackColor ;
	} m_CobFnt ;
	int m_nUnknown[4] ;
	CMyScrollButton m_DrpBtn ;
	int m_nUnknown2 ;
public:

	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

public:
	BOOL Init ( int xPos, int yPos, char *FileName = NULL, DWORD dwFontColor = 0xffffff, DWORD dwBackColor = 0x000000 );
	void ShowSel();
	void ShowChar();
	void Show ( int x, int y );
	virtual ~CMyCombo();
	void EnableChinese( BOOL bChinese );

protected:
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);

	DECLARE_MESSAGE_MAP()
};

#endif
