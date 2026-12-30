#ifndef	CLIENTSOCKET_H
#define	CLIENTSOCKET_H

#include <winsock2.h>
#include "define.h"
#include "EncryptClient.h"

#define	ENCRYPT_ENABLE

const int	RECV_BUFFER_SIZE	= 2048;
const int	SEND_BUFFER_SIZE	= 4048;

#include "common.h"

bool	ClientSocketInit();
bool	ClientSocketFinal();

class	CClientSocket
{
public:
	CClientSocket();
public:
	bool		Open(const char* szName, int nPort, int nBlockSecs = 0, int nSndBuf = 0, int nRcvBuf = 0);
	bool		Open(int nBlockSecs = 0);
	void		SetLocalAddr(const char* szIP)		{ SafeCopy(m_szLocalIP, szIP, IPSTR_SIZE); }
	bool		BindLocal();

	LPCTSTR		GetPacket(int *pBufSize, bool bFromNet = true);

	bool		ClearPacket(int nPacketSize);

	void		Close();

public:
	bool		SendPacket(const char* pack, int nLen, bool bFlush = false);

	bool		Flush();

public:
	bool		IsOpen();

protected:
	NAMESTR		m_szIP;
	NAMESTR		m_szLocalIP;
	int			m_nPort;
	int			m_nSndSize;
	int			m_nRcvSize;

	SOCKET		m_sock;
	char		m_bufMsg[RECV_BUFFER_SIZE];
	int			m_nLen;
	char		m_bufSendMsg[SEND_BUFFER_SIZE];
	int			m_nSendLen;

	enum { STATE_CLOSED = 0, STATE_CONNECT, STATE_OPEN, };
	int			m_nState;

	typedef	CEncryptClient<0xEE, 0x17, 0x33, 0x50, 0x82, 0x23, 0x61, 0x33>	EncryptClient;
	EncryptClient	m_cEncryptSend;
	EncryptClient	m_cEncryptRecv;
};

#endif
