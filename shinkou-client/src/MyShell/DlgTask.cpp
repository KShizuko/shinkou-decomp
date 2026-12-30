#include "stdafx.h"
#include "MyShell.h"
#include "DlgTask.h"
#include "GameMsg.h"
#include "Hero.h"
#include "ND_Bitmap.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgTask::CDlgTask(CWnd* pParent )
	: CDialog(CDlgTask::IDD, pParent)
{
	m_bShow = false ;
	m_bMouseMove = false ;
	m_Pnt = CPoint ( 0, 0 ) ;
	m_nCloseIndex = 0 ;
	m_nTextAmount = 0 ;
	m_nLinkAmount = 0 ;
	m_nEditAmount = 0 ;
	m_nDlgHeight = 116 ;
	m_nAnswerIndex = 0 ;
	m_nEditIndex = 0 ;
	m_DlgRect = CRect ( 0, 0, 352, 175 ) ;
}


void CDlgTask::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TASK_EDT_ANSWER, m_TaskEdtAnswer);
	DDX_Control(pDX, IDC_TASK_BTN_ANSWER, m_TaskBtnAnswer);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_CloseBtn);
}


BEGIN_MESSAGE_MAP(CDlgTask, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_BN_CLICKED(IDC_TASK_BTN_ANSWER, OnTaskBtnAnswer)
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
END_MESSAGE_MAP()

LRESULT CDlgTask::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	switch ( message )
	{
	case WM_ENABLE:
		if ( wParam )
		{
			InitTaskDialog () ;
		}
		else
		{
			ResetTaskDialog() ;			
		}
		m_bShow = wParam ;
		break ;
	case WM_COMMAND:
		if ( wParam == 2 )
		{
			return true ;
		}
		else if ( wParam == 1 )
		{
			return true ;
		}
		break ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgTask::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;

	return g_StockBrush ;
}

BOOL CDlgTask::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgTask::GetWindowRect ( rect ) ;
	
	m_TaskEdtAnswer.Init ( rect.left, rect.top, NULL, 0, 0xffffff ) ;

	m_TaskBtnAnswer.Init ( rect.left, rect.top, "Button0") ;
	m_CloseBtn.Init ( rect.left, rect.top, "Button540" ) ;
	
	return TRUE;
}

void CDlgTask::OnMove(int x, int y) 
{
	CDialog::OnMove(x, y);
	
	m_Pnt.x = x ;
	m_Pnt.y = y ;
	
}

void CDlgTask::InitTaskDialog()
{
	m_nPicIndex = -1 ;
	m_TaskEdtAnswer.EnableWindow ( false ) ;
	m_TaskBtnAnswer.EnableWindow ( false ) ;
	int nAmount = g_objHero.GetTaskDialogLineAmount () ;
	if ( nAmount > 0 )
	{
		m_nAnswerAmount = 0 ;
		for ( int j = 0; j < nAmount; j++ )
		{
			TaskDialogLine* pLine = g_objHero.GetTaskDialogLineByIndex ( j ) ;
			if ( pLine->nType == _TASKDIALOG_LINK || pLine->nType == _TASKDIALOG_EDIT )
				m_nAnswerAmount++ ;
		}
		for ( int i = 0; i < nAmount; i++ )
		{
			TaskDialogLine* pLine = g_objHero.GetTaskDialogLineByIndex ( i ) ;
			switch ( pLine->nType )
			{
			case _TASKDIALOG_TEXT:	
				if ( pLine->szStr ) 
				{
					strcpy ( m_TaskText[m_nTextAmount].strText, pLine->szStr ) ;
					this->SetLineIndex ( 0 ) ;
					m_nTextAmount++ ;
				}
				break ;
			case _TASKDIALOG_LINK:
				if ( pLine->szStr )
				{
					m_nAnswerIndex++ ;
					strcpy ( m_TaskLink[m_nLinkAmount].strText, pLine->szStr ) ;
					this->SetLineIndex ( 1 ) ;
					m_TaskLink[m_nLinkAmount].nIndex = pLine->nIndex ;
					m_nLinkAmount++ ;
				}
				break ;
			case _TASKDIALOG_EDIT:
				{
					m_nAnswerIndex++ ;
					m_nEditIndex = m_nAnswerIndex ;
					m_TaskEdtAnswer.EnableWindow ( true ) ;
					m_TaskBtnAnswer.EnableWindow ( true ) ;
					strcpy ( m_TaskEdit.strTitle, pLine->szStr ) ;
					m_TaskEdit.nIndex = pLine->nIndex ;
					m_TaskEdit.dwData = pLine->dwData ;
					this->SetLineIndex ( 2 ) ;
					m_nEditAmount++ ;
				}
				break ;
			case _TASKDIALOG_PIC:
				m_nPicIndex = pLine->dwData ;
				break ;
			case _TASKDIALOG_DEFAULT:
				m_nCloseIndex = pLine->nIndex ;
				break ;
			}
		}
	}
}

void CDlgTask::ResetTaskDialog()
{
	m_nCloseIndex = 0 ;
	m_nTextAmount = 0 ;
	m_nLinkAmount = 0 ;
	m_nEditAmount = 0 ;
	m_nDlgHeight = 116 ;
	m_nAnswerIndex = 0 ;
	m_nEditIndex = 0 ;
	m_TaskEdtAnswer.SetWindowText ( NULL ) ;
}

void CDlgTask::SetLineIndex(BYTE btType)
{
	switch ( btType )
	{
	case 0:
		{
			int	nSingle = 0;
			int nLineNum = 0 ;
			int nLineIndex = 1 ;
			int i ;
			m_TaskText[m_nTextAmount].nLineIndex [0] = 0 ;
			for ( i = 0; i < strlen ( m_TaskText[m_nTextAmount].strText ); i++ )
			{
				if ( m_TaskText[m_nTextAmount].strText[i] < 0 )
					nSingle++;
				nLineNum++;
				if ( nLineNum >= TEXT_LIMIT ) 
				{
					if ( strcmp( g_objGameDataSet.GetStr ( 10657 ), "English" ) == 0 )
					{
						for ( int j = i; j >= 0; j-- )
						{
							if ( m_TaskText[m_nTextAmount].strText[j] == ' ' )
							{
								i -= i - j;
								break;
							}
						}
					}
					nLineNum = 0 ;
					if ( nSingle % 2 != 0 )
						i-- ;
					nSingle = 0 ;
					m_TaskText[m_nTextAmount].nLineIndex [nLineIndex] = i + 1 ;
					nLineIndex++ ;
				}
			}
			m_TaskText[m_nTextAmount].nLineNum = nLineIndex ;
			if ( nSingle % 2 == 0 )
			{
				m_TaskText[m_nTextAmount].nLineIndex [nLineIndex] = i + 1 ;
			}
			else
			{
				m_TaskText[m_nTextAmount].nLineIndex [nLineIndex] = i ;
			}
		}
		break ;
	case 1:
		{
			int	nSingle = 0;
			int nLineNum = 0 ;
			int nLineIndex = 1 ;
			int i ;
			m_TaskLink[m_nLinkAmount].nLineIndex [0] = 0 ;
			int nLastHeight = m_nDlgHeight ;
			for ( i = 0; i < strlen ( m_TaskLink[m_nLinkAmount].strText ); i++ )
			{
				if ( m_TaskLink[m_nLinkAmount].strText[i] < 0 )
					nSingle++;
				nLineNum++;
				if ( nLineNum >= LINK_LIMIT ) 
				{
					if ( strcmp( g_objGameDataSet.GetStr ( 10657 ), "English" ) == 0 )
					{
						for ( int j = i; j >= 0; j-- )
						{
							if ( m_TaskLink[m_nLinkAmount].strText[j] == ' ' )
							{
								i -= i - j;
								break;
							}
						}
					}
					if ( nLineNum != strlen ( m_TaskLink[m_nLinkAmount].strText ) )
						m_nDlgHeight += 18 ;
					nLineNum = 0 ;
					if ( nSingle % 2 != 0 )
						i-- ;
					nSingle = 0 ;
					m_TaskLink[m_nLinkAmount].nLineIndex [nLineIndex] = i + 1 ;
					nLineIndex++ ;
				}
			}
			m_TaskLink[m_nLinkAmount].nLineNum = nLineIndex ;
			if ( nSingle % 2 == 0 )
			{
				m_TaskLink[m_nLinkAmount].nLineIndex [nLineIndex] = i + 1 ;
			}
			else
			{
				m_TaskLink[m_nLinkAmount].nLineIndex [nLineIndex] = i ;
			}
			
			m_TaskLink[m_nLinkAmount].Rect = CRect( 82, nLastHeight, 82 + 216, m_nDlgHeight + 18 ) ;
			m_nDlgHeight += 18 ;
		}
		break ;
	case 2:
		{
			CRect rect ;
			m_TaskEdtAnswer.GetWindowRect ( rect ) ;
			m_TaskEdtAnswer.MoveWindow ( 82,
										 m_nDlgHeight + 18,
										 rect.Width (),
										 rect.Height (),
										 true ) ;
			m_TaskBtnAnswer.MoveWindow ( rect.Width () + 82,
										 m_nDlgHeight + 18,
										 50,
										 20,
										 true ) ;
			CDlgTask::GetWindowRect ( rect ) ;
			m_TaskEdtAnswer.Init ( rect.left, rect.top, "Edit230", 0, 0xffffff ) ;
			m_TaskEdtAnswer.SetLimitText ( m_TaskEdit.dwData ) ;
			m_TaskBtnAnswer.Init ( rect.left, rect.top, "Button0" ) ;
			m_nDlgHeight += 44 ;
		}
		break ;
	}
}

void CDlgTask::Show()
{
	int ShowHeight = 0 ;
	int j = 0;
	int i ;
	CAni* pShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
												   "Dialog23",
												   EXIGENCE_IMMEDIATE ) ;
	if ( pShowAni != NULL )
	{
			pShowAni->Show( 0,
							m_Pnt.x - 36,
							m_Pnt.y ) ;
			pShowAni->ShowEx( 1,
							  m_Pnt.x,
							  m_Pnt.y + 71,
							  m_DlgRect,
							  352,
							  m_nDlgHeight - 71 ) ;
			pShowAni->Show (2, m_Pnt.x, m_Pnt.y + m_nDlgHeight);
	}
	else 
		return ;

	if ( m_nPicIndex != -1 )
	{
		CAni* FaceAni = g_objGameDataSet.GetNpcFaceIcon ( m_nPicIndex,
														  EXIGENCE_IMMEDIATE ) ;
		if ( FaceAni != NULL )
		{
			m_PicSize = FaceAni->GetSize ( 0 ) ;
			FaceAni->ShowEx ( 0,
							  m_Pnt.x + 10,
							  m_Pnt.y + 30,
							  CRect ( 0, 0, m_PicSize.iWidth, m_PicSize.iHeight ), 
							  HEADPIC_WIDTH,
							  HEADPIC_HEIGHT ) ;
		}
	}

	for ( i = 0; i < m_nTextAmount; i++ )
	{
		for ( j = 0; j < m_TaskText[i].nLineNum; j++ )
		{
			char tempChar[TEXT_LIMIT + 1];
			strncpy ( tempChar,
					  m_TaskText[i].strText + m_TaskText[i].nLineIndex[j],
					  m_TaskText[i].nLineIndex[j + 1] - m_TaskText[i].nLineIndex[j] ) ;
			if ( m_TaskText[i].nLineIndex[j + 1] - m_TaskText[i].nLineIndex[j] == TEXT_LIMIT )
				tempChar[TEXT_LIMIT] = NULL ;
			else
				tempChar[m_TaskText[i].nLineIndex[j + 1] - m_TaskText[i].nLineIndex[j]] = NULL ;
			CMyBitmap::ShowString ( m_Pnt.x + 36,
									m_Pnt.y + 46 + ShowHeight,
									0xffff00,
									tempChar ) ;
			ShowHeight += 18 ;
		}
	}

	for ( i = 0; i < m_nLinkAmount; i++ )
	{
		ShowHeight = 0 ;

		for ( j = 0; j < m_TaskLink[i].nLineNum; j++ )
		{
			char tempChar[LINK_LIMIT + 1];
			strncpy ( tempChar,
					  m_TaskLink[i].strText + m_TaskLink[i].nLineIndex[j],
					  m_TaskLink[i].nLineIndex[j + 1] - m_TaskLink[i].nLineIndex[j] ) ;
			tempChar[m_TaskLink[i].nLineIndex[j + 1] - m_TaskLink[i].nLineIndex[j]] = NULL ;
			
			if ( m_btCurLink == i && m_bMouseMove )
				CMyBitmap::ShowString ( m_Pnt.x + m_TaskLink[i].Rect.left,
										m_Pnt.y + m_TaskLink[i].Rect.top + ShowHeight,
										0xff0000,
										tempChar ) ;
			else
				CMyBitmap::ShowString ( m_Pnt.x + m_TaskLink[i].Rect.left,
										m_Pnt.y + m_TaskLink[i].Rect.top + ShowHeight,
										0xffffff,
										tempChar ) ;
			ShowHeight += 18 * ( j + 1 ) ;
		}
	}

	if ( m_nEditAmount > 0 )
	{
		if ( m_TaskEdit.strTitle )
		{
			CRect rect, prect ;
			m_TaskEdtAnswer.GetWindowRect ( rect ) ;
			CDlgTask::GetWindowRect ( prect ) ;
			CMyBitmap::ShowString ( m_Pnt.x + ( rect.left - prect.left ),
									m_Pnt.y + ( rect.top - prect.top ) - 18,
									0xffff00,
									m_TaskEdit.strTitle ) ;
		}
		m_TaskEdtAnswer.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_TaskBtnAnswer.Show ( m_Pnt.x, m_Pnt.y ) ;
	}

	m_CloseBtn.Show ( m_Pnt.x, m_Pnt.y ) ;
}

void CDlgTask::OnMouseMove(UINT nFlags, CPoint point) 
{
	if ( m_bMouseMove )
	{
		if ( !m_TaskLink[m_btCurLink].Rect.PtInRect ( point ) )
			m_bMouseMove = false ;
	}
	else
	{
		for ( int i = 0; i < m_nLinkAmount; i++ )
		{
			if ( m_TaskLink[i].Rect.PtInRect ( point ) )
			{
				m_bMouseMove = true ;
				m_btCurLink = i ;
				return ;
			}
		}
	}
	CDialog::OnMouseMove(nFlags, point);
}

void CDlgTask::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if ( m_bMouseMove )
	{
		g_objHero.AnswerTaskDialog ( m_TaskLink[m_btCurLink].nIndex, NULL ) ;
		CDlgTask::EnableWindow ( false ) ;
	}
	else
	{
		LPARAM lParam ;
		lParam = MAKELONG ( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
		CDlgTask::GetParent ()->PostMessage ( WM_LBUTTONDOWN, nFlags, lParam ) ;
	}
	CDialog::OnLButtonDown(nFlags, point);
}

void CDlgTask::OnTaskBtnAnswer() 
{
	if ( m_TaskEdtAnswer.GetWindowTextLength () > 0 )
	{
		char strAnswer[32] ;
		m_TaskEdtAnswer.GetWindowText ( strAnswer, 32) ;
		if ( strcmp( g_objGameDataSet.GetStr ( 10657 ), "English" ) == 0 )
		{
			for ( int i = 0; i < strlen ( strAnswer ); i++ )
			{
				if ( strAnswer[i] > 0x7e || strAnswer[i] < 0x21 )
				{
					::MessageBox ( NULL, g_objGameDataSet.GetStr ( 10059 ), g_objGameDataSet.GetStr ( 10050 ), MB_ICONERROR ) ;
					m_TaskEdtAnswer.SetWindowText ( "" ) ;
					m_TaskEdtAnswer.SetFocus () ;
					return ;
				}
			}
		}
		g_objHero.AnswerTaskDialog ( m_TaskEdit.nIndex, strAnswer ) ;
		CDlgTask::EnableWindow ( false ) ;
	}
}

void CDlgTask::OnBtnClose() 
{
	g_objHero.AnswerTaskDialog ( m_nCloseIndex, NULL ) ;
	CDlgTask::EnableWindow ( false ) ;
}

void CDlgTask::OnLButtonUp(UINT nFlags, CPoint point) 
{
	LPARAM lParam ;
	lParam = MAKELONG ( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
	CDlgTask::GetParent ()->PostMessage ( WM_LBUTTONUP, nFlags, lParam ) ;
	CDialog::OnLButtonUp(nFlags, point);
}

void CDlgTask::OnRButtonDown(UINT nFlags, CPoint point) 
{
	LPARAM lParam ;
	lParam = MAKELONG ( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
	CDlgTask::GetParent ()->PostMessage ( WM_RBUTTONDOWN, nFlags, lParam ) ;
	CDialog::OnRButtonDown(nFlags, point);
}

void CDlgTask::OnRButtonUp(UINT nFlags, CPoint point) 
{
	LPARAM lParam ;
	lParam = MAKELONG ( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
	CDlgTask::GetParent ()->PostMessage ( WM_RBUTTONUP, nFlags, lParam ) ;
	CDialog::OnRButtonUp(nFlags, point);
}