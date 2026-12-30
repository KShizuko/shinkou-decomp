#if !defined(AFX_MSGSERVER_H__24319C41_56CE_4280_9FBE_B7716A718B85__INCLUDED_)
#define AFX_MSGSERVER_H__24319C41_56CE_4280_9FBE_B7716A718B85__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"

class CMsgServerApp : public CWinApp
{
public:
	CMsgServerApp();

	public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};

#endif
