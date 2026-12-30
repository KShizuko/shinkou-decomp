#ifndef _TERRAINLAYER_H
#define _TERRAINLAYER_H
#include "MapLayer.h"
#include "PuzzleBmp.h"
#include "Layer.h"
#include "2DMapRegion.h"
#include "3DRole.h"
typedef struct
{
	DWORD	dwTimeBegin;
	int		nPosX;
	int		nPosY;
	int		nBeginX;
	int		nBeginY;
	int		nEndX;
	int		nEndY;
	float	fScale;
	BOOL	bFly;
}DragonInfo;
typedef struct
{
	int nPosX;
	int nPosY;
	int nIndex;
}PassageInfo;
#include <deque>
using namespace std;
typedef deque<PassageInfo* >  DEQUE_PASSAGE;
typedef deque<C2DMapRegion* > DEQUE_REGION;

class CTerrainLayer : public CMapLayer
{
public:
	CTerrainLayer();
	~CTerrainLayer();
	
private:
	char m_szPuzzleFile[_MAX_PATH];
	CPuzzleBmp	m_bmpPuzzle;
	DEQUE_PASSAGE m_setPassage;
	DEQUE_REGION  m_setRegion;
	C3DRole		m_objDragon;
	DragonInfo	m_infoDragon[5];
	void ShowDragon();
public:
	void Show(CMyPos posShow);
	void Process(void* pInfo);
	int  GetType();
	int  GetExitIndex(CMyPos posCell);

public:
	static CTerrainLayer* CreateNew();
	
public:
	void LoadPuzzle(char* pszFile);
	void ClearPassage();
	void AddPassage(CMyPos posMap, int nIndex);
	
	void ClearRegion();
	void AddRegion(C2DMapRegion* pRegion);
	int  GetRegionAmount();
	C2DMapRegion* GetRegionByINdex(int nIndex);

	void GetPuzzleSize(CMySize& infoSize);
	int GetPuzzleGrideSize();
	char* GetPuzleFileName(){return m_szPuzzleFile;}


	void LoadDataPassage(FILE* fp);




	void SetPuzzleGrideSize(int nSize){m_bmpPuzzle.SetGrideSize(nSize);}
};
#endif
