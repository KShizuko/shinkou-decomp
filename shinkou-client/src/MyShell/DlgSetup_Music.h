#if !defined(AFX_DLGSETUP_MUSIC_H__INCLUDED_)
#define AFX_DLGSETUP_MUSIC_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MySlider.h"

class CDlgSetup_Music : public CDialog
{
public:
	void Show ( int x, int y );
	CDlgSetup_Music(CWnd* pParent = NULL);
private:
	CPoint			m_Pnt ;
public:
	enum { IDD = IDD_DIALOG_HP };
	CMySlider	m_SliderMusic;
	CMySlider	m_SliderSound;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	DECLARE_MESSAGE_MAP()
};

#endif
