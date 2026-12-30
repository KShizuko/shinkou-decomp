#if !defined(AFX_DLGCONFIRM_H__0189EE5F_CBB9_4DEF_AAAE_E426A36ECF9D__INCLUDED_)
#define AFX_DLGCONFIRM_H__0189EE5F_CBB9_4DEF_AAAE_E426A36ECF9D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyStatic.h"
#include "MyButton.h"
#include "MyEdit.h"

const int TRADE_CONFIRM = 0 ;
const int TEAMJOIN_CONFIRM = 1 ;
const int TEAMINVITE_CONFIRM = 2 ;
const int FACTIONJOIN_CONFIRM = 3 ;
const int FACTIONINVITE_CONFIRM = 4 ;
const int MONEYDROP_CONFIRM = 5 ;
const int FRIENDDEL_CONFIRM = 6 ;
const int TALKDEL_CONFIRM = 7 ;
const int FACTIONOUT_CONFIRM = 8 ;
const int FACTIONSUB_CONFIRM = 9 ;
const int MPCBOOTHADD_CONFIRM = 10 ;
const int MPCBOOTHCHG_CONFIRM = 11 ;
const int FACTIONDEL_CONFIRM = 12 ;
const int BOOTHOPEN_CONFIRM = 13 ;
const int MPCCOURT_CONFIRM = 14 ;
const int IMPTITEM_CONFIRM = 15 ;
const int DROPITEM_CONFIRM = 16 ;
const int TACKOFF_CONFIRM = 17 ;
const int JOINDICE_CONFIRM = 18 ;
const int OUTDICE_CONFIRM = 19 ;
const int ENEMYDEL_CONFIRM = 20 ;
const int RESOURCE_CONFIRM = 21 ;
const int EXIT_CONFIRM = 22 ;
const int EMPTYMSG_CONFIRM = 23 ;
const int WARNING_CONFIRM = 24 ;
const int ROLECREATE_CONFIRM = 25 ;
const int ACTION_CONFIRM = 26 ;
const int FRIENDADD_CONFIRM = 27 ;
const int FRIENDADDSUC_CONFIRM = 28 ;
const int SPLITITEM_CONFIRM = 29 ;
const int CLOSECHANNEL_CONFIRM = 30 ;
const int SYNALLY_CONFIRM = 31 ;
const int SYNANTAGONIZE_CONFIRM = 32 ;
const int SYNAPPOINTSUB_CONFIRM = 33 ;
const int SYNAPPOINTLORD_CONFIRM = 34 ;
const int SYNDEMISE_CONFIRM = 35 ;
const int SYNUNAPPOINT_CONFIRM = 36 ;
const int SYNCREATESUB_CONFIRM = 37 ;
const int SYNDISBANDSUB_CONFIRM = 38 ;
const int SYNDISBAND_CONFIRM = 39 ;
const int ROLEDELWARN_CONFIRM = 40 ;
const int ROLEDEL_CONFIRM = 41 ;
const int STUDENTAPPLY_CONFIRM = 42 ;

const int ACTION_MSG_WIDTH = 50 ;

inline int ConfirmSplitLines ( const char* pszText, int nLine, BOOL* pbLine )
{
	if ( strlen ( pszText ) == 0 )
		return nLine ;
	int nChars = 0 ;
	int nDouble = 0 ;
	for ( UINT i = 0; i < strlen ( pszText ); i++ )
	{
		if ( ( signed char )pszText[i] < 0 )
			nDouble++ ;
		nChars++ ;
		if ( nChars >= ACTION_MSG_WIDTH )
		{
			nLine++ ;
			pbLine[nLine] = ( nDouble % 2 == 0 ) ? 1 : 0 ;
			nChars = 0 ;
			nDouble = 0 ;
		}
	}
	if ( nChars < ACTION_MSG_WIDTH && nChars != 0 )
		nLine++ ;
	return nLine ;
}

class CDlgConfirm : public CDialog
{
public:
	BOOL SetConfirmDlg ( UINT uType, const char* strName = NULL, OBJID TargetID = 0 );
	void Show();
	CDlgConfirm(CWnd* pParent = NULL);

	char*	GetConfirmText()	{return m_strText;}
	BOOL				m_bShow ;
private:
	CPoint				m_Pnt ;
	char				m_strText[256] ;
	int					m_nLeftLeft ;
	UINT				m_uType ;
	int					m_nEdtNum ;
	int					m_nSkip ;
	OBJID				m_TargetID ;
	int					m_nLine ;
	BOOL				m_bLine[10] ;
	void				ShowTextLines ( int nPosX ) ;
public:
	enum { IDD = IDD_DIALOG_CONFIRM };
	CMyEdit				m_ConfirmEdtName;
	CMyEdit				m_ConfirmEdtData;
	CMyButton m_ConfirmBtnOk ;
	CMyButton m_ConfirmBtnCancel ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

public:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnConfirmBtnOk();
	afx_msg void OnConfirmBtnCancel();
	afx_msg void OnChangeConfirmEdtData();
	DECLARE_MESSAGE_MAP()
};

#endif
