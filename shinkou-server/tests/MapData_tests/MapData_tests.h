#pragma once
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <vector>

class MapFileWriter
{
public:
	void	Bytes(const void* p, int n);
	void	Int(int n);
	void	UShort(unsigned short n);
	void	Short(short n);
	void	Text(const char* psz, int nSize);
	void	Zeros(int n);
	bool	Save(const char* pszFile);
private:
	std::vector<char>	m_buf;
};

struct TestPassage { int x, y, idx; };

class TestMap
{
public:
	explicit TestMap(int nSize);
	void	Set(int x, int y, unsigned short nMask, short nAlt)	{ m_setMask[x + y*m_nSize] = nMask; m_setAlt[x + y*m_nSize] = nAlt; }
	void	SetTerrain(int x, int y, unsigned short nTerrain)	{ m_setTerrain[x + y*m_nSize] = nTerrain; }
	void	AddPassage(int x, int y, int idx)	{ TestPassage p = { x, y, idx }; m_setPassage.push_back(p); }
	bool	Save(const char* pszDmap, const char* pszPuzzle, int nPuzzleCx, int nPuzzleCy);
public:
	int		m_nSize;
	std::vector<unsigned short>	m_setMask;
	std::vector<unsigned short>	m_setTerrain;
	std::vector<short>			m_setAlt;
	std::vector<TestPassage>	m_setPassage;
	int		m_nCovers;
	bool	m_bLongCovers;
	bool	m_bLongSound;
	int		m_nUnknownType;
	bool	m_bBadChecksum;
	const char*	m_pszTerrainScene;
	POINT		m_posTerrain;
};

bool	SaveScene(const char* pszFile, int nCx, int nCy, DWORD dwMask, int nAlt, int nOffsetX, int nOffsetY);
bool	WriteText(const char* pszFile, const char* pszText);
const char*	EnterTestFolder();
