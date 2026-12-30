#include "basefunc.h"
#include "3dgamemap.h"
#include "role.h"
#include "gameplayerset.h"
#include "hero.h"
#include "allmsg.h"
#include "gamemsg.h"
#include "GameDataSet.h"
#include "Rc5_321216.h"
#include "Entrance.h"

HWND	g_hMyWnd	=NULL;
UINT	g_uStatus	=_STATUS_NONE;

const unsigned char RC5PASSWORD_KEY[] = {0x3C, 0xDC, 0xFE, 0xE8, 0xC4, 0x54, 0xD6, 0x7E,0x16, 0xA6, 0xF8, 0x1A, 0xE8, 0xD0, 0x38, 0xBE};

int GameLoginServer(const char* pszAccount, const char* pszPsw, const char* pszServer, const char* pszServerName)
{
	g_objHero.Reset();

#ifdef _ACCOUNT_DISABLE
	if (!g_objNetwork.Init(pszServer, _PORT_GAMESERVER))
	{
		g_uStatus	=_STATUS_EXIT;

		char szMsg[256];
		sprintf(szMsg, "服务器连接错误, 可能是由于服务器维护或网络堵塞引起，请稍候再登录。");
		g_objEntrance.AddMsg(szMsg);

		return -1;
	}

	g_uStatus	=_STATUS_LOGIN;

	CMsgLogin msg;
	if (msg.Create(_VERSION, pszAccount, pszPsw))
		msg.Send();

	return 0;

#else
	if (!g_objNetwork.Init(pszServer, _PORT_ACCOUNTSERVER))
	{
		g_uStatus	=_STATUS_EXIT;

		char szMsg[256];
		sprintf(szMsg, "服务器连接错误, 可能是由于服务器维护或网络堵塞引起，请稍候再登录。");
		g_objEntrance.AddMsg(szMsg);

		::Sleep(5000);
		return -1;
	}

	char szPwdCopy[16];
	strcpy(szPwdCopy, pszPsw);
	CRc5_321216* pRc5 = new(CRc5_321216);
	if(!pRc5)
		return -1;
	pRc5->Rc5InitKey(RC5PASSWORD_KEY);
	pRc5->Rc5Encrypt(szPwdCopy, 16);
	delete(pRc5);
	pRc5 = NULL;

	CMsgAccount msg;
	if (msg.Create(pszAccount, szPwdCopy, pszServerName))
		msg.Send();

	g_uStatus	=_STATUS_ACCOUNT;
	return 0;
#endif
}

void GameScreenMsg(const char* pszMsg)
{
	if (!pszMsg)
		return;

	int nScrWidth=0, nScrHeight=0;
	CMyBitmap::GetScreenSize(nScrWidth, nScrHeight);

	int nFontWidth=0, nFontHeight=0;
	nFontHeight	=CMyBitmap::GetFontSize();
	nFontWidth	=nFontHeight/2;

	CMyBitmap::Begin3D ();
	CMyBitmap::ClearBuffer ( true, true, D3DCOLOR_XRGB ( 0, 0, 0 ) );

	int nShowX	=(nScrWidth-strlen(pszMsg)*nFontWidth)/2;
	int nShowY	=(nScrHeight-nFontHeight)/2;

	CMyBitmap::ShowString(nShowX, nShowY, 0x00ffffff, pszMsg);

	CMyBitmap::End3D ();
	CMyBitmap::Flip ();
}

BOOL GameInit(HWND hWnd)
{
	g_hMyWnd	=hWnd;

	if (!CMyBitmap::Init3DEx (	hWnd,
								_SCR_WIDTH,
								_SCR_HEIGHT,
								1,
								1))
		return false;

	MYASSERT (CMyBitmap::GameFontCreate());

	g_objHero.Create(2);

#ifdef _NETWORK_DISABLE
	MYASSERT (g_objGameMap.LoadDataMap ("map/map/desert.DMap"));
	g_objGameMap.m_idDoc = 1000;

	g_objHero.SetPos(501, 645);
	g_objGameMap.AddInteractiveObj(&g_objHero);
#endif

	g_objGameMsg.SetShowLines(6);
	return true;
}
