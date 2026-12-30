#include "stdafx.h"
#include "NpcServer.h"
#include "NpcServerDlg.h"

BEGIN_MESSAGE_MAP(CNpcServerApp, CWinApp)
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

CNpcServerApp::CNpcServerApp()
{
}

CNpcServerApp theApp;

BOOL CNpcServerApp::InitInstance()
{

#ifdef _AFXDLL
	Enable3dControls();
#else
	Enable3dControlsStatic();
#endif

	CNpcServerDlg dlg;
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
