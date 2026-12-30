#include "ImgNumCounter.h"

CImgNumCounter g_objImgNumCounter;

CImgNumCounter::CImgNumCounter()
{
	m_nNumber		= 0;
	m_nStep			= 0;

	m_dwBeginTime	= 0;
	m_dwInterval	= 0;
}

CImgNumCounter::~CImgNumCounter()
{

}

void CImgNumCounter::End(void)
{
	m_dwBeginTime	= 0;
}
