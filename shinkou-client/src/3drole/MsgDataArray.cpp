#include "MsgDataArray.h"
#include "Hero.h"

CMsgDataArray::CMsgDataArray()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgDataArray::~CMsgDataArray()
{

}

BOOL CMsgDataArray::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	if(_MSG_DATAARRAY != this->GetType())
		return false;

	return true;
}

void CMsgDataArray::Process(void* pInfo)
{
	switch(m_pInfo->ucAction)
	{
	case _DATAARRAY_ACTION_MEDAL:
		{
			for(int i = 0; i < m_pInfo->ucAmount; i ++)
				g_objHero.AddMedaleTitle(m_pInfo->ucChar[i]);
			break;
		}
	case _DATAARRAY_ACTION_HONORTITLE:
		{
			for(int i = 0; i < m_pInfo->ucAmount; i ++)
				g_objHero.AddHororTitle(m_pInfo->ucChar[i]);
			break;
		}
		break;
	}
}

BOOL CMsgDataArray::Create(DWORD dwData0, DWORD dwData1, DWORD dwData2, DWORD dwData3, DWORD dwData4)
{
	this->Init();
	m_pInfo->ucAction	= _DATAARRAY_ACTION_UPGRADE_QUALITY;
	m_pInfo->dwLong[0]	= dwData0;
	int nAmount = 1;
	if (dwData1)
		m_pInfo->dwLong[nAmount++]	= dwData1;
	if (dwData2)
		m_pInfo->dwLong[nAmount++]	= dwData2;
	if (dwData3)
		m_pInfo->dwLong[nAmount++]	= dwData3;
	if (dwData4)
		m_pInfo->dwLong[nAmount++]	= dwData4;
	m_pInfo->ucAmount	= nAmount;
	m_pInfo->unMsgType		= _MSG_DATAARRAY;
	m_pInfo->unMsgSize		= sizeof(MSG_Info)-sizeof(unsigned long) + nAmount*sizeof(unsigned long);
	return true;
}
