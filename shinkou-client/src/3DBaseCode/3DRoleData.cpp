#include "basefunc.h"
#include "3DRoleData.h"
#include "3DSimpleObj.h"
#include "GameDataSet.h"

const DWORD _ACTION_UNIVERSAL	= 999;
const DWORD _LOOKTYPE_UNIVERSAL = 999;
const DWORD _WEAPONTYPE_UNIVERSAL = 999;
const DWORD _PARTTYPE_UNIVERSAL = 999;
const DWORD _VARIABLE_UNIVERSAL = 999;

const char INI_EFFECT[]	="ini/effect.ini";

C3DRoleData g_obj3DRoleData;

DWORD RolePartInfoStr2ID( const char* str )
{
	int i;
	unsigned int v;
	static unsigned m[70];
	strncpy((char *)m,str,256);
	for (i=0;i<256/4 && m[i];i++) ;
	m[i++]=0x9BE74448,m[i++]=0x66F42C48;
	v=0xF4FA8928;
	__asm {
		mov esi,0x37A8470E		;x0=0x37A8470E
		mov edi,0x7758B42B		;y0=0x7758B42B
		xor ecx,ecx
_loop:
		mov ebx,0x267B0B11		;w=0x267B0B11
		rol v,1
		lea eax,m
		xor ebx,v
		mov eax,[eax+ecx*4]
		mov edx,ebx
		xor esi,eax
		xor edi,eax
		add edx,edi
		or edx,0x2040801		;a=0x2040801
		and edx,0xBFEF7FDF		;c=0xBFEF7FDF
		mov eax,esi
		mul edx
		adc eax,edx
		mov edx,ebx
		adc eax,0
		add edx,esi
		or edx,0x804021			;b=0x804021
		and edx,0x7DFEFBFF		;d=0x7DFEFBFF
		mov esi,eax
		mov eax,edi
		mul edx
		add edx,edx
		adc eax,edx
		jnc _skip
		add eax,2
_skip:
		inc ecx;
		mov edi,eax
		cmp ecx,i
		jnz _loop
		xor esi,edi
		mov v,esi
	}
	return v;
}

C3DRoleData::C3DRoleData()
{

}

C3DRoleData::~C3DRoleData()
{
	this->DestroyActionInfo();
	this->Destroy3DEffectInfo();
	this->DestroyWeaponCombinInfo();
	this->DestroySoundInfo();
	this->DestroyMonsterInfo();
	this->DestroyActionMapEffectInfo();
	this->DestroyMy3DEffectInfo();
	this->DestroyRolePartInfo();
	this->DestroyTransFormInfo();
	this->DestroyNpcTypeInfo();
	this->DestroySimpleObjInfo();
	this->DestroyEffectInfo();
	this->DestroyMapMagicItemInfo();
	this->DestroyPkTitleInfo();
	this->DestroyFlyObjInfo();
	this->DestroyTerrainWeatherInfo();
	this->DestroyStatusEffectInfo();
	this->DestroyUserHelpInfo();
	this->DestroyTerrainNpcTypeInfo();
	this->DestroyTipsInfo();
	this->DestroyTextAction();
	this->DestroyPetInfo();
	this->DestroyRolePartInfo();
	this->DestroyRolePartLightInfo();
	this->Destroy3DItemInfo();
	this->DestroyMedalInfo();
	this->DestroyNobilityTitleInfo();
	this->DestroyHonorTitleInfo();

	this->DestroyRolePartLightInfo();
	this->Destroy3DItemInfo();
	this->DestroyMedalInfo();
	this->DestroyNobilityTitleInfo();
	this->DestroyHonorTitleInfo();
	this->DestroyLightInfo();
}
void C3DRoleData::Init()
{
	this->CreateActionInfo();
	this->Create3DEffectInfo();
	this->CreateWeaponCombinInfo();
	this->CreateActionMapEffectInfo();
	this->CreateRolePartInfo();
	this->CreateSoundInfo();
	this->CreateMonsterInfo();
	this->CreateMy3DEffectInfo();
	this->LoadCommonIni();
	this->Create3DSimpleObjInfo();
	this->CreateNpcTypeInfo();
	this->CreateEffectInfo();
	this->CreateStatusEffectInfo();
	this->CreateLightLInfo();
	this->CreateRolePartLightInfo();
	this->Create3DItemInfo();
	this->CreateMedalInfo();
	this->CreateNobilityTitleInfo();
	this->CreateHonorTitleInfo();
}
void C3DRoleData::DestroySoundInfo()
{
	m_setSoundInfo.clear();
}
void C3DRoleData::DestroyMonsterInfo()
{
	int nAmount = m_setMonsterInfo.size();
	for(int i = nAmount-1; i >= 0; i --)
	{
		CMonsterInfo* pInfo = m_setMonsterInfo[i];
		SAFE_DELETE(pInfo);
	}
	m_setMonsterInfo.clear();
}
BOOL C3DRoleData::CreateActionInfo()
{
	m_setActionInfo.clear();
	char szDataFile[]="ini/Action.dat";
	FILE* fp = fopen(szDataFile, "rb");
	if (!fp)
	{
		::ErrorOut("Open file %s error", szDataFile);
		return false;
	}
	DWORD dwAmount;
	fread(&dwAmount, sizeof(DWORD), 1, fp);
	typedef struct
	{
		DWORD	dwCheck1;
		DWORD	dwActionIndex;
		DWORD	dwCheck2;
		DWORD	dwTimeInterval;
		DWORD	dwCheck3;
	}ActionFileImage;
	for(int i = 0; i < dwAmount; i++)
	{
		ActionFileImage imageInfo;
		fread(&imageInfo, sizeof(ActionFileImage), 1, fp);
		DWORD dwCheck1 = imageInfo.dwActionIndex * 2 + imageInfo.dwTimeInterval + i;
		DWORD dwCheck2 = i*dwCheck1 + imageInfo.dwActionIndex*imageInfo.dwTimeInterval - i;
		DWORD dwCheck3 = dwCheck1*imageInfo.dwActionIndex + dwCheck2*7 + imageInfo.dwTimeInterval*i;
		BOOL bCheckOk = true;
		if(dwCheck1 != imageInfo.dwCheck1)
			bCheckOk = false;
		if(dwCheck2 != imageInfo.dwCheck2)
			bCheckOk = false;
		if(dwCheck3 != imageInfo.dwCheck3)
			bCheckOk = false;
		if(!bCheckOk)
			MYASSERT(false);
		m_setActionInfo[imageInfo.dwActionIndex]=imageInfo.dwTimeInterval;
	}
	fclose(fp);
	return true;
}
void C3DRoleData::DestroyActionInfo()
{
	m_setActionInfo.clear();
}
DWORD C3DRoleData::GetActionTimeInterval(DWORD dwActionIndex)
{
	map<OBJID, DWORD>::iterator iter = m_setActionInfo.find(dwActionIndex);
	if (iter != m_setActionInfo.end())
	{
		return iter->second;
	}
	else
	{
		DWORD dwMyIndex = dwActionIndex%1000000 + 999*1000000 + dwActionIndex/1000000000*1000000000;
		iter = m_setActionInfo.find(dwMyIndex);
		if (iter != m_setActionInfo.end())
		{
			return iter->second;
		}
		else
		{
			DWORD dwMyIndex = dwActionIndex%1000 + 999*1000 + dwActionIndex/1000000*1000000 + dwActionIndex/1000000000*1000000000;
			iter = m_setActionInfo.find(dwMyIndex);
			if (iter != m_setActionInfo.end())
			{
				return iter->second;
			}
			else
			{
				DWORD dwMyIndex = dwActionIndex%1000 + 999*1000 + 999*1000000 + dwActionIndex/1000000000*1000000000;
				iter = m_setActionInfo.find(dwMyIndex);
				if (iter != m_setActionInfo.end())
				{
					return iter->second;
				}
			}
		}
	}
	return 33;
}
BOOL C3DRoleData::CreateWeaponCombinInfo()
{
	const char szIniFile[]="ini/WeaponCombin.ini";
	FILE* fp =fopen(szIniFile, "r");
	if (!fp)
		return false;
	while (true)
	{
		DWORD idxRWeapon = 0, idxLWeapon = 0;
		int rval = fscanf(fp, "%u.%u\n", &idxRWeapon, &idxLWeapon);
		if (rval == EOF)
			break;
		WeaponCombinInfo* pInfo = new WeaponCombinInfo;
		MYASSERT (pInfo);
		pInfo->idxRWeapon = idxRWeapon;
		pInfo->idxLWeapon = idxLWeapon;
		m_setWeaponCombinInfo.push_back(pInfo);
	}
	fclose(fp);
	return true;
}
void C3DRoleData::DestroyWeaponCombinInfo()
{
	int nAmount = m_setWeaponCombinInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		WeaponCombinInfo* pInfo = m_setWeaponCombinInfo[i];
		SAFE_DELETE(pInfo);
	}
	m_setWeaponCombinInfo.clear();
}
BOOL C3DRoleData::Create3DEffectInfo()
{
	m_setGame3DEffectInfo.clear();
	const char szIniFile[]="ini/Action3DEffect.ini";
	FILE* fp =fopen(szIniFile, "r");
	if (!fp)
		return false;
	while (true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		DWORD idxAction = 0, idxPart = 0, idxVar = 0;
		char szEffect[256] = "";
		if (4 != sscanf(szLine, "%u.%u.%u=%s", &idxAction, &idxPart, &idxVar, szEffect))
		{
			::ErrorMsg("invalid line [%s] found in %s.", szLine, szIniFile);
			continue;
		}
		DWORD id = idxAction * 1000000 + idxPart * 1000 + idxVar;
		m_setGame3DEffectInfo[id]=szEffect;
	}
	fclose(fp);
	return true;
}
void C3DRoleData::Destroy3DEffectInfo()
{
	m_setGame3DEffectInfo.clear();
}
const char* C3DRoleData::GetRolePart3DEffect(DWORD idxAction, DWORD idxPart, DWORD idxVar)
{
	DWORD id = idxAction * 1000000 + idxPart * 1000 + idxVar;
	map<DWORD, string>::iterator iter = m_setGame3DEffectInfo.find(id);
	if (iter != m_setGame3DEffectInfo.end())
		return iter->second.c_str();
	id = _ACTION_UNIVERSAL * 1000000 + idxPart * 1000 + idxVar;
	iter = m_setGame3DEffectInfo.find(id);
	if (iter != m_setGame3DEffectInfo.end())
		return iter->second.c_str();
	id = idxAction * 1000000 + _WEAPONTYPE_UNIVERSAL * 1000 + idxVar;
	iter = m_setGame3DEffectInfo.find(id);
	if (iter != m_setGame3DEffectInfo.end())
		return iter->second.c_str();
	id = idxAction * 1000000 + idxPart * 1000 + _VARIABLE_UNIVERSAL;
	iter = m_setGame3DEffectInfo.find(id);
	if (iter != m_setGame3DEffectInfo.end())
		return iter->second.c_str();
	return NULL;
}
void C3DRoleData::CreateSoundInfo(void)
{
	const char szIniFile[]="ini/ActionSound.ini";
	FILE* fp = fopen(szIniFile, "r");
	IF_NOT (fp)
		return;
	while (true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
		{
			fclose(fp);
			return;
		}
		DWORD dwMount, dwTerrain, idxLook, idxAction, idxWeapon;
		char szSound[256] = "";
		if (6 != sscanf(szLine, "%u.%u.%u.%u.%u=%s", &dwMount, &dwTerrain, &idxLook, &idxWeapon, &idxAction, szSound))
		{
			fclose(fp);
			::ErrorOut("error line:[%s] in %s!", szLine, szIniFile);
			return;
		}
		MYASSERT (strlen(szSound) < 128);
		__int64 id = dwMount*1000000000000 + dwTerrain*1000000000 + idxLook*1000000 + idxWeapon*1000+idxAction;
		m_setSoundInfo[id]=szSound;
	}
}
const char* C3DRoleData::GetActionSound(DWORD dwMount, DWORD dwTerrain, DWORD idxLook, DWORD idxWeapon, DWORD idxAction)
{
	if (idxAction == _ACTION_STANDBY)
		return NULL;

	__int64 id = dwMount*1000000000000 + dwTerrain * 1000000000 + idxLook*1000000 + idxWeapon*1000+idxAction;
	map<__int64, string>::iterator iter = m_setSoundInfo.find(id);
	if (iter != m_setSoundInfo.end())
	{
		return iter->second.c_str();
	}

	id = dwTerrain * 1000000000 + idxLook*1000000 + 999*1000+idxAction;
	iter = m_setSoundInfo.find(id);
	if (iter != m_setSoundInfo.end())
	{
		return iter->second.c_str();
	}

	id = idxLook*1000000 + idxWeapon*1000+idxAction;
	iter = m_setSoundInfo.find(id);
	if (iter != m_setSoundInfo.end())
	{
		return iter->second.c_str();
	}

	id = idxLook*1000000 + 999*1000+idxAction;
	iter = m_setSoundInfo.find(id);
	if (iter != m_setSoundInfo.end())
	{
		return iter->second.c_str();
	}

	return NULL;
}
void C3DRoleData::DestroyTransFormInfo()
{
	m_setTransFormInfo.clear();
}
CTransformInfo* C3DRoleData::GetTransformInfo(int nIndex)
{
	int nAmount = m_setTransFormInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		if(m_setTransFormInfo[i].nIndex == nIndex)
			return &m_setTransFormInfo[i];
	}
	return NULL;
}
BOOL C3DRoleData::CreateMonsterInfo(void)
{
	CONST CHAR INI_FILE[] = "ini/Monster.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorOut("error on open %s.", INI_FILE);
		return false;
	}

	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;

		char szTitle[_MAX_STRING] = "";
		if (1 != sscanf(szLine, "[%s]", szTitle))
			continue;
		szTitle[strlen(szTitle)-1] = '\0';

		CMonsterInfo* pInfo = new CMonsterInfo;
		if (!pInfo)
			break;
		memset(pInfo, 0L, sizeof(CMonsterInfo));
		strcpy(pInfo->szMonster, szTitle);

		BOOL bSucRead = true;
		bSucRead &= fscanf(fp, "SizeAdd=%d\n", &pInfo->nAddSize);
		bSucRead &= fscanf(fp, "ZoomPercent=%d\n", &pInfo->nZoomPercent);
		bSucRead &= fscanf(fp, "MaxLife=%d\n", &pInfo->nMaxLife);
		bSucRead &= fscanf(fp, "Level=%d\n", &pInfo->nLevel);
		bSucRead &= fscanf(fp, "Defy=%d\n", &pInfo->nDefy);
		bSucRead &= fscanf(fp, "Defence=%d\n", &pInfo->nDefence);
		bSucRead &= fscanf(fp, "MDefence=%d\n", &pInfo->nMDefence);
		if (!bSucRead)
		{
			::ErrorOut("error data: %s of %s", szTitle, INI_FILE);
			break;
		}

		m_setMonsterInfo.push_back(pInfo);
	}

	fclose(fp);
	return true;
}
const CMonsterInfo* C3DRoleData::GetMonsterInfo(const char* pszMonster)
{
	if (!pszMonster || strlen(pszMonster)>=16)
		return NULL;
	int nInfoAmount = m_setMonsterInfo.size();
	for (int i=nInfoAmount-1; i>=0; i--)
	{
		CMonsterInfo* pInfo = m_setMonsterInfo[i];
		if (pInfo && 0 == strcmp(pszMonster, pInfo->szMonster))
			return pInfo;
	}
	return NULL;
}
BOOL C3DRoleData::CreateActionMapEffectInfo()
{
	const char szIniFile[] = "ini/ActionMap3DEffect.ini";
	int nAmount = 0;
	MYASSERT(::IniDataGet(szIniFile, "Header", "Amount", nAmount));
	for(int i = 0; i < nAmount; i ++)
	{
		ActionMapEffectInfo* pInfo = new ActionMapEffectInfo;
		MYASSERT (pInfo);
		char szTitle[_MAX_STRING] = "";
		sprintf(szTitle, "Effect%d", i);
		MYASSERT(::IniDataGet(szIniFile, szTitle, "Index", pInfo->idx));
		MYASSERT(::IniStrGet(szIniFile, szTitle, "Effect", pInfo->szEffect));
		MYASSERT(::IniDataGet(szIniFile, szTitle, "ShowTime", pInfo->nShowTime));
		MYASSERT(::IniDataGet(szIniFile, szTitle, "Rotate", pInfo->bRotate));
		m_setMapEffectInfo.push_back(pInfo);
	}
	return true;
}
void C3DRoleData::DestroyActionMapEffectInfo()
{
	int nInfos = m_setMapEffectInfo.size();
	for (int i=nInfos-1; i>=0; i--)
	{
		ActionMapEffectInfo* pInfo = m_setMapEffectInfo[i];
		SAFE_DELETE(pInfo);
	}
	m_setMapEffectInfo.clear();
}
const ActionMapEffectInfo* C3DRoleData::GetActionMapEffect (int nLook, int nAction, int nTerrain) const
{
	int nInfos = m_setMapEffectInfo.size();
	for (int i=nInfos-1; i>=0; i--)
	{
		ActionMapEffectInfo* pInfo = m_setMapEffectInfo[i];
		MYASSERT (pInfo);
		DWORD idx = nLook*1000000+nAction*1000+nTerrain;
		if (pInfo->idx == idx)
			return pInfo;
		const int nWildCard = 999;
		idx = nWildCard*1000000+nAction*1000+nTerrain;
		if (pInfo->idx == idx)
			return pInfo;
		idx = nLook*1000000+nWildCard*1000+nTerrain;
		if (pInfo->idx == idx)
			return pInfo;
		idx = nLook*1000000+nAction*1000+nWildCard;
		if (pInfo->idx == idx)
			return pInfo;
	}
	return NULL;
}
void C3DRoleData::CreateMy3DEffectInfo()
{
	CONST CHAR INI_FILE[] = "ini/3DEffect.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorOut("error on open %s.", INI_FILE);
		return;
	}
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		char szTitle[_MAX_STRING] = "";
		if (1 != sscanf(szLine, "[%s]", szTitle))
			continue;
		szTitle[strlen(szTitle)-1] = '\0';
		CMy3DEffectInfo* pInfo = new CMy3DEffectInfo;
		MYASSERT (pInfo);
		memset(pInfo, 0L, sizeof(CMy3DEffectInfo));
		strcpy(pInfo->szIndex, szTitle);
		BOOL bSuc = true;
		bSuc &= fscanf(fp, "Amount=%d\n", &pInfo->nAmount);
		if (!bSuc)
		{
			::ErrorOut("error part amount data: %s of %s", szTitle, INI_FILE);
			break;
		}
		for (int i=0; i<pInfo->nAmount; i++)
		{
			char szIndex[256] = "";
			sprintf(szIndex, "EffectId%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &pInfo->idEffect[i]);
			sprintf(szIndex, "TextureId%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &pInfo->idTexture[i]);
		}
		bSuc &= fscanf(fp, "Delay=%d\n", &pInfo->nDelay);
		bSuc &= fscanf(fp, "LoopTime=%d\n", &pInfo->nLoopTime);
		bSuc &= fscanf(fp, "FrameInterval=%d\n", &pInfo->nFrameInterval);
		bSuc &= fscanf(fp, "LoopInterval=%d\n", &pInfo->nLoopInterval);
		bSuc &= fscanf(fp, "OffsetX=%d\n", &pInfo->nOffsetX);
		bSuc &= fscanf(fp, "OffsetY=%d\n", &pInfo->nOffsetY);
		if (!bSuc)
		{
			::ErrorOut("error data: %s of %s", szTitle, INI_FILE);
			break;
		}
		m_setMy3DEffectInfo.push_back(pInfo);
	}
	fclose(fp);
}
const CMy3DEffectInfo* C3DRoleData::GetMy3DEffectInfo(const char* pszIndex)
{
	if (!pszIndex)
		return false;
	int nAmount = m_setMy3DEffectInfo.size();
	for (int i=nAmount-1; i>=0; i--)
	{
		CMy3DEffectInfo* pInfo = m_setMy3DEffectInfo[i];
		if (pInfo && 0 == strcmp(pInfo->szIndex, pszIndex))
			return pInfo;
	}
	return NULL;
}
void C3DRoleData::DestroyMy3DEffectInfo()
{
	int nAmount = m_setMy3DEffectInfo.size();
	for (int i=nAmount-1; i>=0; i--)
	{
		CMy3DEffectInfo* pInfo = m_setMy3DEffectInfo[i];
		SAFE_DELETE (pInfo);
	}
	m_setMy3DEffectInfo.clear();
}
void C3DRoleData::DestroyRolePartInfo()
{
	this->DestroyRolePartInfo(m_setArmor);
	this->DestroyRolePartInfo(m_setArmet);
	this->DestroyRolePartInfo(m_setWeapon);
	this->DestroyRolePartInfo(m_setMantle);
	this->DestroyRolePartInfo(m_setMount);
}
void C3DRoleData::CreateRolePartInfo()
{
	this->DestroyRolePartInfo();
	this->CreateRolePartInfo(m_setArmor, "ini/armor.ini");
	this->CreateRolePartInfo(m_setArmet, "ini/armet.ini");
	this->CreateRolePartInfo(m_setWeapon, "ini/weapon.ini");
	this->CreateRolePartInfo(m_setMantle, "ini/Mantle.ini");
	this->CreateRolePartInfo(m_setMount, "ini/mount.ini");
}
void C3DRoleData::CreateRolePartInfo(MAP_ROLEPARTINFO& m_setInfo, const char* pszFilename)
{
	if(!pszFilename)
		return;
	this->DestroyRolePartInfo(m_setInfo);
	FILE* fp = fopen((char*)pszFilename, "r");
	if(!fp)
		return;
	char szLine[1024];
	char szTitle[_MAX_STRING];
	while(true)
	{
		if(EOF == fscanf(fp, "%s\n", szLine))
		{
			fclose(fp);
			return;
		}
		if(1 != sscanf(szLine, "[%s]", szTitle))
			continue;
		szTitle[strlen(szTitle)-1] = '\0';
		OBJID idMesh=0, idTexture=0;
		fscanf(fp, "Mesh=%u\n", &idMesh);
		fscanf(fp, "Texture=%u\n", &idTexture);
		static RolePartInfo infoRolePart;
		infoRolePart.idMesh = idMesh;
		infoRolePart.idTexture = idTexture;
		OBJID id = RolePartInfoStr2ID(szTitle);
		m_setInfo[id] = infoRolePart;
	}
	return;
}
void C3DRoleData::DestroyRolePartInfo(MAP_ROLEPARTINFO& m_setInfo)
{
	m_setInfo.clear();
}
RolePartInfo* C3DRoleData::GetRoleRartInfo(MAP_ROLEPARTINFO& m_setInfo, const char* pszTitle)
{
	if(!pszTitle)
		return NULL;
	OBJID id = RolePartInfoStr2ID(pszTitle);
	map<OBJID, RolePartInfo>::iterator iter = m_setInfo.find(id);
	if (iter != m_setInfo.end())
	{
		return &iter->second;
	}
	return NULL;
}
RolePartInfo* C3DRoleData::GetRoleRartInfo(int nRolePartIndex, const char* pszTitle)
{
	switch(nRolePartIndex)
	{
	case ROLEPARTINFO_WEAPON:
		return this->GetRoleRartInfo(m_setWeapon, pszTitle);
	case ROLEPARTINFO_ARMET:
		return this->GetRoleRartInfo(m_setArmet, pszTitle);
	case ROLEPARTINFO_AEMOR:
		return this->GetRoleRartInfo(m_setArmor, pszTitle);
	case ROLEPARTINFO_MANTLE:
		return this->GetRoleRartInfo(m_setMantle, pszTitle);
	case ROLEPARTINFO_MOUNT:
		return  this->GetRoleRartInfo(m_setMount, pszTitle);
	default:
		return NULL;
	}
}
void C3DRoleData::LoadCommonIni()
{
	const char szIniFile[]="ini/Common.ini";
	char szTitle[64];
	char szSubtitle[64];
	strcpy(szTitle, "Playerface");
	strcpy(szSubtitle, "MaleFaceAmount");
	MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, m_nMaleFaceAmount));
	strcpy(szSubtitle, "FemaleFaceAmount");
	MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, m_nFemaleFaceAmount));
	strcpy(szTitle, "EmblemAmount");
	strcpy(szSubtitle, "EmblemAmount");
	MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, m_nEmblemAmount));
	strcpy(szTitle, "Statuary");
	strcpy(szSubtitle, "LeaderScale");
	MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, m_nLeaderScale));
	strcpy(szSubtitle, "LeaderMaxLife");
	MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, m_nLeaderMaxLife));
	strcpy(szSubtitle, "AssistantScale");
	MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, m_nAssistantScale));
	strcpy(szSubtitle, "AssistantMaxLife");
	MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, m_nAssistantMaxLife));
	strcpy(szSubtitle, "SubLeaderScale");
	MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, m_nSubLeaderScale));
	strcpy(szSubtitle, "SubLeaderMaxLife");
	MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, m_nSubLeaderMaxLife));
}
void C3DRoleData::Create3DSimpleObjInfo()
{
	CONST CHAR INI_FILE[] = "ini/3DSimpleObj.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorOut("error on open %s.", INI_FILE);
		return;
	}
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		char szTitle[_MAX_STRING] = "";
		if (1 != sscanf(szLine, "[%s]", szTitle))
			continue;
		szTitle[strlen(szTitle)-1] = '\0';
		C3DSimpleObjInfo* pInfo = new C3DSimpleObjInfo;
		MYASSERT(pInfo);
		memset(pInfo, 0L, sizeof(C3DSimpleObjInfo));
		pInfo->idType = atoi(szTitle+strlen("ObjIDType"));
		BOOL bSuc = true;
		bSuc &= fscanf(fp, "PartAmount=%d\n", &(pInfo->nParts));
		if (!bSuc || pInfo->nParts > _MAXPART_SIMPLEOBJ)
		{
			::ErrorOut("error part amount data: %s of %s, must <= %d", szTitle, INI_FILE, _MAXPART_SIMPLEOBJ);
			break;
		}
		for (int i=0; i<pInfo->nParts; i++)
		{
			char szIndex[256] = "";
			sprintf(szIndex, "Part%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &(pInfo->idMesh[i]));
			sprintf(szIndex, "Texture%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &(pInfo->idTexture[i]));
			if (!bSuc)
			{
				::ErrorOut("error data: %s of %s, must <= %d", szTitle, INI_FILE);
				break;
			}
		}
		m_vct3DSimpleObjInfo.push_back(pInfo);
	}
	fclose(fp);
}
C3DSimpleObjInfo* C3DRoleData::Get3DSimpleObjInfo(OBJID idType)
{
	int nInfos = m_vct3DSimpleObjInfo.size();
	for (int i=0; i<nInfos; i++)
	{
		C3DSimpleObjInfo* pInfo = m_vct3DSimpleObjInfo[i];
		if(pInfo && idType == pInfo->idType)
			return pInfo;
	}
	::ErrorMsg("3DSimpleObj [%u] not found!", idType);
	return m_vct3DSimpleObjInfo[0];
}
void C3DRoleData::DestroySimpleObjInfo()
{
	int nInfos = m_vct3DSimpleObjInfo.size();
	for (int i=0; i<nInfos; i++)
	{
		SAFE_DELETE(m_vct3DSimpleObjInfo[i]);
	}
	m_vct3DSimpleObjInfo.clear();
}
void	C3DRoleData::DestroyTerrainNpcTypeInfo()
{
	int nAmount = m_setTerrainNpcTypeInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		TerrainNpcTypeInfo* pInfo = m_setTerrainNpcTypeInfo[i];
		if(pInfo)
		{
			pInfo->setStr.clear();
			SAFE_DELETE(pInfo);
		}
	}
	m_setTerrainNpcTypeInfo.clear();
}
BOOL C3DRoleData::CreateNpcTypeInfo()
{
	CONST CHAR INI_FILE[] = "ini/Npc.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorOut("error on open %s.", INI_FILE);
		return false;
	}
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		char szTitle[_MAX_STRING] = "";
		if (1 != sscanf(szLine, "[%s]", szTitle))
			continue;
		szTitle[strlen(szTitle)-1] = '\0';
		NpcTypeInfo* pInfo = new NpcTypeInfo;
		MYASSERT(pInfo);
		pInfo->nType = atoi(szTitle+strlen("NpcType"));
		BOOL bSuc = true;
		bSuc &= fscanf(fp, "Name=%s\n", pInfo->szNpcName);
		bSuc &= fscanf(fp, "SimpleObjID=%u\n", &pInfo->idSimpleObj);
		bSuc &= fscanf(fp, "StandByMotion=%u\n", &pInfo->idMotionStandBy);
		bSuc &= fscanf(fp, "BlazeMotion=%u\n", &pInfo->idMotionBlaze);
		bSuc &= fscanf(fp, "BlazeMotion1=%u\n", &pInfo->idMotionBlaze1);
		bSuc &= fscanf(fp, "BlazeMotion2=%u\n", &pInfo->idMotionBlaze2);
		bSuc &= fscanf(fp, "RestMotion=%u\n", &pInfo->idMotionRest);
		bSuc &= fscanf(fp, "Effect=%s\n", pInfo->szEffectIndex);
		if (!bSuc)
		{
			::ErrorOut("error data: %s of %s", szTitle, INI_FILE);
			break;
		}
		m_setNpcType.push_back(pInfo);
	}
	fclose(fp);
	return true;
}
void C3DRoleData::DestroyNpcTypeInfo()
{
	int nAmount = m_setNpcType.size();
	for(int i = 0; i < nAmount; i ++)
		SAFE_DELETE(m_setNpcType[i]);
	m_setNpcType.clear();
}
NpcTypeInfo* C3DRoleData::GetNpcTypeInfo(OBJID idType)
{
	int nAmount = m_setNpcType.size();
	for(int i = 0; i < nAmount; i ++)
	{
		NpcTypeInfo* pInfo = m_setNpcType[i];
		if(pInfo && pInfo->nType == idType)
			return pInfo;
	}
	return m_setNpcType[0];
}
void	C3DRoleData::DestroyPkTitleInfo()
{
	int nAmount = m_setPkTitle.size();
	for(int i = 0; i < nAmount; i ++)
		SAFE_DELETE(m_setPkTitle[i]);
	m_setPkTitle.clear();
}
void C3DRoleData::DestroyEffectInfo()
{
	int nAmount = m_setEffectInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		SAFE_DELETE(m_setEffectInfo[i]);
	}
	m_setEffectInfo.clear();
}
EffectInfo* C3DRoleData::GetEffectInfo(char* pszIndex)
{
	if(!pszIndex)
		return NULL;
	int nAmount = m_setEffectInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		EffectInfo* pInfo = m_setEffectInfo[i];
		if(pInfo && strcmp(pInfo->szTitle, pszIndex) == 0)
		{
			return pInfo;
		}
	}
	return NULL;
}
void C3DRoleData::CreateEffectInfo()
{
	CONST CHAR INI_FILE[] = "ini/Effect.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorOut("error on open %s.", INI_FILE);
		return;
	}
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		char szTitle[_MAX_STRING] = "";
		if (1 != sscanf(szLine, "[%s]", szTitle))
			continue;
		szTitle[strlen(szTitle)-1] = '\0';
		EffectInfo* pInfo = new EffectInfo;
		MYASSERT (pInfo);
		memset(pInfo, 0L, sizeof(EffectInfo));
		strcpy(pInfo->szTitle, szTitle);
		BOOL bSuc = true;
		bSuc &= fscanf(fp, "AniTitle=%s\n", pInfo->szAniTitle);
		bSuc &= fscanf(fp, "LoopTime=%d\n", &pInfo->dwLoopTime);
		bSuc &= fscanf(fp, "FrameInterval=%d\n", &pInfo->dwFrameInterval);
		bSuc &= fscanf(fp, "ShowWay=%d\n", &pInfo->dwShowWay);
		bSuc &= fscanf(fp, "LoopInterval=%d\n", &pInfo->dwLoopInterval);
		bSuc &= fscanf(fp, "OffsetX=%d\n", &pInfo->nOffsetX);
		bSuc &= fscanf(fp, "OffsetY=%d\n", &pInfo->nOffsetY);
		bSuc &= fscanf(fp, "Exigence=%d\n", &pInfo->nExigence);
		bSuc &= fscanf(fp, "Delay=%d\n", &pInfo->dwDelay);
		if (!bSuc)
		{
			::ErrorOut("error data: %s of %s", szTitle, INI_FILE);
			break;
		}
		m_setEffectInfo.push_back(pInfo);
	}
	fclose(fp);
}
void C3DRoleData::DestroyMapMagicItemInfo()
{
	int nAmount = m_setMapMagicItem.size();
	for(int i = 0; i < nAmount; i ++)
	{
		MapMagicItemInfo* pInfo = m_setMapMagicItem[i];
		SAFE_DELETE(pInfo);
	}
	m_setMapMagicItem.clear();
}
MapMagicItemInfo*	C3DRoleData::GetMapMagicItemInfo(int nType)
{
	int nAmount = m_setMapMagicItem.size();
	for(int i = 0; i < nAmount; i ++)
	{
		MapMagicItemInfo* pInfo = m_setMapMagicItem[i];
		if(pInfo && pInfo->idType == nType)
			return pInfo;
	}
	return NULL;
}
FlyingObjInfo*	C3DRoleData::GetFlyingObjInfo(OBJID idItem)
{
	int nAmount = m_setFlyObjInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		FlyingObjInfo* pInfo = m_setFlyObjInfo[i];
		if(pInfo && pInfo->idType == idItem)
		{
			return pInfo;
		}
	}
	if(nAmount > 0)
		return m_setFlyObjInfo[0];
	return NULL;
}
void	C3DRoleData::DestroyFlyObjInfo()
{
	int nAmount = m_setFlyObjInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		SAFE_DELETE(m_setFlyObjInfo[i]);
	}
	m_setFlyObjInfo.clear();
}
void	C3DRoleData::DestroyTerrainWeatherInfo()
{
	int nAmount = m_setTerrainWeatherInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		if(m_setTerrainWeatherInfo[i])
		{
			SAFE_DELETE(m_setTerrainWeatherInfo[i]);
		}
		m_setTerrainWeatherInfo.clear();
	}
}
StatusEffectInfo*	C3DRoleData::GetStatusEffectInfoByIndex(int nIndex)
{
	int nAmount = m_setStatusEffectInfo.size();
	if(nIndex>0 && nIndex<nAmount)
		return m_setStatusEffectInfo[nIndex];
	return NULL;
}
DWORD C3DRoleData::GetStatusEffectInfoAmount()
{
	return m_setStatusEffectInfo.size();
}
BOOL C3DRoleData::CreateStatusEffectInfo()
{
	char szIni[]="ini/statuseffect.ini";
	StatusEffectInfo info;
	FILE* fp = fopen(szIni, "r");
	MYASSERT(fp);
	while(true)
	{
		int nReturn = fscanf(fp, "%x %s %s\n", &info.dwStatus, info.sz3DEffect, info.sz2DEffect);
		if(EOF == nReturn)
			break;
		if(3 == nReturn)
		{
			StatusEffectInfo* pInfo = new StatusEffectInfo;
			if(pInfo)
			{
				memcpy(pInfo, &info, sizeof(StatusEffectInfo));
				m_setStatusEffectInfo.push_back(pInfo);
			}
		}
	}
	return true;
}
void C3DRoleData::DestroyStatusEffectInfo()
{
	int nAmount = m_setStatusEffectInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		if(m_setStatusEffectInfo[i])
			SAFE_DELETE(m_setStatusEffectInfo[i]);
	}
	m_setStatusEffectInfo.clear();
}
void	C3DRoleData::DestroyTipsInfo()
{
	int nAmount = m_setTipsInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		TipsInfo* pInfo = m_setTipsInfo[i];
		if(pInfo)
		{
			pInfo->m_setStr.clear();
			SAFE_DELETE(pInfo);
		}
	}
	m_setTipsInfo.clear();
}
void	C3DRoleData::DestroyUserHelpInfo()
{
	int nAmount = m_setUserHelpInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		UserHelpInfo* pInfo = m_setUserHelpInfo[i];
		if(pInfo)
		{
			pInfo->m_setStr.clear();
			SAFE_DELETE(pInfo);
		}
	}
	m_setUserHelpInfo.clear();
}
TerrainNpcTypeInfo*			C3DRoleData::GetTerrainNpcInfo(OBJID idType)
{
	int nAmount = m_setTerrainNpcTypeInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		TerrainNpcTypeInfo* pInfo = m_setTerrainNpcTypeInfo[i];
		if(pInfo && pInfo->nType == idType)
		{
			return pInfo;
		}
	}
	if(nAmount > 0)
		return m_setTerrainNpcTypeInfo[0];
	return NULL;
}
int							C3DRoleData::GetTipsAmount()
{
	return m_setTipsInfo.size();
}
void	C3DRoleData::DestroyTextAction()
{
	int nAmount = m_setTextAction.size();
	for(int i = 0; i < nAmount; i ++)
	{
		SAFE_DELETE(m_setTextAction[i]);
	}
	m_setTextAction.clear();
}
int	C3DRoleData::GetTextActionAmount()
{
	return m_setTextAction.size();	
}
void	C3DRoleData::DestroyPetInfo()
{
	int nAmount = m_setPetInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		PetInfo* pInfo = m_setPetInfo[i];
		if(pInfo)
			pInfo->setLocateTargetMethod.clear();
		SHINKOU_SAFE_DELETE_BARE(pInfo);
	}
	m_setPetInfo.clear();
}
PetInfo*	C3DRoleData::GetPetInfo(int nIndex)
{
	int nAmount = m_setPetInfo.size();
	if(nIndex < 0 && nIndex >= nAmount)
		return NULL;
	return m_setPetInfo[nIndex];
}
LightInfo*	C3DRoleData::GetLightInfoByIndex(int nIndex)
{
	if(nIndex == 0)
		return NULL;
	nIndex --;
	int nAmount = m_setLightInfo.size();
	if(nIndex < 0 && nIndex >= nAmount)
		return NULL;
	return m_setLightInfo[nIndex];
}
DWORD		C3DRoleData::GetRolePartLightInfo(OBJID idType)
{
	map<OBJID, DWORD>::iterator iter = m_setRolePartLightInfo.find(idType);
	if(iter != m_setRolePartLightInfo.end())
		return iter->second;
	return 0;
}
BOOL	C3DRoleData::CreateLightLInfo()
{
	this->DestroyLightInfo();
	const char szFile[]="ini/Light.ini";
	FILE* fp = fopen(szFile, "r");
	if(!fp)
		return false;

	while(true)
	{
		char szLine[1024] = "";
		if(EOF == fscanf(fp, "%s\n", szLine))
		{
			fclose(fp);
			return true;
		}
		char szTitle[MAX_PATH] = "";
		if (1 != sscanf(szLine, "[%s", szTitle))
			continue;
		char* p =strchr(szTitle, ']');
		if (p)
			*p = '\0';
		else
		{
			fclose(fp);

			::ErrorOut("Error Title line %s in %s", szLine, szFile);
			return false;
		}
		LightInfo* pInfo = new LightInfo;
		MYASSERT(pInfo);
		pInfo->m_setLightPartInfo.clear();
		int nLightAmount = 0;
		MYASSERT(1 == fscanf(fp, "LightAmount=%d\n", &nLightAmount));
		for(int i = 0; i < nLightAmount; i ++)
		{
			LightInfoPart* pPart = new LightInfoPart;
			MYASSERT(pPart);
			int nIndex;
			int nData[4];
			MYASSERT(6 == fscanf(fp, "Light%d=%u %d %d %d %d\n", &nIndex, &pPart->dwTimeCost,
						&nData[0], &nData[1],
						&nData[2], &nData[3]));
			MYASSERT(nIndex == i);
			pPart->ucAlphaRate = nData[0];
			pPart->ucRedRate = nData[1];
			pPart->ucGreenRate = nData[2];
			pPart->ucBlueRate =  nData[3];
			pInfo->m_setLightPartInfo.push_back(pPart);
		}
		m_setLightInfo.push_back(pInfo);
	}
	fclose(fp);
	return true;
}
void	C3DRoleData::DestroyLightInfo()
{
	int nAmount =  m_setLightInfo.size();
	for(int i  = nAmount-1; i >= 0; i --)
	{
		LightInfo* pInfo = m_setLightInfo[i];
		if(pInfo)
		{
			int nPartAmount = pInfo->m_setLightPartInfo.size();
			for(int j = 0; j < nPartAmount; j ++)
			{
				SAFE_DELETE(pInfo->m_setLightPartInfo[j]);
			}
			pInfo->m_setLightPartInfo.clear();
		}
		SHINKOU_SAFE_DELETE_BARE(pInfo);
	}
	m_setLightInfo.clear();
}
BOOL	C3DRoleData::CreateRolePartLightInfo()
{
	m_setRolePartLightInfo.clear();
	const char szFile[]="ini/RolePartLight.ini";
	FILE* fp = fopen(szFile, "r");
	if(!fp)
		return false;
	OBJID idItemType;
	DWORD dwLight;
	while(true)
	{
		int rval = 	fscanf(fp, "%u=%u\n", &idItemType, &dwLight);
		if(rval == EOF)
			return false;
		if(rval == 2)
			m_setRolePartLightInfo[idItemType]=dwLight;
	}
	fclose(fp);
	return true;
}
void	C3DRoleData::DestroyRolePartLightInfo()
{
	m_setRolePartLightInfo.clear();
}
BOOL	C3DRoleData::Create3DItemInfo()
{
	this->Destroy3DItemInfo();
	const char szFile[] = "ini/3DItem.ini";
	FILE* fp = fopen(szFile, "r");
	if(!fp)
		return false;
	OBJID idItemType, idMesh, idTexture;
	unsigned short usPercentBox;
	unsigned short usPercentMap;
	while(true)
	{
		DWORD dwPercentBox, dwPercentMap;
		int rval = 	fscanf(fp, "%u %u %u %u %u\n", &idItemType, &idMesh, &idTexture, &dwPercentBox, &dwPercentMap);
		usPercentBox = dwPercentBox;
		usPercentMap = dwPercentMap;
		if(rval == EOF)
			break;
		if(rval == 5)
		{
			m_set3DItemInfo[idItemType].idMesh = idMesh;
			m_set3DItemInfo[idItemType].idTexture = idTexture;
			m_set3DItemInfo[idItemType].usPercentItemBox = usPercentBox;
			m_set3DItemInfo[idItemType].usPercentItemMap = usPercentMap;
		}
	}

	fclose(fp);
	return true;
}
void	C3DRoleData::Destroy3DItemInfo()
{
	m_set3DItemInfo.clear();
}
BOOL	C3DRoleData::Get3DItem(OBJID idItemType, OBJID& idMesh, OBJID& idTexture,
							   unsigned short& usBoxSize, unsigned short& usMapSize)
{
	map<OBJID, C3DItemInfo>::iterator iter = m_set3DItemInfo.find(idItemType);
	if(iter != m_set3DItemInfo.end())
	{
		idMesh = iter->second.idMesh;
		idTexture = iter->second.idTexture;
		usBoxSize = iter->second.usPercentItemBox;
		usMapSize = iter->second.usPercentItemMap;
		return true;
	}
	return false;
}
BOOL	C3DRoleData::CreateHonorTitleInfo()
{
	this->DestroyHonorTitleInfo();
	const char szIniFile[]="ini/Common.ini";
	char szTitle[64];
	char szSubtitle[64];

	strcpy(szTitle, "HonorTitle");
	strcpy(szSubtitle, "Amount");
	int nAmount = 0;
	::IniDataGet(szIniFile, szTitle, szSubtitle, nAmount, true);
	for(int i = 0; i < nAmount; i ++)
	{
		char szStr[64];
		sprintf(szSubtitle, "Title%d", i);
		::IniStrGet(szIniFile, szTitle, szSubtitle, szStr, true);
		m_setHonorTitle.push_back(szStr);
	}

	return true;
}
void	C3DRoleData::DestroyHonorTitleInfo()
{
	m_setHonorTitle.clear();
}
BOOL	C3DRoleData::CreateNobilityTitleInfo()
{
	this->DestroyNobilityTitleInfo();
	const char szIniFile[]="ini/Common.ini";
	char szTitle[64];
	char szSubtitle[64];

	strcpy(szTitle, "NobilityTitle");
	strcpy(szSubtitle, "Amount");
	int nAmount = 0;
	::IniDataGet(szIniFile, szTitle, szSubtitle, nAmount, true);
	for(int i = 0; i < nAmount; i ++)
	{
		char szStr[64];
		sprintf(szSubtitle, "Title%d", i);
		::IniStrGet(szIniFile, szTitle, szSubtitle, szStr, true);
		m_setNobilityTitle.push_back(szStr);
	}

	return true;
}
void	C3DRoleData::DestroyNobilityTitleInfo()
{
	m_setNobilityTitle.clear();
}
const char*	 C3DRoleData::GetHonorTitle(int nIndex)
{
	int nAmount = m_setHonorTitle.size();
	if(nIndex < 0 || nIndex >= nAmount)
		return NULL;
	return m_setHonorTitle[nIndex].c_str();
}
const char*	 C3DRoleData::GetNobilityTitle(int nIndex)
{
	int nAmount = m_setNobilityTitle.size();
	if(nIndex < 0 || nIndex >= nAmount)
		return NULL;
	return m_setNobilityTitle[nIndex].c_str();
}
BOOL	C3DRoleData::CreateMedalInfo()
{
	this->DestroyMedalInfo();
	const char szIniFile[]="ini/Common.ini";
	char szTitle[64];
	char szSubtitle[64];

	strcpy(szTitle, "MedalTitle");
	strcpy(szSubtitle, "Amount");
	int nAmount = 0;
	::IniDataGet(szIniFile, szTitle, szSubtitle, nAmount, true);
	for(int i = 0; i < nAmount; i ++)
	{
		char szStr[64];
		sprintf(szSubtitle, "Title%d", i);
		::IniStrGet(szIniFile, szTitle, szSubtitle, szStr, true);
		m_setMedal.push_back(szStr);
	}

	return true;

}
void	C3DRoleData::DestroyMedalInfo()
{
	m_setMedal.clear();
}
const char*	C3DRoleData::GetMedal(int nIndex)
{
	int nAmount = m_setMedal.size();
	if(nIndex < 0 || nIndex >= nAmount)
		return NULL;
	return m_setMedal[nIndex].c_str();
}
