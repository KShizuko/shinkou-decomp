#ifndef		_MSGDATAARRAY_H_
#define		_MSGDATAARRAY_H_

#include "NetMsg.h"

enum
{
	_DATAARRAY_ACTION_MEDAL				=	0,
	_DATAARRAY_ACTION_HONORTITLE		=	1,
	_DATAARRAY_ACTION_UPGRADE_QUALITY		=2,

};

class CMsgDataArray : public CNetMsg
{
public:
	CMsgDataArray();
	virtual ~CMsgDataArray();

public:
	BOOL	Create(int nAction, int nAmount, char setChar[]);
	BOOL	Create(int nAction, int nAmount, short setShort[]);
	BOOL	Create(int nAction, int nAmount, long setLong[]);

protected:
public:
	bool Create(int nAction, int nAmount, unsigned long setULong[]);
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(CGameSocket* pSocket);

private:
	typedef struct {
		MSGHEAD_DEFINE

		unsigned char ucAction;
		unsigned char ucAmount;
		union
		{
			unsigned char ucChar[1];
			char cChar[1];
			unsigned short usShort[1];
			short sShort[1];
			unsigned long dwLong[1];
			long nLong[1];
		};
	}MSG_Info;
	
	MSG_Info*	m_pInfo;
};

#endif
