#if !defined(AFX_DLGTALK_H__7B85476C_7BD6_463E_A558_EEE57C74B29A__INCLUDED_)
#define AFX_DLGTALK_H__7B85476C_7BD6_463E_A558_EEE57C74B29A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyCombo.h"
#include "MyEdit.h"
#include "MyButton.h"
#include "MyProgress.h"
#include "MenuTalk.h"

#include "Player.h"

const int _MAX_WORDS_PS = 1 ;
class CDlgTalk : public CDialog
{
public:
	void SetTalkTarget( CPlayer* pTalkTarget );
	void SetTalkMode( UINT uTalkMode);
	void Show();
	CDlgTalk(CWnd* pParent = NULL);

	BOOL				m_bShow ;
	UINT				m_uTalkMode ;
	char				m_strTargetName[5][16] ;
	UINT				m_uTargetTalkMode[5] ;
	int					m_nTargetAmount ;
	int					m_nCurTargetIndex ;
	CMenuTalk			m_MenuTalk ;
private:
	CBrush				m_Brush ;
	CPoint				m_Pnt ;
	CListBox			m_ListBox ;
	DWORD				m_dwLastTime ;
	int					m_nListAmount ;
	int					m_nListIndex ;
	OBJID				m_TalkPlayerID ;
	UINT				m_uAddBtnMode ;
	UINT				m_uDelIndex ;
	CRect				m_PrgRect ;
	BOOL				m_bMouseMove ;
public:
	enum { IDD = IDD_DIALOG_TALK };
	CMyProgress	m_PrgExp ;
	CMyCombo	m_TalkDataCob ;
	CMyEdit		m_TalkNameEdt ;
	CMyButton	m_TalkModeImg ;
	CMyButton	m_TalkSendBtn ;
	void DeleteTalkTarget();

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

public:
	void CycleTalkChannel( int nDir );
	void CycleTalkTarget( int nDir );
	void SetTalkTargetList();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnTalkBtnSend();
	afx_msg void OnTalkImgMode();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnUpdateTalkEdtName();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
};

#endif
