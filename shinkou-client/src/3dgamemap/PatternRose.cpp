#include "basefunc.h"
#include "3dgamemap.h"
#include "PatternRose.h"
#include <math.h>
#include "nd_bitmap.h"
#include "skylayer.h"
#include "skyrose.h"
#include "gamedataset.h"

int ArrayRose1[]= { -5,-6,  -6,-6,  -7,-6,  -8,-6 , -9,-6 , -10,-6,  -11,-6,  -12,-6,  -13,-6,    5,-6,  6,-6,  7,-6,  8,-6 , 9,-6 , 10,-6,  11,-6,  12,-6,  13,-6, 
 -2,-5, -3,-5,  -4,-5, -5,-5,                 -13,-5, -14,-5, -15,-5, -16,-5,                         2,-5, 3,-5,  4,-5, 5,-5,                 13,-5, 14,-5, 15,-5, 16,-5, 
0,-4  ,-1,-4,                                     -16,-4,  -17,-4,  -18,-4,  -19,-4 ,  -20,-4,        0,-4  ,1,-4,                                     16,-4,  17,-4,  18,-4,  19,-4 ,  20,-4,    
-20,-3, -21,-3, -22,-3,                             20,-3, 21,-3, 22,-3,
-20,-2, -21,-2, -22,-2, -23,-2,                        20,-2, 21,-2, 22,-2, 23,-2,
-19,-1, -20,-1, -21,-1, -22,-1,                        19,-1, 20,-1, 21,-1, 22,-1, 
-18,0,  -19,0,  -20,0,  -21,0,                             18,0,  19,0,  20,0,  21,0,
-16,1,  -17,1,  -18,1,  -19,1,                              16,1,  17,1,  18,1,  19,1,
-13,2,  -14,2, -15,2,  -16,2,                                  13,2,  14,2, 15,2,  16,2,
-9,3,  -10,3,  -11,3,  -12,3,                                        9,3,  10,3,  11,3,  12,3,
-5,4,  -6,4,  -7,4,   -8,4,                                           5,4,  6,4,  7,4,  8,4,
-1,5,  -2,5,  -3,5,   -4,5,                                            1,5,  2,5,  3,5,  4,5,
0,6,   0,0 };

int ArrayRose2[] ={ -5,-6,  -6,-6,  -7,-6,  -8,-6 , -9,-6 , -10,-6,  -11,-6,  -12,-6,  -13,-6,                    5,-6,  6,-6,  7,-6,  8,-6 , 9,-6 , 10,-6,  11,-6,  12,-6,  13,-6, 
 -2,-5, -3,-5,  -4,-5, -5,-5,                 -13,-5, -14,-5, -15,-5, -16,-5,                                         2,-5, 3,-5,  4,-5, 5,-5,                 13,-5, 14,-5, 15,-5, 16,-5,               
 0,-4,-1,-4,             -10,-4,-9,-4 ,                       -16,-4,  -17,-4,  -18,-4,  -19,-4 ,  -20,-4,              0,-4  ,1,-4,             10,-4,9,-4 ,         16,-4,  17,-4,  18,-4,  19,-4 ,  20,-4,                              
-20,-3, -21,-3, -22,-3,     -15,-3,-12,-3,   -6,-3,-5,-3 ,                                                                 20,-3, 21,-3, 22,-3,     15,-3,12,-3,   6,-3,5,-3 ,                          
-20,-2, -21,-2, -22,-2, -23,-2,   -9,-2,-8,-2,   -1,-2,0,-2,                                                               20,-2, 21,-2, 22,-2, 23,-2,   9,-2,8,-2,   1,-2,0,-2,            
-19,-1, -20,-1, -21,-1, -22,-1,   -4,-1,-3,-1,                                                                              19,-1, 20,-1, 21,-1, 22,-1,   4,-1,3,-1,                    
-18,0,  -19,0,  -20,0,  -21,0,    -15,0,  -14,0,  -9,0,-8,0,  -6,0,-5,0, -2,0,-1,0,                                          18,0,  19,0,  20,0,  21,0,    15,0,  14,0,  9,0,8,0,  6,0,5,0, 2,0,1,0,  
-16,1,  -17,1,  -18,1,  -19,1,      - 10,1,-9,1,                                                                                10,1,9,1,            16,1,  17,1, 18,1,  19,1,
-13,2,  -14,2, -15,2,  -16,2,      -11,2,-10,2,   -6,2,-5,2 ,-4,2,                                                             13,2,  14,2, 15,2,  16,2,      11,2,10,2,   6,2,5,2 ,4,2,                          
-9,3,  -10,3,  -11,3,  -12,3,      -8,3,-7,3,                                                                                     9,3,  10,3,  11,3,  12,3,     8,3,7,3,                                      
-5,4,  -6,4,  -7,4,   -8,4,        -5,4,-4,4,                                                5,4,  6,4,  7,4,   8,4,        5,4,4,4,                                
-1,5,  -2,5,  -3,5,   -4,5,    0,5,                                                         1,5,  2,5,  3,5,   4,5,   0,5,                                  
0,6,   0,0 };
 
int ArrayRose3[] = {-2,-2,   -3,-2,   -4,-2,     2,-2,3,-2,4,-2,
0,-1,  -1,-1,  -2,-1,  -3,-1,  -4,-1,  -5,-1,  -6,-1,     1,-1, 2,-1, 3,-1 ,4,-1, 5,-1, 6,-1,
-1,0,  -2,0,   -3,0,   -4,0,  -5,0,  -6,0,  -7,0,       1,0,2,0,3,0,4,0,5,0,6,0,7,0,
0,1,   -1,1,   -2,1 ,   -3,1,   -4,1,   -5,1,              1,1,2,1,3,1,4,1,5,1,
0,2,   -1,2,    -2,2,                              1,2,2,2,
0,3,0,0};
 
int ArrayRose4[]={1,-4,
1,-3,  2,-3,                           12,-3,  13,-3,  14,-3,           
1,-2,  2,-2,  3,-2,                   9,-2,  10,-2,  11,-2,  12,-2,   13,-2,  14,-2,  15,-2,  16,-2,
1,-1,  2,-1,  3,-1,  4,-1,            6,-1, 7,-1, 8,-1,  9,-1,  10,-1,  11,-1,  12,-1,   13,-1,  14,-1,  15,-1,  16,-1, 17,-1,
1,0,	2,0,	3,0,	4,0,	5,0,	6,0,	7,0,	8,0,	9,0,	10,0,	11,0,	12,0,	13,0,	14,0,15,0,           18,0,19,0,
1,4,
1,3,  2,3,                           12,3,  13,3,  14,3,           
1,2,  2,2,  3,2,                   9,2,  10,2,  11,2,  12,2,   13,2,  14,2,  15,2,  16,2,
1,1,  2,1,  3,1,  4,1,            6,1, 7,1, 8,1,  9,1,  10,1,  11,1,  12,1,   13,1,  14,1,  15,1,  16,1, 17,1,
0,0};

int ArrayRose5[]={1,-4,
1,-3,  2,-3,                           12,-3,  13,-3,  14,-3,           
1,-2,    3,-2,                   9,-2,  10,-2,  11,-2,         15,-2,  16,-2,
1,-1,     4,-1,            6,-1, 7,-1, 8,-1,      17,-1,
1,0, 	4,0,	5,0,	6,0, 	 15,0,           19,0,
1,4,
1,3,  2,3,                           12,3,  13,3,  14,3,           
1,2,    3,2,                   9,2,  10,2,  11,2,         15,2,  16,2,
1,1,     4,1,            6,1, 7,1, 8,1,      17,1,
0,0};

void CPatternRose::Destroy()
{
	m_iStatus = PATTERNROSE_NONE;
}

void  CPatternRose::Show()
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
	 		pAni->Show(m_nLoopFrame,nScreenX+ 20, nScreenY +20, m_iAlpha);
		}
		else
			if(m_nCurX ==1)
			{
				CAni * pAni = g_objGameDataSet.GetDataAni("ani/weather.ani",m_szFileName[3]);
				if(pAni)
				pAni->Show(m_nLoopFrame,nScreenX +10, nScreenY +10, m_iAlpha);
			}
	CAni * pAni = g_objGameDataSet.GetDataAni("ani/weather.ani",m_szFileName[iAniIndex]);
	if(pAni)
 	if(pAni->Show(m_nLoopFrame,nScreenX, nScreenY, m_iAlpha))
	{
		if(iAniIndex == 1)
			m_nLoopFrame= 0;
	 
	}
	else 
	{
		DWORD  dwNow = TimeGet();	
		int nInterval= 150;
		if( PATTERNROSE_RISE == m_iStatus)
			nInterval = 250;
		if((dwNow - m_dwFrameTime)> nInterval )
		{
			m_dwFrameTime = dwNow;
			m_nLoopFrame++;
		}
		 
	}
}


void CPatternRose::Process()
{
	if(m_iStatus == PATTERNROSE_NONE)
		return;
	if(m_iStatus == PATTERNROSE_CREATE)
	{ 
			if(m_iYMoved -- < 0) 
			{			 
 		 		m_iStatus = PATTERNROSE_RISE;				
				m_iCircleDir = rand()%8 - 4 ;
				m_nRiseCount = 0;				 
				m_nRiseStep =  rand()%8+3;
				m_iYMoved = 0;	 
				
			 
				if(rand()%2)
				{
				CSkyRose *rose = new CSkyRose;
				rose->Create(this->m_szAniTitle,m_nShowWorldPoint.x ,m_nShowWorldPoint.y,m_iCircleDir,m_nRiseStep);
				CSkyLayer *p = g_objGameMap.GetSkyLayer();	
				p->AddObj(rose);
				}
			}	
			m_iAlpha = 255  ;
			m_bAniIndex = 0 ;
			Show();  	
		 
	}


	if(m_iStatus == PATTERNROSE_RISE)
	{ 
		m_iYMoved+= m_nRiseStep;
		m_nShowWorldPoint.y = m_nOrigWorldPoint.y - m_iYMoved;
		m_nCurX	+= m_iCircleDir;
		m_nShowWorldPoint.x = m_nOrigWorldPoint.x + m_nCurX;
	
		if(m_iYMoved >600)
		{
			m_iStatus    = PATTERNROSE_FALL;
			m_nRiseCount = rand()%250;
			m_nCurX	 	 = 0;
			m_nOrigWorldPoint.x = m_nShowWorldPoint.x ;
			m_nOrigWorldPoint.y = m_nShowWorldPoint.y ;

		}
		m_iAlpha = 255;
		m_bAniIndex = 1;		 
	}

	if(m_iStatus ==  PATTERNROSE_FALL)
	{
		if(m_nCurX ++ > m_nRiseCount)
		{
			m_iStatus = ROSE_DESTROY;			
			m_bAniIndex = 10;
		}
		else
		{
			m_nShowWorldPoint.y = m_nOrigWorldPoint.y + m_nCurX * 2;	
		
			m_iAlpha = 255 - m_nCurX  ;
			m_bAniIndex = 1;
		}
	}
 
}

void PatternRose::Destroy()
{	 
	if(m_nStatus == PATTERNROSE_NONE || m_nStatus == PATTERNROSE_DESTROY)
		return;
	int i; 

	for(i =0 ;i<m_dequePatternRose.size();i++)
		SAFE_DELETE(m_dequePatternRose[i]); 
	m_dequePatternRose.clear();
	m_nStatus = PATTERNROSE_DESTROY;	


 
}


void PatternRose::Process()
{

	int i;
	int iFlag = 1;

	for(i=0;i<m_dequePatternRose.size();i++)
	{
		m_dequePatternRose[i]->Process();
		if(m_dequePatternRose[i]->m_iStatus != ROSE_DESTROY)
			iFlag = 0;
	}

	if(iFlag)
		Destroy();
}

void CPatternRoseSys::Destroy()
{
	int i;
	for(i =0;i<m_DequePatternRose.size();i++)
	{
		SAFE_DELETE(m_DequePatternRose[i]); 

	}
	m_DequePatternRose.clear();
}
void CPatternRoseSys::Show()
{

	int i,iDestroyFlag = 1;
	for(i =0;i<m_DequePatternRose.size();i++)
	{
		m_DequePatternRose[i]->Process();
 		if(m_DequePatternRose[i]->m_nStatus != PATTERNROSE_DESTROY)	 
			iDestroyFlag =0;
	}
	if(iDestroyFlag)
	{
		for(i =0;i<m_DequePatternRose.size();i++)
			SAFE_DELETE( m_DequePatternRose[i]);
		m_DequePatternRose.clear();
	}
	 
}

