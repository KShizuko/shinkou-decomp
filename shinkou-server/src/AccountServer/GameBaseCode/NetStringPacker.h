#if !defined(AFX_NETSTRINGPACKER_H__185B6BE4_A9BA_463E_B618_87956D0F7C7D__INCLUDED_)
#define AFX_NETSTRINGPACKER_H__185B6BE4_A9BA_463E_B618_87956D0F7C7D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class CNetStringPacker  
{
public:
	CNetStringPacker();
	virtual ~CNetStringPacker();
	
	BOOL	AddString		(const char* pszString);

	BOOL	GetString		(UINT uIndex, char* pszStrBuf, UINT uBufSize);
	UINT	GetStrAmount	(void);
	UINT	GetSize			(void);

	void	SetBuf			(char* pBuf, UINT uBufSize);

private:
	char*	m_pBuf;
	UINT	m_uBufSize;
};

#endif
