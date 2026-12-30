#include "MagicData.h"

CMagicData::CMagicData() 
{
	this->Create();
}

CMagicData::~CMagicData()
{
	this->Destroy();
}

void CMagicData::Create()
{
	const char szIniFile[] = "ini/MagicType.ini";
	DWORD dwData[64];
	char szFileName[_MAX_NAMESIZE];
	char szDisc[64];
	char szDiscEx[64];
	
	char szLine[1024];
	FILE* fp = fopen(szIniFile, "r");
	if(!fp)
		return;

	while(true)
	{
		char	szIntoneEffect[64];
		char	szIntoneSound[_MAX_PATH];
		char	szSenderEffect[64];
		char	szSenderSound[_MAX_PATH];
		DWORD	dwTargetDelay;
		char	szTargetEffect[64];
		char	szTargetSound[_MAX_PATH];
		char	szGroundEffect[64];
		char	szTraceEffect[64];

		int nResult = fscanf(fp, "%u %u %s %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %s %s %s %s %s %s %u %s %s %s %s %u %u %u/n", 
					&dwData[0], &dwData[1], szFileName,
					&dwData[2], &dwData[3], &dwData[4], &dwData[5], &dwData[6],
					&dwData[7], &dwData[8], &dwData[9], &dwData[10], &dwData[11],
					&dwData[12], &dwData[13], &dwData[14], &dwData[15], &dwData[16], 
					&dwData[17], &dwData[18], &dwData[19], 
					&dwData[20], &dwData[21], &dwData[22], &dwData[23], &dwData[24], &dwData[25], &dwData[26],
					&dwData[27], &dwData[28], &dwData[29], &dwData[30],
					&dwData[31], &dwData[32], szDisc, szDiscEx, szIntoneEffect, szIntoneSound, szSenderEffect,
					szSenderSound, &dwTargetDelay, szTargetEffect, szTargetSound, 
					szGroundEffect, szTraceEffect, &dwData[33], &dwData[34], &dwData[35]);
		if(nResult == EOF)
		{
			fclose(fp);
			return;
		}
		if(nResult != 48)
		{
			fscanf(fp, "%s/n", szLine);
			continue;
		}
			
		MagicTypeInfo* pInfo = new 	MagicTypeInfo;
		MYASSERT(pInfo);

		pInfo->idMagicType = dwData[0];
		pInfo->dwActionSort = dwData[1];
		strcpy(pInfo->szName, szFileName);
		pInfo->dwCrime = dwData[2];
		pInfo->dwGround = dwData[3];
		pInfo->dwMulti = dwData[4];
		pInfo->dwTarget = dwData[5];
		pInfo->dwLevel = dwData[6];
		pInfo->dwMpCost = dwData[7];
		pInfo->dwPower = dwData[8];
		pInfo->dwIntoneDuration = dwData[9];
		pInfo->dwHitPoint = dwData[10];
		pInfo->dwDuration = dwData[11];
		pInfo->dwRange = dwData[12];
		pInfo->dwDistance = dwData[13];
		pInfo->dwStatus = dwData[14];
		pInfo->dwProfessionalRequired = dwData[15];
		pInfo->dwExpRequired = dwData[16];
		pInfo->dwMonsterLevelRequired	= dwData[17];
		pInfo->dwXp			 = dwData[18];
		pInfo->dwWeaponSubType = dwData[19];
		pInfo->dwActiveTime	= dwData[20];	
		pInfo->dwAutoActive = dwData[21];	
		pInfo->dwFloorAttribute = dwData[22];
		pInfo->dwAutoLearn = dwData[23];	
		pInfo->dwLearnLevel = dwData[24];	
		pInfo->dwDropWeapon = dwData[25];	
		pInfo->dwUsePP = dwData[26];

		pInfo->dwWeaponHit = dwData[27];
		pInfo->idUseItem = dwData[28];
		pInfo->idNextMagic = dwData[29];
		pInfo->dwMagicBreak = dwData[30];


		pInfo->dwClientRepresent	= dwData[31];
		pInfo->dwSenderAction		= dwData[32];
		pInfo->dwScreenRepresent	= dwData[33];
		pInfo->dwCanBeusedInMarket	= dwData[34];
		pInfo->dwTargetWoundDelay	= dwData[35];
		strcpy(pInfo->szDisc, szDisc);
		strcpy(pInfo->szDiscEx, szDiscEx);
		strcpy(pInfo->szIntoneEffect, szIntoneEffect);
		strcpy(pInfo->szIntoneSound, szIntoneSound);
		strcpy(pInfo->szSenderEffect, szSenderEffect);
		strcpy(pInfo->szSenderSound, szSenderSound);
		pInfo->dwTargetDelay =  dwTargetDelay;
		strcpy(pInfo->szTargetEffect, szTargetEffect);
		strcpy(pInfo->szTargetSound, szTargetSound);
		strcpy(pInfo->szGroundEffect, szGroundEffect);
		strcpy(pInfo->szTraceEffect, szTraceEffect);
		m_setMagicType.push_back(pInfo);
	}
	
}
void CMagicData::Destroy()
{
	int nAmount = m_setMagicType.size();
	for(int i = 0; i < nAmount; i ++)
	{
		MagicTypeInfo* pInfo = m_setMagicType[i];
		SAFE_DELETE(pInfo);
	}
	m_setMagicType.clear();
}
BOOL CMagicData::GetMagicTypeInfo(OBJID dwIDType, DWORD dwLevel, MagicTypeInfo& infoMagic)
{
	int nAmount = m_setMagicType.size();
	for(int i = 0; i < nAmount; i ++)
	{
		MagicTypeInfo* pInfo = m_setMagicType[i];

		if	(pInfo && 
			(pInfo->idMagicType == dwIDType) && 
			(pInfo->dwLevel == dwLevel))
		{
			memcpy(&infoMagic, pInfo, sizeof(MagicTypeInfo));
			return true;
		}
	}
	return false;
}
