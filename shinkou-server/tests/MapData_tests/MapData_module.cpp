#include "CppUnitTest.h"
#include "MapData_tests.h"
#include <time.h>
#include "logfile.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

const char*	EnterTestFolder()
{
	static char	szFolder[MAX_PATH] = "";
	if(!szFolder[0])
	{
		char	szTemp[MAX_PATH] = "";
		::GetTempPathA(MAX_PATH, szTemp);
		sprintf(szFolder, "%sshinkou_mapdata_tests", szTemp);
	}
	::CreateDirectoryA(szFolder, NULL);
	::SetCurrentDirectoryA(szFolder);
	::CreateDirectoryA("ini", NULL);
	::CreateDirectoryA("map", NULL);
	return szFolder;
}

TEST_MODULE_INITIALIZE(MapDataTestsStart)
{
	char	szLog[MAX_PATH] = "";
	sprintf(szLog, "%s\\mapdata_tests", EnterTestFolder());
	InitLog("MapData_tests", szLog, time(NULL));
}

void	MapFileWriter::Bytes(const void* p, int n)	{ m_buf.insert(m_buf.end(), (const char*)p, (const char*)p + n); }
void	MapFileWriter::Int(int n)					{ Bytes(&n, 4); }
void	MapFileWriter::UShort(unsigned short n)		{ Bytes(&n, 2); }
void	MapFileWriter::Short(short n)				{ Bytes(&n, 2); }
void	MapFileWriter::Text(const char* psz, int nSize)
{
	std::vector<char>	buf(nSize, 0);
	strncpy(&buf[0], psz, nSize - 1);
	Bytes(&buf[0], nSize);
}
void	MapFileWriter::Zeros(int n)					{ m_buf.insert(m_buf.end(), n, 0); }
bool	MapFileWriter::Save(const char* pszFile)
{
	FILE*	fp = fopen(pszFile, "wb");
	if(!fp)
		return false;
	bool	bOk = fwrite(&m_buf[0], 1, m_buf.size(), fp) == m_buf.size();
	fclose(fp);
	return bOk;
}

TestMap::TestMap(int nSize) : m_nSize(nSize), m_setMask(nSize*nSize, 0), m_setTerrain(nSize*nSize, 0), m_setAlt(nSize*nSize, 0),
	m_nCovers(0), m_bLongCovers(false), m_bLongSound(false), m_nUnknownType(0), m_bBadChecksum(false), m_pszTerrainScene(NULL)
{
	m_posTerrain.x = m_posTerrain.y = 0;
}

bool	TestMap::Save(const char* pszDmap, const char* pszPuzzle, int nPuzzleCx, int nPuzzleCy)
{
	MapFileWriter	w;
	w.Text("DMAP", 8);
	w.Text(pszPuzzle, MAX_PATH);
	w.Int(m_nSize);
	w.Int(m_nSize);
	for(int i = 0; i < m_nSize; i++)
	{
		DWORD	dwCheck = 0;
		for(int j = 0; j < m_nSize; j++)
		{
			int	idx = j + i*m_nSize;
			w.UShort(m_setMask[idx]);
			w.UShort(m_setTerrain[idx]);
			w.Short(m_setAlt[idx]);
			DWORD	dwMask = m_setMask[idx], nTerrian = m_setTerrain[idx];
			DWORD	nAlt = (DWORD)(int)m_setAlt[idx];
			dwCheck += dwMask * (nTerrian+i+1) + (nAlt+2)*(j+1+nTerrian);
		}
		w.Int(m_bBadChecksum && i == m_nSize/2 ? (int)dwCheck + 1 : (int)dwCheck);
	}
	w.Int((int)m_setPassage.size());
	for(size_t k = 0; k < m_setPassage.size(); k++)
	{
		w.Int(m_setPassage[k].x);
		w.Int(m_setPassage[k].y);
		w.Int(m_setPassage[k].idx);
	}
	int	nObjs = m_nCovers + 3 + (m_nUnknownType ? 1 : 0) + (m_pszTerrainScene ? 1 : 0);
	w.Int(nObjs);
	for(int c = 0; c < m_nCovers; c++)
	{
		w.Int(4);
		w.Text("cover.ani", MAX_PATH);
		w.Text("cover", 128);
		w.Zeros(4*7);
		if(m_bLongCovers)
			w.Int(0);
	}
	w.Int(15);
	w.Text("sound.wav", MAX_PATH);
	w.Zeros(8 + 8);
	if(m_bLongSound)
		w.Int(0);
	w.Int(10);
	w.Text("effect", 64);
	w.Zeros(8);
	w.Int(19);
	w.Text("effect", 64);
	w.Zeros(8 + 24);
	if(m_pszTerrainScene)
	{
		w.Int(1);
		w.Text(m_pszTerrainScene, MAX_PATH);
		w.Int(m_posTerrain.x);
		w.Int(m_posTerrain.y);
	}
	if(m_nUnknownType)
		w.Int(m_nUnknownType);
	if(!w.Save(pszDmap))
		return false;

	MapFileWriter	p;
	p.Text("PUZZLE", 8);
	p.Text("puzzle.ani", 256);
	p.Int(nPuzzleCx);
	p.Int(nPuzzleCy);
	return p.Save(pszPuzzle);
}

bool	SaveScene(const char* pszFile, int nCx, int nCy, DWORD dwMask, int nAlt, int nOffsetX, int nOffsetY)
{
	MapFileWriter	w;
	w.Int(1);
	w.Text("scene.ani", 256);
	w.Text("scene", 64);
	w.Int(0); w.Int(0);
	w.Int(200);
	w.Int(nCx); w.Int(nCy);
	w.Int(40);
	w.Int(nOffsetX); w.Int(nOffsetY);
	w.Int(0);
	for(int i = 0; i < nCx*nCy; i++)
	{
		w.Int((int)dwMask);
		w.Int(7);
		w.Int(nAlt);
	}
	return w.Save(pszFile);
}

bool	WriteText(const char* pszFile, const char* pszText)
{
	FILE*	fp = fopen(pszFile, "w");
	if(!fp)
		return false;
	fputs(pszText, fp);
	fclose(fp);
	return true;
}
