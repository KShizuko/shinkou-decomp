#include "PuzzleBmp.h"
#include "GameDataSet.h"
#include "3DGameMap.h"
#include "Physics.h"

int CPuzzleBmp::s_nRectAmount = 0;
CMyRect	CPuzzleBmp::s_setRect[_MAX_DIRTY_RECT]; 

CPuzzleBmp::CPuzzleBmp()
{
	m_usPuzzleIndex = NULL;
	m_nPuzzleAmount = 0;
	this->Destroy();
	strcpy(m_szAniFile, "");
	m_nZoomInNum = 1;
	m_nGrideSize = PUZZLE_GRIDE_SIZE;
	m_bTerrain = true;
	m_nRollSpeedX	= 0;
	m_nRollSpeedY	= 0;
	m_dwTimeBegin	= ::TimeGet();
	m_nMoveRateX	= 100;
	m_nMoveRateY	= 100;
	m_bRoll			= true;
	m_dwTimer		= ::TimeGet();
	m_dwColor		= 0xffffffff;
}
CPuzzleBmp::~CPuzzleBmp()
{
	this->Destroy();
}

void CPuzzleBmp::Destroy()
{
	if(m_usPuzzleIndex)
		delete[] m_usPuzzleIndex; 
	m_usPuzzleIndex = NULL;
	m_nPuzzleAmount = 0;
}
void CPuzzleBmp::SetSize(CMySize infoSize)
{
	this->Destroy();
	int nAmount = infoSize.iWidth * infoSize.iHeight;
	m_infoSize = infoSize;
	m_usPuzzleIndex = new unsigned short[nAmount];
	for(int i = 0; i < nAmount; i++)
	{
		unsigned short* pusIndex = m_usPuzzleIndex + i;
		*pusIndex = 65535;
	}
	m_nPuzzleAmount = nAmount;
}
void CPuzzleBmp::Show(int iPosX, int iPosY, BOOL bGrid, BOOL bPos)
{
	DWORD dwFrame = (::TimeGet()-m_dwTimer)/160;
	BOOL bRollBack = true;
	if((m_nRollSpeedX == 0) && 
		(m_nRollSpeedY == 0))
	{
		bRollBack = false;
	}
	if(!m_bRoll)
		bRollBack = false;

	CMySize sizeBmp;
	this->GetSize(sizeBmp);
	if(bRollBack)
	{
		CMyPos posOffset;
		DWORD dwTimeCurrent = ::TimeGet();
		posOffset.x = m_nRollSpeedX * m_nMoveRateX * (dwTimeCurrent - m_dwTimeBegin)/(1000 * 100);
		posOffset.y = m_nRollSpeedY * m_nMoveRateY * (dwTimeCurrent - m_dwTimeBegin)/(1000 * 100);

		iPosX += posOffset.x;
		iPosY += posOffset.y;
		iPosX = iPosX%(int)sizeBmp.iWidth;
		iPosY = iPosY%(int)sizeBmp.iHeight;
	}
	if(m_bTerrain)
		s_nRectAmount = 0;

	this->PreLoad(iPosX, iPosY);
	CMyPos posCell;
	posCell.x = -iPosX/m_nGrideSize;
	posCell.y = -iPosY/m_nGrideSize;
	if(iPosX>0)
		posCell.x --;
	if(iPosY>0)
		posCell.y --;

	CMySize infoSize;
	this->GetSizeByGride(infoSize);

	int nRealGridrSize = m_nGrideSize*g_objGameMap.GetScale()/_NORMAL_SCALE;
	
	int nAddPuzzleX = PUZZLE_SCRX/m_nGrideSize - PUZZLE_SCRX/nRealGridrSize;
	int nAddPuzzleY = PUZZLE_SCRY/m_nGrideSize - PUZZLE_SCRY/nRealGridrSize;

	int nAmountX = PUZZLE_SCRX/nRealGridrSize+3;
	int nAmountY = PUZZLE_SCRY/nRealGridrSize+3;
	CMyPos posView;
	posView.x  =  iPosX + posCell.x*m_nGrideSize;
	posView.y  =  iPosY + posCell.y*m_nGrideSize;
	if(nRealGridrSize > m_nGrideSize)
	{
		nAmountX += nAddPuzzleX;
		nAmountY += nAddPuzzleY;

		nAddPuzzleX = nAddPuzzleY = 0;
	}
	if(nRealGridrSize < m_nGrideSize)
	{
		nAmountX += nAddPuzzleX+1;
		nAmountY += nAddPuzzleY+1;

		nAddPuzzleX = nAddPuzzleY = -1;
	}
	
	for(int i = nAddPuzzleX; i < nAmountY; i++)
	{
		for(int j = nAddPuzzleY; j< nAmountX; j++)
		{
			CMyPos posCellShow;
			posCellShow.x = posCell.x + j;
			posCellShow.y = posCell.y + i;
			if(posCellShow.x < 0)
			{
				if(!bRollBack)
					continue;
				else
					posCellShow.x += infoSize.iWidth;
			}
			if(posCellShow.y < 0)
			{
				if(!bRollBack)
					continue;
				else
					posCellShow.y += infoSize.iHeight;
			}
			
			
			if(posCellShow.x >= infoSize.iWidth)
			{
				if(!bRollBack)
					continue;
				else
					posCellShow.x -= infoSize.iWidth;

			}
			if(posCellShow.y >= infoSize.iHeight)
			{
				if(!bRollBack)
					continue;
				else
					posCellShow.y -= infoSize.iHeight;
			}
			
			CMyPos posShow;
			posShow.x = posView.x + j*m_nGrideSize;
			posShow.y = posView.y + i*m_nGrideSize;
	
			g_objGameMap.MapScaleShowPos(posShow.x, posShow.y);
			int nIndex = this->GetGrid(posCellShow.x, posCellShow.y);
			
			if(nIndex == 65535)
			{
				if(bGrid)
				{
					CMyBitmap::ShowRect(posShow.x, posShow.y, 
						posShow.x + m_nGrideSize, posShow.y + m_nGrideSize, 0xffffff00); 
				}
				if(bPos)
				{
					char szPos[64];
					sprintf(szPos, "【%d,%d】", posCellShow.x, posCellShow.y);
					CMySize sizeFont;
					CMyBitmap::GetFontSize(sizeFont);
					CMyBitmap::ShowString(posShow.x, posShow.y, 0xffffff, szPos);
				}
			}
			else
			{
				char szTitle[64];
				sprintf(szTitle, "Puzzle%d", nIndex);
				CAni* pAni = g_objGameDataSet.GetDataAni(m_szAniFile, szTitle, EXIGENCE_IMMEDIATE, g_objGameDataSet.m_dwPuzzleLife);
				if(pAni)
				{
					CMyBitmap* pBmp = pAni->GetFrame(0);
					if(pBmp)
					{
						DWORD dwARGB = m_dwColor;
						unsigned char ucA, ucR, ucG, ucB;
						ucA = dwARGB >> 24;
						ucR = (dwARGB & 0x00ff0000) >> 16;
						ucG = (dwARGB & 0x0000ff00) >> 8;
						ucB = dwARGB & 0x000000ff;
						pBmp->SetColor(ucA, ucR, ucG, ucB);
					}
					if(m_bTerrain)
					{
						CMyRect rect;
						rect.l = posShow.x;
						rect.t = posShow.y;
						rect.r = posShow.x + nRealGridrSize;
						rect.b = posShow.y + nRealGridrSize;
						this->TestRect(rect, true, pBmp->IsbTransparentFormat());
						
						pAni->ShowEx(dwFrame, posShow.x, posShow.y, NULL, nRealGridrSize, nRealGridrSize);
					}
					else
					{	
						CMyRect rect;
						rect.l = posShow.x;
						rect.t = posShow.y;
						rect.r = posShow.x + nRealGridrSize;
						rect.b = posShow.y + nRealGridrSize;
						if(this->TestRect(rect, false, pBmp->IsbTransparentFormat()))
							pAni->ShowEx(dwFrame, posShow.x, posShow.y, NULL, nRealGridrSize, nRealGridrSize);
						else
							int ll = 0;
					}

					if(bGrid)
					{
						CMyBitmap::ShowRect(posShow.x, posShow.y, 
									posShow.x + m_nGrideSize, posShow.y + nRealGridrSize, 0xffffff00); 
					}
					if(bPos)
					{
						char szPos[64];
						sprintf(szPos, "【%d,%d,%d】", posCellShow.x, posCellShow.y, nIndex);
						CMySize sizeFont;
						CMyBitmap::GetFontSize(sizeFont);
						CMyBitmap::ShowString(posShow.x, posShow.y, 0xffffff00, szPos);
					}
				}
			}
			
		}
	}
	
}

BOOL CPuzzleBmp::Load(char* pszFile)
{
	if(!pszFile)
		return false;
	
	FILE* fp = fopen(pszFile, "rb");
	if(!fp)
		return false;
	char szHeader[8]="";
	fread(szHeader, 1, 8, fp);
	m_dwVersion = 0;
	if(strcmp(szHeader, "PUZZLE") == 0)
		m_dwVersion = 1;
	else
	{
		if(strcmp(szHeader, "PUZZLE2") == 0)
			m_dwVersion = 2;
	}
	
	if(m_dwVersion == 0)
	{
		fclose(fp);
		return false;
	}
	char szAni[256];
	fread(szAni, 1, 256, fp);
	this->SetAniFile(szAni);
	CMySize infoSize;
	fread(&infoSize.iWidth, sizeof(UINT), 1, fp);
	fread(&infoSize.iHeight, sizeof(UINT), 1, fp);
	this->SetSize(infoSize);
	
	fread(m_usPuzzleIndex, sizeof(unsigned short), m_nPuzzleAmount, fp);
	if(m_dwVersion == 2)
	{
		fread(&m_nRollSpeedX, sizeof(int), 1, fp);
		fread(&m_nRollSpeedY, sizeof(int), 1, fp);
	}
	else
	{
		m_nRollSpeedX = m_nRollSpeedY = 0;
	}
	fclose(fp);
	return true;
}
unsigned short CPuzzleBmp::GetGrid(int iPosX, int iPosY)
{
	unsigned short usIndex;
	if((iPosX < 0)||(iPosY < 0) || (iPosX >= m_infoSize.iWidth) || ((iPosY >= m_infoSize.iHeight)))
		return 65535;
	if((iPosY * m_infoSize.iWidth + iPosX) >= m_nPuzzleAmount)
		return 65535;
	unsigned short* pusIndex = m_usPuzzleIndex + iPosY * m_infoSize.iWidth + iPosX;	
	usIndex = *pusIndex;
	return  usIndex;
}
void CPuzzleBmp::GetSize(CMySize &infoSize)
{
	infoSize.iHeight = m_infoSize.iHeight * m_nGrideSize;
	infoSize.iWidth  = m_infoSize.iWidth  * m_nGrideSize;
}
void CPuzzleBmp::PreLoad(int iPosX, int iPosY)
{
	CMyPos posCell;
	posCell.x = -iPosX/m_nGrideSize;
	posCell.y = -iPosY/m_nGrideSize;
	
	CMyPos posView;
	posView.x  =  iPosX + posCell.x*m_nGrideSize;
	posView.y  =  iPosY + posCell.y*m_nGrideSize;
	
	int nAmountX = PUZZLE_SCRX/m_nGrideSize+2;
	int nAmountY = PUZZLE_SCRY/m_nGrideSize+2;
	
	int nPreLoadSize =  g_objGameDataSet.m_dwPuzzlePreloadSize;
	for(int i = 0-nPreLoadSize; i < nAmountY+nPreLoadSize; i++)
	{
		for(int j = 0-nPreLoadSize; j< nAmountX+nPreLoadSize; j++)
		{
			CMyPos posCellShow;
			
			posCellShow.x = posCell.x + j;
			posCellShow.y = posCell.y + i;
			
			if(posCellShow.x < 0)
				continue;
			if(posCellShow.y < 0)
				continue;
			
			CMySize infoSize;
			this->GetSizeByGride(infoSize);
			
			if(posCellShow.x >= infoSize.iWidth)
				continue;
			if(posCellShow.y >= infoSize.iHeight)
				continue;
			
			int nDequeIndex = posCellShow.y*m_infoSize.iWidth +posCellShow.x;
			
			if(nDequeIndex >= m_nPuzzleAmount)
				continue;
			if(nDequeIndex < 0)
				continue;
			
			unsigned short* pusIndex = m_usPuzzleIndex+nDequeIndex;

			int nIndex = (int)*pusIndex;
			
			if(nIndex == 65535)
			{
			}
			else
			{
				char szTitle[64];
				sprintf(szTitle, "Puzzle%d", nIndex);
				g_objGameDataSet.GetDataAni(m_szAniFile, szTitle, EXIGENCE_NORMAL, g_objGameDataSet.m_dwPuzzleLife);
			}
			
		}
	}
	
}
BOOL CPuzzleBmp::TestRect(CMyRect rectInfo, BOOL bTerrain, BOOL bTransparent)
{
	if(bTerrain && (!bTransparent) && (s_nRectAmount < _MAX_DIRTY_RECT))
	{
		s_setRect[s_nRectAmount] = rectInfo;
		s_nRectAmount++;
	}
	return true;
}
int  CPuzzleBmp::GetNormalGrideSize()
{
	return PUZZLE_GRIDE_SIZE;
}
