#if !defined(AFX_MYEDIT_H__F0A4A4E3_5C62_4B1A_9D57_3E5B8C2D6A19__INCLUDED_)
#define AFX_MYEDIT_H__F0A4A4E3_5C62_4B1A_9D57_3E5B8C2D6A19__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class CMyEdit : public CEdit
{
public:
	CMyEdit();

public:
private:
	struct MyEditParameter
	{
		CPoint m_Pnt ;
		CPoint m_IntPnt ;
		int m_nWidth ;
		int m_nHeight ;
		int m_nSelNum ;
		BYTE m_btRightLeft ;
		BYTE m_btEndCharPos ;
		DWORD m_dwSelColor ;
		UINT m_uFrame ;
		char m_strEditID[64] ;
		BOOL	m_bMultiLine ;
		BOOL	m_bChinese;
	} m_EdtPar ;
	struct MyEditFont
	{
		BOOL m_bPassword ;
		BYTE m_btFontWidth ;
		int m_nCharNum ;
		CPoint m_StartPoint ;
		CPoint m_EndPoint ;
		CPoint m_OffsetPoint ;
		DWORD m_dwFontColor ;
		DWORD m_dwBackColor ;
	} m_EdtFnt ;
	public:

	public:
		void SetMultiLine ( BOOL bMultiLine );
		void GoNextLine ();
		void SetPasswordType( );
		void SetOffset ( CPoint offsetPnt );
		BOOL Init ( int xPos, int yPos, char *EditID = NULL, DWORD dwBkColor = 0x000000, DWORD dwFontColor = 0xffffff );
		void ShowSel();
		void ShowChar();
		void Show( int x, int y );
		void EnableChinese( BOOL bChinese );
		virtual ~CMyEdit();

	protected:
		afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
		afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
		afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);

		DECLARE_MESSAGE_MAP()
};

#endif
