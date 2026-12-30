#ifndef _NETCMD_H
#define _NETCMD_H

#include "BaseFunc.h"

class CNetCmd  
{
private:
	enum
	{
		_ID_BEGIN						= 1500000,
		_ID_SYN_DONATE					= _ID_BEGIN + 1,
		_ID_SYN_DEMISE					= _ID_BEGIN + 2,
		_ID_SYN_UNAPPOINT				= _ID_BEGIN + 3,
		_ID_SYN_CREATE_SUBSYN			= _ID_BEGIN + 4,
		_ID_SYN_UPDATE_SUBSYN_LEADER	= _ID_BEGIN + 5,
		_ID_SYN_ANTAGONIZE				= _ID_BEGIN + 6,
		_ID_SYN_UNANTAGONIZE			= _ID_BEGIN + 7,
		_ID_SYN_ALLY					= _ID_BEGIN + 8,
		_ID_SYN_UNALLY					= _ID_BEGIN + 9,
		_ID_SYN_FIRE_MEMBER				= _ID_BEGIN + 10,
		_ID_SYN_MOVE_MEMBER				= _ID_BEGIN + 11,
		_ID_SYN_BUY_EMBLEM				= _ID_BEGIN + 12,
		_ID_SYN_APPOINT					= _ID_BEGIN + 13,
		_ID_SYN_14						= _ID_BEGIN + 14,
		_ID_SYN_15						= _ID_BEGIN + 15,
		_ID_CMD_100						= _ID_BEGIN + 100,
		_ID_CMD_101						= _ID_BEGIN + 101,
	};
private:
	static void SendCmd(int nIndex, const char* fmt, ...);

public:
	static BOOL SynDemise(const char* pszName);
	static BOOL SynUnAppoint(const char* pszName);
	static BOOL SynCreateSubsyn(OBJID idSubLeader, const char* pszSynName);
	static BOOL SynAntagonize(const char* pszSynName);
	static BOOL SynUnAntagonize(const char* pszSynName);
	static BOOL SynAlly(const char* pszSynName);
	static BOOL SynUnAlly(const char* pszSynName);
	static BOOL SynFireMember(const char* pszMemberName);
	static BOOL SynBuyEmblem(DWORD dwIndex);
	static BOOL SynAppoint(DWORD dwRank, const char* pszName);
	static BOOL Syn14(const char* pszName);
	static BOOL Syn15();
	static BOOL Cmd100(DWORD dwData0, DWORD dwData1);
	static BOOL Cmd101(DWORD dwData0, DWORD dwData1);
};

#endif
