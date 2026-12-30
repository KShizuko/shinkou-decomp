#include "3dgamemap.h"
#include "rose.h"
#include <math.h>
#include "skylayer.h"
#include "skyrose.h"
#include "gamedataset.h"

void CRose::Destroy()
{
	m_iStatus = ROSE_NONE;
}

void  CRose::Show()
{

	if(m_bAniIndex > 8)
		return;
	int nScreenX,nScreenY;
	g_objGameMap.World2Screen( m_nShowWorldPoint.x , m_nShowWorldPoint.y, nScreenX,nScreenY);
	int iAniIndex = m_bAniIndex;
	if(iAniIndex == 0)
		if(m_nCurX==0)
		{
			CAni * pAni = g_objGameDataSet.GetDataAni("ani/weather.ani",m_szFileName[2]);
			if(pAni)
	 		pAni->Show(m_nLoopFrame,nScreenX+ 80, nScreenY +20, m_iAlpha);
		}
		else
			if(m_nCurX ==1)
			{
				CAni * pAni = g_objGameDataSet.GetDataAni("ani/weather.ani",m_szFileName[3]);
				if(pAni)
				pAni->Show(m_nLoopFrame,nScreenX +40, nScreenY +50, m_iAlpha);
			}

	CAni * pAni = g_objGameDataSet.GetDataAni("ani/weather.ani",m_szFileName[iAniIndex]);
	if(pAni)
 	if(pAni->Show(m_nLoopFrame,nScreenX, nScreenY, m_iAlpha))
	{
		if(iAniIndex ==1  )
			m_nLoopFrame=0;

	}
	else
	{
		DWORD  dwNow = TimeGet();
		int nInterval = 120;
		if(iAniIndex == 0)
			nInterval = 70;

		if((dwNow - m_dwFrameTime)> nInterval )
		{
			m_dwFrameTime = dwNow;
			m_nLoopFrame++;
		}

	}
}

void CRose::Process()
{
	if(m_iStatus == ROSE_NONE)
		return;
	if(m_iStatus == ROSE_CREATE)
	{
		m_nStayCount -=10;
		if(m_nStayCount<=0)
		{
			if(m_iYMoved -- < 0)
			{
				m_iStatus = ROSE_DISPERSE;
 				m_nStayCount = (8 - m_iYMoved)* 12;
				m_nPathCount = 1;
			}
			m_iAlpha = 255  ;
			m_bAniIndex = 0 ;
			Show();
		}
		else
			m_bAniIndex = 10 ;

	}
	if(m_iStatus == ROSE_DISPERSE)
	{
			m_nStayCount --;
			if(m_nStayCount <=0)
			{
				if(rand()%2 ==1)
					m_iStatus = ROSE_DESTROY;
				else
				{
					m_iStatus = ROSE_RISE;
					m_nRiseCount = 0;
					m_nRiseStep =  rand()%12+4;
					m_iYMoved = 0;
					m_iCircleDir = rand()%12 - 6 ;

					CSkyRose *rose = new CSkyRose;
					rose->Create(this->m_szAniTitle,m_nShowWorldPoint.x ,m_nShowWorldPoint.y,m_iCircleDir,m_nRiseStep);
					CSkyLayer *p = g_objGameMap.GetSkyLayer();
					p->AddObj(rose);
					m_iStatus = ROSE_DESTROY;

				}
			}

			m_iAlpha	=  255 ;
			m_bAniIndex =  0 ;
		 	Show();

	}
	if(m_iStatus == ROSE_RISE)
	{
		m_iYMoved+= m_nRiseStep;
		m_nShowWorldPoint.y = m_nOrigWorldPoint.y - m_iYMoved;
		m_nCurX	+= m_iCircleDir;
		m_nShowWorldPoint.x = m_nOrigWorldPoint.x + m_nCurX;

		if(m_iYMoved >600)
		{
			m_iStatus    = ROSE_FALL;
			m_nRiseCount = rand()%250;
			m_nCurX	 	 = 0;
			m_nOrigWorldPoint.x = m_nShowWorldPoint.x ;
			m_nOrigWorldPoint.y = m_nShowWorldPoint.y ;

		}
		m_iAlpha = 255;
		m_bAniIndex = 1;
	}

	if(m_iStatus == ROSE_FALL)
	{
		if(m_nCurX ++ > m_nRiseCount)
		{
			m_iStatus = ROSE_DESTROY;
			m_bAniIndex = 10;
		}
		else
		{
			m_nShowWorldPoint.y = m_nOrigWorldPoint.y + m_nCurX * 3;

			m_iAlpha = 255 - m_nCurX  ;
			m_bAniIndex = 1;
		}
	}
}

void Rose::Destroy()
{
	if(m_nStatus == ROSE_NONE || m_nStatus == ROSE_DESTROY)
		return;
	int i;
	for(i =0 ;i<m_dequeRose.size();i++)
		SAFE_DELETE(m_dequeRose[i]);
	m_dequeRose.clear();
	m_nStatus = ROSE_DESTROY;

}


void Rose::Process()
{

	int i;
	int iFlag = 1;

	for(i=0;i<m_dequeRose.size();i++)
	{
		m_dequeRose[i]->Process();
		if(m_dequeRose[i]->m_iStatus != ROSE_DESTROY)
			iFlag = 0;
	}

	if(iFlag)
		Destroy();
}

void CRoseSys::Destroy()
{
	int i;
	for(i =0;i<m_DequeRose.size();i++)
	{
		SAFE_DELETE(m_DequeRose[i]);
	}
	m_DequeRose.clear();

}


void CRoseSys::Show()
{

	int i,iDestroyFlag = 1;
	for(i =0;i<m_DequeRose.size();i++)
	{
		m_DequeRose[i]->Process();
 		if(m_DequeRose[i]->m_nStatus != ROSE_DESTROY)
			iDestroyFlag =0;

	}
	if(iDestroyFlag)
	{
		for(i =0;i<m_DequeRose.size();i++)
			SAFE_DELETE( m_DequeRose[i]);
		m_DequeRose.clear();
	}

}
