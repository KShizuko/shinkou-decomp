#include "stdafx.h"
#include "MsgServer.h"
#include "MsgServerDlg.h"

BEGIN_MESSAGE_MAP(CMsgServerApp, CWinApp)
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

CMsgServerApp::CMsgServerApp()
{
}

CMsgServerApp theApp;

BOOL CMsgServerApp::InitInstance()
{

#ifdef _AFXDLL
	Enable3dControls();
#else
	Enable3dControlsStatic();
#endif

	CMsgServerDlg dlg;
	m_pMainWnd = &dlg;
	int nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
	}
	else if (nResponse == IDCANCEL)
	{
	}

	return FALSE;
}
