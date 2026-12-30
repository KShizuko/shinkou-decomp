#pragma warning(disable:4786)
#include "2DMapTerrainObj.h"
#include "BaseFunc.h"
#include "3DGameMap.h"

C2DMapTerrainObj::C2DMapTerrainObj()
{
	m_bSyn = false;
	m_bFixed = true;
}

C2DMapTerrainObj::~C2DMapTerrainObj()
{
	this->ClearScenePart();
}

void C2DMapTerrainObj::AddPart(C2DMapTerrainObjPart* pPart)
{
	if(!pPart)
		return;
	m_setPart.push_back(pPart);
}

int C2DMapTerrainObj::GetPartAmount()
{
	return m_setPart.size();
}

C2DMapTerrainObjPart* C2DMapTerrainObj::GetPartByIndex(int nIndex)
{
	int nAmount = m_setPart.size();
	if((nIndex < 0) || (nIndex >= nAmount))
		return NULL;
	return m_setPart[nIndex];
}

void C2DMapTerrainObj::Show(void* pInfo)
{
	return;
}

void C2DMapTerrainObj::Load(char* pszFile)
{
	if(!pszFile)
		return;
	FILE* fp = fopen(pszFile, "rb");
	if(!fp)
		return;
	this->ClearScenePart();
	int nAmount;
	fread(&nAmount, sizeof(int), 1, fp);
	strcpy(m_szFileName, pszFile);
	for(int i = 0; i < nAmount; i ++)
	{
		C2DMapTerrainObjPart* pPart = new C2DMapTerrainObjPart;
		if(pPart)
		{
			pPart->Load(fp);
		}
		this->AddPart(pPart);
	}
	
	this->SetPos(m_posCell);
	fclose(fp);
	
}

void C2DMapTerrainObj::ClearScenePart()
{
	int nAmount = m_setPart.size();
	for(int i = 0; i < nAmount; i++)
	{
		C2DMapTerrainObjPart* pPart = m_setPart[i];
		SAFE_DELETE(pPart);
	}
	m_setPart.clear();
}
BOOL C2DMapTerrainObj::IsFocus()
{
	int nAmount = m_setPart.size();
	for(int i = 0; i < nAmount; i++)
	{
		C2DMapTerrainObjPart* pPart = m_setPart[i];
		if(pPart && pPart->IsFocus())
		{
			return true;
		}
	}
	return false;
}
void C2DMapTerrainObj::SetPos(CMyPos posCell)
{
	m_posCell = posCell;
	int nAmount = m_setPart.size();
	for(int i = 0; i < nAmount; i++)
	{
		CMyPos posObj = posCell;
		C2DMapTerrainObjPart* pPart = m_setPart[i];
		posObj.x += pPart->GetSceneOffset().x;
		posObj.y += pPart->GetSceneOffset().y;
		if(pPart)
			pPart->SetPos(posObj);
	}
}
void C2DMapTerrainObj::LoadData(FILE* fp)
{
	if(!fp)
		return;
	fread(m_szFileName, sizeof(char), _MAX_PATH, fp);
	fread(&m_posCell.x, sizeof(int), 1, fp);
	fread(&m_posCell.y, sizeof(int), 1, fp);
	this->Load(m_szFileName);
}

void C2DMapTerrainObj::Process(void* pInfo)
{
	int nAmount = m_setPart.size();
	for(int i = 0; i < nAmount; i++)
	{
		C2DMapTerrainObjPart* pPart = m_setPart[i];
		if(pPart)
			pPart->Process(pInfo);
	}
}
