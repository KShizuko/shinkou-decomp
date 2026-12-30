#include "stdafx.h"
#include "MyShell.h"
#include "MyEdit.h"

#include "ND_Bitmap.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CMyEdit::CMyEdit()
{
	m_EdtPar.m_nSelNum = 0 ;
	m_EdtPar.m_btRightLeft = 5 ;
	m_EdtPar.m_btEndCharPos = 7 ;
	m_EdtPar.m_uFrame = 0 ;
	m_EdtFnt.m_OffsetPoint = CPoint ( 1, 3 ) ;
	m_EdtFnt.m_bPassword = false ;
	m_EdtPar.m_strEditID[0] = 0 ;
	m_EdtPar.m_bMultiLine = false ;
	m_EdtPar.m_bChinese = true;
}

CMyEdit::~CMyEdit()
{
}


BEGIN_MESSAGE_MAP(CMyEdit, CEdit)
	ON_WM_DRAWITEM()
	ON_WM_LBUTTONDOWN()
	ON_WM_CHAR()
END_MESSAGE_MAP()

void CMyEdit::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	CEdit::OnDrawItem(nIDCtl, lpDrawItemStruct);
}

void CMyEdit::Show(int x, int y)
{
	m_EdtPar.m_Pnt.x = m_EdtPar.m_IntPnt.x + x ;
	m_EdtPar.m_Pnt.y = m_EdtPar.m_IntPnt.y + y ;

	if ( m_EdtPar.m_strEditID[0] != 0 )
	{
		CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
													  m_EdtPar.m_strEditID,
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->Show ( m_EdtPar.m_uFrame,
							m_EdtPar.m_Pnt.x,
							m_EdtPar.m_Pnt.y );
	}
	CMyEdit::ShowSel() ;
	CMyEdit::ShowChar() ;
}

void CMyEdit::OnLButtonDown(UINT nFlags, CPoint point)
{
	CMyEdit::SetFocus () ;
	CEdit::OnLButtonDown(nFlags, point);
}

void CMyEdit::ShowSel()
{
	if ( m_EdtPar.m_bMultiLine )
		return;

	int nSelStart = 0, nSelEnd = 0;
	CMyEdit::GetSel( nSelStart, nSelEnd );
	m_EdtPar.m_nSelNum = nSelEnd - nSelStart;
	if ( m_EdtPar.m_nSelNum <= 0 )
		return;

	m_EdtFnt.m_StartPoint = this->PosFromChar( nSelStart );
	m_EdtFnt.m_EndPoint = this->PosFromChar( nSelEnd - 1 );
	if ( m_EdtFnt.m_StartPoint.x < 0 )
		m_EdtFnt.m_StartPoint.x = 0;
	if ( m_EdtFnt.m_EndPoint.x > m_EdtPar.m_nWidth )
		m_EdtFnt.m_EndPoint.x = m_EdtPar.m_nWidth - m_EdtPar.m_btRightLeft;
	else
		m_EdtFnt.m_EndPoint.x = m_EdtFnt.m_EndPoint.x + m_EdtFnt.m_btFontWidth;

	CMyBitmap::ShowBlock ( m_EdtPar.m_Pnt.x + m_EdtFnt.m_OffsetPoint.x + m_EdtFnt.m_StartPoint.x - 1,
						   m_EdtPar.m_Pnt.y + 2,
						   m_EdtPar.m_Pnt.x + m_EdtFnt.m_OffsetPoint.x + m_EdtFnt.m_EndPoint.x - 1,
						   m_EdtPar.m_Pnt.y + m_EdtPar.m_nHeight - 6,
						   0xffffffff ) ;
}

void CMyEdit::ShowChar()
{
	if ( m_EdtPar.m_bMultiLine )
	{
		int nSelStart, nSelEnd ;
		CMyEdit::GetSel ( nSelStart, nSelEnd ) ;
		int nLineCount = CMyEdit::GetLineCount () ;
		int nLineOffset = 0 ;
		char strChar[256];
		char strShowChar[256] ;
		CMyEdit::GetWindowText ( strChar, 256 ) ;
		for ( int i = 0; i < nLineCount; i++ )
		{
			char strSelChar[256] ;
			CPoint SelPoint ;
			int nLineIndex = CMyEdit::LineIndex ( i ) ;
			strcpy ( strShowChar, strChar + nLineIndex ) ;
			int nNextIndex = CMyEdit::LineIndex ( i + 1 ) ;
			if ( nNextIndex != -1 )
				strShowChar [ nNextIndex - nLineIndex ] = '\0' ;
			CMyBitmap::ShowString ( m_EdtPar.m_Pnt.x + m_EdtFnt.m_OffsetPoint.x,
				m_EdtPar.m_Pnt.y + m_EdtFnt.m_OffsetPoint.y + nLineOffset,
				m_EdtFnt.m_dwFontColor,
				strShowChar ) ;

			if ( nSelEnd != nSelStart )
			{
				if (  nSelEnd > nLineIndex && ( nSelStart < nNextIndex || nNextIndex == -1 ) )
				{
					int nStart = ( nSelStart > nLineIndex ) ? nSelStart - nLineIndex : 0 ;
					strcpy ( strSelChar, strShowChar + nStart ) ;
					int nEnd = ( nSelEnd > nNextIndex ) ? 0 : nSelEnd - nLineIndex - nStart ;
					if ( nNextIndex == -1 )
						nEnd = nSelEnd - nLineIndex - nStart ;
					if ( 0 != nEnd )
						strSelChar [nEnd] = '\0' ;
					SelPoint = CMyEdit::PosFromChar ( nStart + nLineIndex ) ;
					SelPoint.x -= 1 ;
					CMyBitmap::ShowString ( m_EdtPar.m_Pnt.x + m_EdtFnt.m_OffsetPoint.x + SelPoint.x,
						m_EdtPar.m_Pnt.y + m_EdtFnt.m_OffsetPoint.y + nLineOffset,
						0xffff00,
						strSelChar ) ;
				}
			}
			nLineOffset += CMyBitmap::GetFontSize() ;
		}
		return;
	}

	char strChar[1024] = "";
	memset(strChar, 0L, sizeof(strChar));
	if ( 0 >= CMyEdit::GetLine ( 0, strChar, sizeof( strChar ) ) )
		return;

	int nStart = CMyEdit::CharFromPos ( CPoint ( 3, 0 ) ) ;
	int nCharNum = CMyEdit::CharFromPos ( CPoint ( m_EdtPar.m_nWidth - m_EdtPar.m_btEndCharPos, 0 ) ) - nStart ;
	if ( nCharNum <= 0 )
		return;
	if ( nCharNum > 127 )
		nCharNum = 127 ;

	char strNorChar [128] = "";
	memset(strNorChar, 0L, sizeof(strNorChar));

	if ( m_EdtFnt.m_bPassword )
	{
		for ( int i = 0; i < nCharNum; i++ )
			strNorChar[i] = '*' ;
		strNorChar[nCharNum] = 0 ;
	}
	else
	{
		strncpy( strNorChar, strChar + ( nStart < 0 ? 0 : nStart ), sizeof( strNorChar ) - 1 );
		strNorChar[nCharNum] = '\0';
	}

	CMyBitmap::ShowString ( m_EdtPar.m_Pnt.x + m_EdtFnt.m_OffsetPoint.x,
							m_EdtPar.m_Pnt.y + m_EdtFnt.m_OffsetPoint.y,
							m_EdtFnt.m_dwFontColor,
							strNorChar ) ;

	if ( m_EdtPar.m_nSelNum > 0 )
	{
		char strSelChar [128] = "";
		memset(strSelChar, 0L, sizeof(strSelChar));

		int nSelStart = 0, nSelEnd = 0;
		CMyEdit::GetSel( nSelStart, nSelEnd );
		if ( nSelStart < nStart )
		{
			m_EdtPar.m_nSelNum -= nStart - nSelStart;
			nSelStart = nStart ;
		}
		CPoint pntSel = this->PosFromChar( nSelStart );
		int nSelNum = m_EdtPar.m_nSelNum > 127 ? 127 : m_EdtPar.m_nSelNum ;
		strncpy ( strSelChar,
				  strNorChar + ( nSelStart - nStart ),
				  nSelNum );
		strSelChar[nSelNum] = 0;

		CMyBitmap::ShowString( m_EdtPar.m_Pnt.x + m_EdtFnt.m_OffsetPoint.x + ( pntSel.x - 2 ),
							   m_EdtPar.m_Pnt.y + m_EdtFnt.m_OffsetPoint.y + pntSel.y,
							   m_EdtFnt.m_dwBackColor,
							   strSelChar );
	}
}

BOOL CMyEdit::Init(int xPos, int yPos, char *EditID, DWORD dwBkColor, DWORD dwFontColor)
{
	CMyEdit::SetLimitText ( 1024 ) ;
	CRect rect;
	CMyEdit::GetWindowRect ( rect ) ;
	m_EdtPar.m_IntPnt.x = rect.left - xPos ;
	m_EdtPar.m_IntPnt.y = rect.top - yPos ;
	m_EdtPar.m_nWidth = rect.right - rect.left;
	m_EdtPar.m_nHeight = rect.bottom - rect.top ;
	m_EdtFnt.m_btFontWidth = CMyBitmap::GetFontSize () / 2 ;

	m_EdtFnt.m_dwBackColor = dwBkColor ;
	m_EdtFnt.m_dwFontColor = dwFontColor ;

	if ( EditID )
	{
		strcpy ( m_EdtPar.m_strEditID, EditID ) ;
	}

	return true ;
}

void CMyEdit::SetOffset(CPoint offsetPnt)
{
	m_EdtFnt.m_OffsetPoint = offsetPnt ;
}

void CMyEdit::SetPasswordType( )
{
	m_EdtFnt.m_bPassword = true ;
}

void CMyEdit::SetMultiLine( BOOL bMultiLine )
{
	m_EdtPar.m_bMultiLine = bMultiLine ;
}

void CMyEdit::GoNextLine()
{
	if ( m_EdtPar.m_nHeight / CMyBitmap::GetFontSize () - 2 >= CMyEdit::GetLineCount () )
	{
		char strChar[256];
		char strTemp[256];
		CMyEdit::GetWindowText ( strChar, 256 ) ;
		int nS, nE ;
		CMyEdit::GetSel ( nS, nE ) ;
		strcpy ( strTemp, strChar + nS ) ;
		strcpy ( strChar + nS, "\r\n" ) ;
		strcpy ( strChar + nS + 2, strTemp ) ;
		CMyEdit::SetWindowText ( strChar ) ;
		CMyEdit::SetSel ( nS + 2, nS + 2 ) ;
	}
}

void CMyEdit::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if ( m_EdtPar.m_bMultiLine && nChar == 13 )
		CMyEdit::GoNextLine () ;

	if ( nFlags == 0 && !m_EdtPar.m_bChinese )
		return;

	CEdit::OnChar(nChar, nRepCnt, nFlags);
}

void CMyEdit::EnableChinese( BOOL bChinese )
{
	m_EdtPar.m_bChinese = bChinese;
}
