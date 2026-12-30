#include "stdafx.h"
#include "MyShell.h"
#include "MyCombo.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CMyCombo::CMyCombo()
{
	m_CobFnt.m_OffsetPoint.x = 3 ;
	m_CobFnt.m_OffsetPoint.y = 3 ;
	m_CobPar.m_btRightLeft = 5 ;
	m_CobPar.m_btEndCharPos = 10 ;
	m_CobPar.m_bBorder = false ;
	m_CobPar.m_bChinese = true;
}

CMyCombo::~CMyCombo()
{
	m_CobPar.m_Bmp.Destroy () ;
}


BEGIN_MESSAGE_MAP(CMyCombo, CEdit)
	ON_WM_KEYDOWN()
	ON_WM_CHAR()
END_MESSAGE_MAP()

void CMyCombo::Show(int x, int y)
{
	m_CobPar.m_Pnt.x = m_CobPar.m_IntPnt.x + x ;
	m_CobPar.m_Pnt.y = m_CobPar.m_IntPnt.y + y ;

	if ( m_CobPar.m_bBorder )
		m_CobPar.m_Bmp.Show ( m_CobPar.m_Pnt.x,
							  m_CobPar.m_Pnt.y) ;

	CMyCombo::ShowSel();
	CMyCombo::ShowChar();
}

void CMyCombo::ShowSel()
{
	int nSelStart = 0, nSelEnd = 0;
	CMyCombo::GetSel( nSelStart, nSelEnd );
	m_CobPar.m_nSelNum = nSelEnd - nSelStart;
	if ( m_CobPar.m_nSelNum <= 0 )
		return;

	m_CobFnt.m_StartPoint = this->PosFromChar( nSelStart );
	m_CobFnt.m_EndPoint = this->PosFromChar( nSelEnd - 1 );
	if ( m_CobFnt.m_StartPoint.x < 0 )
		m_CobFnt.m_StartPoint.x = 0;
	if ( m_CobFnt.m_EndPoint.x > m_CobPar.m_nWidth )
		m_CobFnt.m_EndPoint.x = m_CobPar.m_nWidth - m_CobPar.m_btRightLeft;
	else
		m_CobFnt.m_EndPoint.x = m_CobFnt.m_EndPoint.x + m_CobFnt.m_btFontWidth;

	CMyBitmap::ShowBlock ( m_CobPar.m_Pnt.x + m_CobFnt.m_StartPoint.x,
						   m_CobPar.m_Pnt.y,
						   m_CobPar.m_Pnt.x + m_CobFnt.m_EndPoint.x,
						   m_CobPar.m_Pnt.y + m_CobPar.m_nHeight,
						   m_CobFnt.m_dwFontColor ) ;
}

void CMyCombo::ShowChar()
{
	char strChar[1024] = "";
	memset(strChar, 0L, sizeof(strChar));
	if ( 0 >= CMyCombo::GetLine ( 0, strChar, sizeof( strChar ) ) )
		return;

	int nStart = CMyCombo::CharFromPos ( CPoint ( 3, 0 ) ) ;
	int nCharNum = CMyCombo::CharFromPos ( CPoint ( m_CobPar.m_nWidth - m_CobPar.m_btEndCharPos, 0 ) ) - nStart ;
	if ( nCharNum <= 0 )
		return;

	char strNorChar [128] = "";
	strncpy( strNorChar, strChar + ( nStart < 0 ? 0 : nStart ), sizeof( strNorChar ) - 1 );
	if ( nCharNum < 127 )
		strNorChar[nCharNum] = '\0';
	else
		strNorChar[127] = '\0';

	CMyBitmap::ShowString ( m_CobPar.m_Pnt.x + m_CobFnt.m_OffsetPoint.x,
							m_CobPar.m_Pnt.y + m_CobFnt.m_OffsetPoint.y,
							m_CobFnt.m_dwFontColor,
							strNorChar ) ;

	if ( m_CobPar.m_nSelNum > 0 )
	{
		char strSelChar [128] = "";
		memset(strSelChar, 0L, sizeof(strSelChar));

		int nSelStart = 0, nSelEnd = 0;
		CMyCombo::GetSel( nSelStart, nSelEnd );
		if ( nSelStart < nStart )
		{
			m_CobPar.m_nSelNum -= nStart - nSelStart;
			nSelStart = nStart ;
		}
		CPoint pntSel = this->PosFromChar( nSelStart );
		int nSelNum = m_CobPar.m_nSelNum > 127 ? 127 : m_CobPar.m_nSelNum ;
		strncpy ( strSelChar,
				  strNorChar + ( nSelStart - nStart ),
				  nSelNum );
		strSelChar[nSelNum] = 0;

		CMyBitmap::ShowString ( m_CobPar.m_Pnt.x + ( pntSel.x - 2 ) + m_CobFnt.m_OffsetPoint.x,
								m_CobPar.m_Pnt.y + m_CobFnt.m_OffsetPoint.y + pntSel.y,
								0xffff,
								strSelChar ) ;
	}
}

void CMyCombo::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
}

BOOL CMyCombo::Init(int xPos, int yPos, char *FileName, DWORD dwFontColor, DWORD dwBackColor )
{
 	CMyCombo::SetLimitText ( 1024 ) ;
	CRect rect;
	CMyCombo::GetWindowRect ( rect ) ;
	m_CobPar.m_IntPnt.x = rect.left - xPos ;
	m_CobPar.m_IntPnt.y = rect.top - yPos ;
	m_CobPar.m_nWidth = rect.right - rect.left ;
	m_CobPar.m_nHeight = rect.bottom - rect.top ;
	m_CobFnt.m_btFontWidth = CMyBitmap::GetFontSize ( ) / 2 + 2;

	m_CobFnt.m_dwFontColor = dwFontColor ;
	m_CobFnt.m_dwBackColor = dwBackColor ;

	if ( FileName )
	{
		char DrpName [128] ;
		int len = strlen ( FileName ) ;
		strncpy ( DrpName, FileName, len - 4 ) ;
		DrpName [len - 4] = 0 ;
		strcat ( DrpName, "Drp" ) ;
		strcat ( DrpName, FileName + len - 4 ) ;

		if ( !m_DrpBtn.Load ( DrpName ) )
			return false ;
		if ( !m_CobPar.m_Bmp.Load ( FileName ) )
			return false ;
		m_CobPar.m_bBorder = true ;
		return true ;
	}
	return true ;
}

LRESULT CMyCombo::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == 0x14F || message == 0x150 )
		return 1 ;
	return CEdit::WindowProc(message, wParam, lParam);
}

void CMyCombo::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	switch ( nChar )
	{
	case 38:
		CMyCombo::GetParent()->PostMessage ( WM_VSCROLL, SB_LINEUP ) ;
		return ;
	case 40:
		CMyCombo::GetParent()->PostMessage ( WM_VSCROLL, SB_LINEDOWN ) ;
		return ;
	}
	CEdit::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CMyCombo::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) 
{	
	if ( nFlags == 0 && !m_CobPar.m_bChinese )
		return;

	CEdit::OnChar(nChar, nRepCnt, nFlags);
}

void CMyCombo::EnableChinese( BOOL bChinese )
{
	m_CobPar.m_bChinese = bChinese;
}
