#if !defined(AFX_GAMEMSG_H__8DCDC868_325E_4751_9C6B_4277BC598AEA__INCLUDED_)
#define AFX_GAMEMSG_H__8DCDC868_325E_4751_9C6B_4277BC598AEA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif


#include <deque>
using namespace std;

#include "basefunc.h"
#include "txtMsgSet.h"
#include "NetworkDef.h"
const int _MAX_EMOTIONSIZE			= 16;

const int _AREA_NUMBER				= 3 ;
const int _NORAREA_MSG_LINE			= 128 ;
const int _SYSAREA_MSG_LINE			= 4 ;
const int _MANAREA_MSG_LINE			= 1 ;
const DWORD _COLOR_SYSTEM_SPEAKER     = 0XFFFE00FB;
const DWORD _COLOR_SELF				  = 0XFF00FF;
const DWORD _COLOR_SYSTEM_MESSAGE     = 0XFF0000;
const DWORD _COLOR_PLAYER_SPEAKER     = 0XAAFFAA;
const DWORD _COLOR_RECEIVER           = 0XAAFFAA;
const DWORD _COLOR_EMOTION            = 0X00FF00;
const DWORD _COLOR_NORMAL             = 0XFFFFFF;
const DWORD _COLOR_TIME               = 0XFFFFFF;
class CMyBitmap;
class CGameMsgUnit
{
public:
	CGameMsgUnit(void);
	virtual ~CGameMsgUnit(void);
	char*	Show(int nStartX, int nStartY, BOOL bCapture, int nScreenWidth = _SCR_WIDTH);
	int		GetLines(int nScreenWidth = _SCR_WIDTH);
	void	SetStartX(int nPosX) { m_nStartX = nPosX; }
	BOOL	GetText(char* pszText, BOOL bTimes = true );
	const char* GetMsg(void) const {return m_szMsg;}
	CMyPos ShowColorStr(int nPosX, int nPosY, DWORD dwColor, const char* pszString, int nScreenWidth);

private:
	int		Scan(int nScreenWidth);
	void	GetDateTimeStr(DWORD dwDateTime, char* pszStr);
public:
	char	m_szSender[_MAX_WORDSSIZE];
	char	m_szReceiver[_MAX_WORDSSIZE];
	char	m_szEmotion[_MAX_WORDSSIZE];
	char	m_szMsg[_MAX_WORDSSIZE];
	unsigned short	m_unTxtAttribute;
	unsigned short	m_unTxtStyle;
	DWORD	m_dwWordsColor;
	int		m_nStartX;
	int		m_nDragStep;
	int		m_nQuakeFlag;
	BOOL	m_bSuper;
	DWORD	m_dwTime, m_dwBeginTime;
private:
	CMySize m_sizeFont;
	CMySize m_sizeScreen;
	int		m_nFlashFlag;
	int		m_nStrReturnCounter;
	DWORD	m_dwWordsColorFlash;
	DWORD	m_dwSystemColor;
	DWORD	m_dwSystemMessageColor;
	DWORD	m_dwSenderColor;
	DWORD	m_dwNormalColor;
	DWORD	m_dwReceiverColor;
	DWORD	m_dwEmotionColor;
	int		m_nPrevPosX, m_nPrevPosY;

};
typedef deque<CGameMsgUnit*> DEQUE_MSGUNIT;
typedef deque<char*> DEQUE_BLACKNAME;

class CGameMsg {
public:
	CGameMsg(void);
	virtual ~CGameMsg(void);
	BOOL	AddMsg(const char* pszSender, char* pszReceiver, char* pszEmotion, char* pszMsg, DWORD dwWordsColor, unsigned short unTxtStyle, unsigned short unTxtAttribute, DWORD dwTime);
	BOOL	AddMsg(const char* pszMsg, DWORD dwChannel=_TXTATR_SYSTEM, DWORD dwWordsColor=_COLOR_SYSTEM_MESSAGE, DWORD dwStyle=_TXT_NORMAL, BOOL bSuper=false);
	BOOL	AddMsg(DWORD dwChannel, const char* fmt, ...);
	void    ClearMsg(BOOL bSystem = true);
	void	Show(BOOL bCapture = false, BOOL bSystem = true );

	void	SetShowLines(UINT uMaxLines) ;
	void	SetCurShowChannel( unsigned short usCurChannel ) ;
	BOOL	SetLastShowLineIndex( int nIndex, unsigned short usChannel ) ;

	void	ProcessArea ( int& nCurAmount, int nMsgAmount, int nDequeIndex, int nDequeSize, int* pIndex, BOOL bFull ) ;
	void	SetNorAreaShowStates( const CMyPos &pos, int nWidth ) ;
	void	SetSysAreaShowStates( const CMyPos &pos, int nWidth ) ;

	BOOL	GetLeaveWordByIndex( int nIndex, char *strTxt,char *szName,char *strTime);
	int		GetLeaveWordAmount() ;
	void	DestroyLeaveWord() ;

	CTxtMsgSet		m_setMsg;

private:
	DEQUE_MSGUNIT	m_dequeMsg[14] ;
	int				m_nMaxMsgLine[14] ;
	int				m_nLastShowLineIndex[15] ;
	unsigned short	m_usCurShowChannel ;

	DEQUE_MSGUNIT	m_dequeLeaveMsg ;

	int				m_nNorAreaShowIndex[_NORAREA_MSG_LINE * 2] ;
	int				m_nNorAreaAmount ;
	CMyPos			m_NorAreaShowPos ;
	int				m_nNorAreaWidth ;
	int				m_nSysAreaShowIndex[_SYSAREA_MSG_LINE * 2] ;
	int				m_nSysAreaAmount ;
	CMyPos			m_SysAreaShowPos ;
	int				m_nSysAreaWidth ;
	int				m_nManAreaShowIndex[_MANAREA_MSG_LINE * 2] ;
	int				m_nManAreaAmount ;
	CMyPos			m_ManAreaShowPos ;
	int				m_nManAreaWidth ;

	int				m_nMaxLine;

	DWORD			m_dwTime;

	BOOL			m_bMsgToHero;

	BOOL			m_bChannelTalk;
	BOOL			m_bChannelSyndicate;
	BOOL			m_bChannelFriend;
	BOOL			m_bChannelTeam;
	BOOL			m_bChannelAction;
	BOOL			m_bChannelServe;
	BOOL			m_bChannelPrivateExceptFriend;
	BOOL			m_bChannelPrivateFriend;

	DWORD			m_colorChannelTalk;
	DWORD			m_colorChannelSyndicate;
	DWORD			m_colorChannelFriend;
	DWORD			m_colorChannelTeam;
	DWORD			m_colorChannelPrivate;
	DWORD			m_colorChannelAction;
	DWORD			m_colorChannelServe ;

	char			m_szCaptureName[_MAX_NAMESIZE];
private:
	DEQUE_BLACKNAME	m_setBlackName;

public:
	void	DestroyBlackName();
	void	AddBlackName(char* pszName);
	void	DelBlackName(int nIndex);
	int		GetBlackNameAmount();
	char*	GetBlackNameByIndex(int nIndex);
	BOOL	IsBlackName(char* pszName);
public:
	int GetNorAreaWidth()	{return m_nNorAreaWidth;}
	int GetManAreaWidth()	{return m_nManAreaWidth;}
	void	SetChannelColor(unsigned short usChannel, DWORD dwColor);
	void	GetChannelColor(unsigned short usChannel, DWORD& dwColor);

	void	SetChannelStatus(unsigned short usChannel, BOOL bOn);
	BOOL	TestPriveteChannel(char* pszName);
	BOOL	GetChannelStatus(unsigned short usChannel);

	char*	GetCaptureName(){return m_szCaptureName;}

	void	SetMsgToHero(BOOL bMsg);
	BOOL	GetMsgToHero();
};
extern CGameMsg		g_objGameMsg;
#ifdef _ANALYSIS_ON
extern DWORD g_dwTxtMsgTimeCost;
#endif
#endif
