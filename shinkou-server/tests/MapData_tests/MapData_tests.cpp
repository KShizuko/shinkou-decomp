#include "CppUnitTest.h"
#include "MapData_tests.h"
#include "typedef.h"
#include "I_MapData.h"
#include "MapData.h"
#include <stddef.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(PassageInfo) == 12, "");
static_assert(sizeof(CCell) == 5, "");
static_assert(sizeof(PASSPATH0) == 24 && offsetof(PASSPATH0, nSize) == 16 && offsetof(PASSPATH0, pPath) == 20, "");
static_assert(sizeof(POINT) == 8 && sizeof(SIZE) == 8, "");

namespace
{
	const int	MAP_SIZE	= 16;

	IMapData*	LoadMap(int nDoc, const TestMap& map, int nPuzzleCx = 4, int nPuzzleCy = 2, LPCTSTR pszVersion = NULL)
	{
		char	szDmap[64], szPuzzle[64], szIni[256];
		sprintf(szDmap, "map\\test%d.dmap", nDoc);
		sprintf(szPuzzle, "map\\test%d.pul", nDoc);
		Assert::IsTrue(const_cast<TestMap&>(map).Save(szDmap, szPuzzle, nPuzzleCx, nPuzzleCy));
		sprintf(szIni, "[Map%d]\nFile=%s\n", nDoc, szDmap);
		Assert::IsTrue(WriteText("ini\\gamemap.ini", szIni));
		return IMapData::CreateNew(nDoc, pszVersion);
	}

	int	Dist2(POINT a, POINT b)	{ return (a.x-b.x)*(a.x-b.x) + (a.y-b.y)*(a.y-b.y); }

	TestMap	OpenMap()
	{
		TestMap	map(MAP_SIZE);
		for(int y = 0; y < MAP_SIZE; y++)
			for(int x = 0; x < MAP_SIZE; x++)
				map.Set(x, y, 0, 5);
		return map;
	}

	POINT	Walk(POINT pos, const PASSPATH0* pPath, IMapData* pMap, bool* pbAllOpen)
	{
		const int	nX[8] = {0, -1, -1, -1,  0,  1, 1, 1};
		const int	nY[8] = {1,  1,  0, -1, -1, -1, 0, 1};
		*pbAllOpen = true;
		for(int i = 0; i < pPath->nSize; i++)
		{
			pos.x += nX[(int)pPath->pPath[i]];
			pos.y += nY[(int)pPath->pPath[i]];
			if(pMap->GetFloorMask(pos.x, pos.y) != 0)
				*pbAllOpen = false;
		}
		return pos;
	}
}

TEST_CLASS(MapDataTests)
{
public:
	TEST_METHOD_INITIALIZE(EnterFolder)	{ EnterTestFolder(); }

	TEST_METHOD(LoadsAMapWithItsCovers)
	{
		TestMap	map = OpenMap();
		map.Set(8, 8, 0, 9);
		map.Set(10, 10, 1, 5);
		map.Set(9, 9, 0, -3);
		map.AddPassage(3, 4, 2);
		map.m_nCovers = 2;
		IMapData*	pMap = LoadMap(1, map);
		Assert::IsNotNull(pMap);
		Assert::AreEqual(MAP_SIZE, pMap->GetMapWidth());
		Assert::AreEqual(MAP_SIZE, pMap->GetMapHeight());
		Assert::AreEqual(2, pMap->GetPassage(3, 4));
		Assert::AreEqual(PASSAGE_NONE, pMap->GetPassage(4, 3));
		Assert::AreEqual(0ul, pMap->GetFloorMask(8, 8));
		Assert::AreEqual(1ul, pMap->GetFloorMask(10, 10));
		Assert::AreEqual(9, pMap->GetFloorAlt(8, 8));
		Assert::AreEqual(9, pMap->GetSurfaceAlt(8, 8));
		Assert::AreEqual(-3, pMap->GetFloorAlt(9, 9));
		Assert::AreEqual(0, pMap->GetFloorAttr(8, 8));
		pMap->Release();
	}

	TEST_METHOD(PuzzleMasksTheCornersOutsideItsDiamond)
	{
		IMapData*	pMap = LoadMap(2, OpenMap());
		Assert::IsNotNull(pMap);
		Assert::AreEqual(1ul, pMap->GetFloorMask(0, 0));
		Assert::AreEqual(1ul, pMap->GetFloorMask(3, 0));
		Assert::AreEqual(1ul, pMap->GetFloorMask(0, 3));
		Assert::AreEqual(0ul, pMap->GetFloorMask(4, 0));
		Assert::AreEqual(0ul, pMap->GetFloorMask(2, 2));
		Assert::AreEqual(1ul, pMap->GetFloorMask(15, 15));
		Assert::AreEqual(1ul, pMap->GetFloorMask(12, 15));
		Assert::AreEqual(0ul, pMap->GetFloorMask(11, 15));
		Assert::AreEqual(1ul, pMap->GetFloorMask(15, 0));
		Assert::AreEqual(1ul, pMap->GetFloorMask(0, 15));
		Assert::AreEqual(0ul, pMap->GetFloorMask(8, 8));
		pMap->Release();
	}

	TEST_METHOD(RefusesAWrongRowChecksum)
	{
		TestMap	map = OpenMap();
		map.m_bBadChecksum = true;
		Assert::IsNull(LoadMap(3, map));
	}

	TEST_METHOD(RefusesAnObjectTypeItDoesNotName)
	{
		TestMap	map = OpenMap();
		map.m_nUnknownType = 2;
		Assert::IsNull(LoadMap(4, map));
	}

	TEST_METHOD(RefusesCoversWithTheShowWay)
	{
		TestMap	map = OpenMap();
		map.m_nCovers = 2;
		map.m_bLongCovers = true;
		Assert::IsNull(LoadMap(21, map));
	}

	TEST_METHOD(RefusesASoundWithTheInterval)
	{
		TestMap	map = OpenMap();
		map.m_bLongSound = true;
		Assert::IsNull(LoadMap(22, map));
	}

	TEST_METHOD(RefusesAMissingFile)
	{
		Assert::IsTrue(WriteText("ini\\gamemap.ini", "[Map5]\nFile=map\\none.dmap\n"));
		Assert::IsNull(IMapData::CreateNew(5));
		Assert::IsNull(IMapData::CreateNew(6));
	}

	TEST_METHOD(FindsAStraightPath)
	{
		IMapData*	pMap = LoadMap(7, OpenMap());
		Assert::IsNotNull(pMap);
		char	buf[256];
		PASSPATH0*	pPath = (PASSPATH0*)buf;
		POINT	posFrom = { 5, 5 }, posTo = { 8, 5 };
		Assert::IsTrue(pMap->FindPath(pPath, sizeof(buf), posFrom, posTo, NULL));
		Assert::AreEqual(3, pPath->nSize);
		for(int i = 0; i < 3; i++)
			Assert::AreEqual(6, (int)pPath->pPath[i]);
		Assert::AreEqual(5L, pPath->posStart.x);
		Assert::AreEqual(8L, pPath->posStop.x);
		Assert::AreEqual(5L, pPath->posStop.y);
		pMap->Release();
	}

	TEST_METHOD(FindsAPathAroundAWall)
	{
		TestMap	map = OpenMap();
		for(int y = 3; y <= 7; y++)
			map.Set(7, y, 1, 5);
		IMapData*	pMap = LoadMap(8, map);
		Assert::IsNotNull(pMap);
		char	buf[256];
		PASSPATH0*	pPath = (PASSPATH0*)buf;
		POINT	posFrom = { 5, 5 }, posTo = { 9, 5 };
		Assert::IsTrue(pMap->FindPath(pPath, sizeof(buf), posFrom, posTo, NULL));
		bool	bAllOpen = false;
		POINT	posEnd = Walk(posFrom, pPath, pMap, &bAllOpen);
		Assert::IsTrue(bAllOpen);
		Assert::AreEqual(9L, posEnd.x);
		Assert::AreEqual(5L, posEnd.y);
		Assert::AreEqual(9L, pPath->posStop.x);
		Assert::IsTrue(pPath->nSize > 4);
		pMap->Release();
	}

	TEST_METHOD(StopsAtAClimbTooHigh)
	{
		TestMap	map = OpenMap();
		for(int y = 0; y < MAP_SIZE; y++)
			map.Set(7, y, 0, 31);
		IMapData*	pMap = LoadMap(9, map);
		Assert::IsNotNull(pMap);
		char	buf[256];
		PASSPATH0*	pPath = (PASSPATH0*)buf;
		POINT	posFrom = { 5, 8 }, posTo = { 9, 8 };
		Assert::IsTrue(pMap->FindPath(pPath, sizeof(buf), posFrom, posTo, NULL));
		Assert::AreEqual(6L, pPath->posStop.x);
		Assert::AreEqual(8L, pPath->posStop.y);
		pMap->Release();
	}

	TEST_METHOD(TerrainItemLayersComeAndGo)
	{
		IMapData*	pMap = LoadMap(10, OpenMap());
		Assert::IsNotNull(pMap);
		Assert::IsTrue(SaveScene("map\\item.scene", 2, 1, 1, 10, 0, 0));
		Assert::IsTrue(WriteText("ini\\TerrainNpc.ini", "[NpcType5]\nDir3=map\\item.scene\n"));
		Assert::IsTrue(pMap->AddTerrainItem(77, 8, 8, 53));
		Assert::AreEqual(1ul, pMap->GetFloorMask(8, 8));
		Assert::AreEqual(1ul, pMap->GetFloorMask(7, 8));
		Assert::AreEqual(0ul, pMap->GetFloorMask(9, 8));
		Assert::AreEqual(15, pMap->GetFloorAlt(8, 8));
		Assert::AreEqual(5, pMap->GetSurfaceAlt(8, 8));
		Assert::AreEqual(7, pMap->GetFloorAttr(8, 8));
		Assert::IsTrue(pMap->DelTerrainItem(77));
		Assert::AreEqual(0ul, pMap->GetFloorMask(8, 8));
		Assert::AreEqual(5, pMap->GetFloorAlt(8, 8));
		Assert::IsFalse(pMap->AddTerrainItem(78, 8, 8, 64));
		pMap->Release();
	}

	TEST_METHOD(RolesAreCountedPerCell)
	{
		IMapData*	pMap = LoadMap(11, OpenMap());
		Assert::IsNotNull(pMap);
		pMap->IncRole(8, 8);
		pMap->IncRole(8, 8);
		pMap->IncRole(8, 8, 3);
		Assert::AreEqual(5, pMap->GetRoleAmount(8, 8));
		Assert::AreEqual(0, pMap->GetRoleAmount(8, 9));
		pMap->DecRole(8, 8, 2);
		Assert::AreEqual(3, pMap->GetRoleAmount(8, 8));
		pMap->DecRole(8, 8, 4);
		Assert::AreEqual(3, pMap->GetRoleAmount(8, 8));
		pMap->IncRole(8, 8, 125);
		Assert::AreEqual(3, pMap->GetRoleAmount(8, 8));
		pMap->DecRole(8, 8, 3);
		pMap->Release();
	}
	TEST_METHOD(ServersModeHalvesThePuzzleBlocks)
	{
		IMapData*	pMap = LoadMap(12, OpenMap(), 8, 2, "version");
		Assert::IsNotNull(pMap);
		Assert::AreEqual(1ul, pMap->GetFloorMask(7, 0));
		Assert::AreEqual(0ul, pMap->GetFloorMask(8, 0));
		Assert::AreEqual(1ul, pMap->GetFloorMask(8, 15));
		Assert::AreEqual(0ul, pMap->GetFloorMask(0, 15));
		pMap->Release();
		pMap = LoadMap(13, OpenMap(), 8, 2);
		Assert::IsNotNull(pMap);
		Assert::AreEqual(1ul, pMap->GetFloorMask(11, 0));
		Assert::AreEqual(0ul, pMap->GetFloorMask(12, 0));
		pMap->Release();
	}
	TEST_METHOD(RowChecksumWrapsPastTwoToThe31)
	{
		TestMap	map = OpenMap();
		for(int x = 4; x < 12; x++)
		{
			map.Set(x, 8, 0xFFFF, 5);
			map.SetTerrain(x, 8, 0xFFFF);
		}
		IMapData*	pMap = LoadMap(14, map);
		Assert::IsNotNull(pMap);
		Assert::AreEqual(1ul, pMap->GetFloorMask(4, 8));
		pMap->Release();
	}

	TEST_METHOD(RefusesAMissingPuzzle)
	{
		Assert::IsTrue(OpenMap().Save("map\\nopuzzle.dmap", "map\\absent.pul", 4, 2));
		::DeleteFileA("map\\absent.pul");
		Assert::IsTrue(WriteText("ini\\gamemap.ini", "[Map15]\nFile=map\\nopuzzle.dmap\n"));
		Assert::IsNull(IMapData::CreateNew(15));
	}

	TEST_METHOD(TerrainObjectInTheMapIsPlaced)
	{
		Assert::IsTrue(SaveScene("map\\inmap.scene", 1, 2, 1, 20, 2, 0));
		TestMap	map = OpenMap();
		map.m_pszTerrainScene = "map\\inmap.scene";
		map.m_posTerrain.x = 6;
		map.m_posTerrain.y = 9;
		IMapData*	pMap = LoadMap(16, map);
		Assert::IsNotNull(pMap);
		Assert::AreEqual(1ul, pMap->GetFloorMask(8, 9));
		Assert::AreEqual(1ul, pMap->GetFloorMask(8, 8));
		Assert::AreEqual(0ul, pMap->GetFloorMask(6, 9));
		Assert::AreEqual(25, pMap->GetFloorAlt(8, 9));
		pMap->Release();
	}

	TEST_METHOD(ClimbsTwentyFiveAndNoMore)
	{
		TestMap	map = OpenMap();
		for(int y = 0; y < MAP_SIZE; y++)
			map.Set(7, y, 0, 30);
		IMapData*	pMap = LoadMap(17, map);
		Assert::IsNotNull(pMap);
		char	buf[256];
		PASSPATH0*	pPath = (PASSPATH0*)buf;
		POINT	posFrom = { 5, 8 }, posTo = { 9, 8 };
		Assert::IsTrue(pMap->FindPath(pPath, sizeof(buf), posFrom, posTo, NULL));
		Assert::AreEqual(9L, pPath->posStop.x);
		pMap->Release();
	}

	TEST_METHOD(EscapeModeLeadsAway)
	{
		IMapData*	pMap = LoadMap(18, OpenMap());
		Assert::IsNotNull(pMap);
		char	buf[256];
		PASSPATH0*	pPath = (PASSPATH0*)buf;
		POINT	posFrom = { 8, 8 }, posFrom2 = { 9, 8 };
		Assert::IsTrue(pMap->FindPath(pPath, sizeof(buf), posFrom, posFrom2, NULL, 3));
		Assert::IsTrue(pPath->nSize > 0);
		Assert::IsTrue(Dist2(pPath->posStop, posFrom2) >= 9);
		bool	bAllOpen = false;
		POINT	posEnd = Walk(posFrom, pPath, pMap, &bAllOpen);
		Assert::IsTrue(bAllOpen);
		Assert::AreEqual(pPath->posStop.x, posEnd.x);
		Assert::AreEqual(pPath->posStop.y, posEnd.y);
		pMap->Release();
	}

	TEST_METHOD(BufferCutsThePathShort)
	{
		IMapData*	pMap = LoadMap(19, OpenMap());
		Assert::IsNotNull(pMap);
		char	buf[sizeof(PASSPATH0) + 6];
		PASSPATH0*	pPath = (PASSPATH0*)buf;
		POINT	posFrom = { 2, 8 }, posTo = { 12, 8 };
		Assert::IsTrue(pMap->FindPath(pPath, sizeof(buf), posFrom, posTo, NULL));
		Assert::AreEqual(6, pPath->nSize);
		Assert::AreEqual(12L, pPath->posStop.x);
		pMap->Release();
	}

	TEST_METHOD(SearchStopsAfterSixtyFourNodes)
	{
		TestMap	map = OpenMap();
		for(int y = 0; y < MAP_SIZE - 1; y++)
			map.Set(8, y, 1, 5);
		IMapData*	pMap = LoadMap(20, map);
		Assert::IsNotNull(pMap);
		char	buf[256];
		PASSPATH0*	pPath = (PASSPATH0*)buf;
		POINT	posFrom = { 6, 4 }, posTo = { 10, 4 };
		Assert::IsTrue(pMap->FindPath(pPath, sizeof(buf), posFrom, posTo, NULL));
		Assert::IsTrue(pPath->posStop.x < 8);
		Assert::AreEqual(7L, pPath->posStop.x);
		pMap->Release();
	}
};
