#if !defined(AFX_NPCSERVERDLG_H__63B64338_C32C_4BC2_9811_4E1E100C2FB3__INCLUDED_)
#define AFX_NPCSERVERDLG_H__63B64338_C32C_4BC2_9811_4E1E100C2FB3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <afxmt.h>
#include "KernelThread.h"
#include "Timeout.h"

struct STAT_ST
{
	long	nKernelCount;
	long	nKernelSum;
	long	nKernelMax;
};

class IMessagePort;
class CNpcServerDlg : public CDialog, public IDialog
{
public:
	CNpcServerDlg(CWnd* pParent = NULL);

public:
	void SetShellState();
	void ShowText();
	void PrintText(LPCTSTR szMsg);
	void CloseAll();
	void SetState(LPCTSTR szMsg);
	void ChangeEncrypt(DWORD nKey);

	enum { IDD = IDD_NPCSERVER_DIALOG };
	CEdit	m_ctlText;
	CString	m_sKernel;
	CString	m_sShell;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:
	CCriticalSection m_xCtrl;
	CString			m_sUpdate;
	HANDLE			m_hMutexServer;
	CTimeOut		m_tUpdateStateWin;
	CTimeOut		m_tSaveStateWin;
	char			m_szServerName[16];
	CString			m_sText;
	int				m_nTextLines;

	CKernelThread m_thdKernel;
	enum { STATE_NONE, STATE_STARTING, STATE_NORMAL, STATE_CLOSING, STATE_CLOSED };
	int m_nState;

	HICON m_hIcon;

	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	virtual void OnCancel();
	afx_msg void OnTimer(UINT nIDEvent);
	DECLARE_MESSAGE_MAP()
};

#endif
