#include "floorlayer.h"
#include "ani.h"
#include "3dgamemap.h"

CFloorLayer * CFloorLayer::CreateNew()
{
	CFloorLayer * p=new CFloorLayer();
	if(p)
		return p;
	else
		return NULL;
}

void CFloorLayer::ClearObj()
{

	int nSize= m_dequeMapObj.size();
	for(int i=0;i<nSize;i++)
	{
	  SAFE_DELETE(m_dequeMapObj[i]);
	 
	}
	m_dequeMapObj.clear();
	
}

void CFloorLayer::Show(CMyPos posShow)
{
	m_ObjRose.Show();
	m_ObjPatternRose.Show();
	int nAmount=m_dequeMapObj.size();
	for(int i=0;i<nAmount;i++)	
		m_dequeMapObj[i]->Show(NULL);

}

void CFloorLayer::Process(void* pInfo)
{

	int nAmount=m_dequeMapObj.size();
	for(int i=0;i<nAmount;i++)	
		m_dequeMapObj[i]->Process(pInfo);

	return;
}

void CFloorLayer::Destory()
{
	m_ObjRose.Destroy();
	m_ObjPatternRose.Destroy();
	ClearObj();
}
