#if !defined(AFX_3DBODY_H__E9D089A1_2D56_4A28_AF07_3BB4FCD5C818__INCLUDED_)
#define AFX_3DBODY_H__E9D089A1_2D56_4A28_AF07_3BB4FCD5C818__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif


#include <map>
#include <deque>
#include <vector>
#include "GameDataSet.h"
using namespace std;
typedef map<OBJID, DWORD>MAP_DATA;
typedef struct
{
	DWORD			dwTimeCost;
	unsigned char	ucAlphaRate;
	unsigned char	ucRedRate;
	unsigned char	ucGreenRate;
	unsigned char	ucBlueRate;
}LightInfoPart;
typedef struct
{
	vector<LightInfoPart*> m_setLightPartInfo;
}LightInfo;

typedef struct 
{
	vector<int> setLocateTargetMethod;
	int			nEnvMethod;
	int			nScale;
	int			nAttackRange;
	int			nAddSize;
	DWORD		dwAttackInterval;
}PetInfo;

typedef struct 
{
	string strAction;
	string strText;
}TextActionInfo;

typedef struct 
{
	vector<string>m_setStr;
}TipsInfo;

typedef struct 
{
	int		nProfession;
	int		nMinLevel;
	int		nMaxLevel;	
	int		nSex;
	int		nMapId;
	vector<string>m_setStr;
}UserHelpInfo;

typedef struct
{
	int	nTerrain;
	int	nType;
	int nWindDir;
	int nLevel;
	DWORD dwColor;
}TerrainWeatherInfo;

typedef struct
{
	OBJID idType;
	OBJID idSimpleObj;
	char  szFlyEffect[64];
	char  szFlySound[64];
	char  szHitSound[64];
	char  szTargetEffect[64];
}FlyingObjInfo;

typedef struct
{
	OBJID	idType;
	char	szStart[64];
	char	szLast[64];
	char	szEnd[64];
}MapMagicItemInfo;

typedef struct
{
	int nMaxPkValue;
	int nMinPkValue;
	char szTitle[_MAX_NAMESIZE];
}PkTitleInfo;

typedef struct 
{
	char	szTitle[64];
	char	szAniTitle[64];
	DWORD	dwLoopTime; 
	DWORD	dwFrameInterval;
	DWORD	dwShowWay;
	DWORD	dwLoopInterval;
	DWORD	dwDelay;
	int		nOffsetX;
	int		nOffsetY;
	int		nExigence;
}EffectInfo;

typedef struct 
{
	int				nType;
	char			szNpcName[_MAX_NAMESIZE];
	vector<string>	setStr;	
}TerrainNpcTypeInfo;

typedef struct
{
	int		nType;
	char	szNpcName[_MAX_NAMESIZE];
	char	szEffectIndex[64];
	OBJID	idSimpleObj;
	OBJID	idMotionStandBy;
	OBJID	idMotionBlaze;
	OBJID	idMotionBlaze1;
	OBJID	idMotionBlaze2;
	OBJID	idMotionRest;
}NpcTypeInfo;

typedef struct
{
	int		nType;
	char	szNpcName[_MAX_NAMESIZE];
	char*	pszScene[8];
}Npc2DTypeInfo;

typedef struct
{
	OBJID idMesh;
	OBJID idTexture;
}RolePartInfo;
enum
{
	ROLEPARTINFO_WEAPON	= 0,
	ROLEPARTINFO_ARMET	= 1,
	ROLEPARTINFO_AEMOR	= 2,
	ROLEPARTINFO_MANTLE	= 3,
	ROLEPARTINFO_MOUNT	= 4,
};
typedef map<OBJID, RolePartInfo>MAP_ROLEPARTINFO;

typedef struct
{
	int		nActionIndex;
	DWORD	dwTimeInterval;
}ActionInfo;
typedef deque<ActionInfo*>DEQUE_ACTION;

typedef struct
{
	int		idx;
	int		nShowTime;
	BOOL	bRotate;
	char	szEffect[32];
}ActionMapEffectInfo;
typedef deque<ActionMapEffectInfo*> DEQUE_ACTIONMAPEFFECT;


typedef struct
{
	DWORD idxRWeapon;
	DWORD idxLWeapon;
}WeaponCombinInfo;
typedef deque<WeaponCombinInfo*>DEQUE_WEAPONCOMBIN;

typedef map<DWORD, string>MAP_GAME3DEFFECTINFO;
typedef map<__int64, string>MAP_GAMESOUNDINFO;

typedef struct
{
	char szIndex[32];
	int nAmount;
	OBJID idEffect[8];
	OBJID idTexture[8];
	int nDelay, nLoopTime, nFrameInterval, nLoopInterval;
	int nOffsetX, nOffsetY;
}CMy3DEffectInfo;
typedef deque<CMy3DEffectInfo*> DEQUE_MY3DEFFECTINFO;

typedef struct
{
	char szMonster[16];
	int nAddSize, nZoomPercent, nMaxLife, nLevel;
	int nDefy, nDefence, nMDefence;
}CMonsterInfo;
typedef deque<CMonsterInfo*>DEQUE_MONSTERINFO;

typedef struct
{
	int		nIndex;
	int		nLook;
	int		nAddSize;
	BOOL	bCanJump;
	int		nScale;
}CTransformInfo;
typedef vector<CTransformInfo>VECTOR_TRANSFORMINFO;

CONST int _MAXPART_SIMPLEOBJ = 4;
typedef struct
{
	OBJID	idType;
	int		nParts;
	OBJID	idMesh[_MAXPART_SIMPLEOBJ];
	OBJID	idTexture[_MAXPART_SIMPLEOBJ];
}C3DSimpleObjInfo;

typedef struct 
{
	OBJID idMesh;
	OBJID idTexture;
	unsigned short usPercentItemBox;
	unsigned short usPercentItemMap;
}C3DItemInfo;

typedef struct 
{
	DWORD	dwStatus;
	char	sz3DEffect[64];
	char	sz2DEffect[64];
}StatusEffectInfo;

class C3DRoleData
{
public:
	C3DRoleData();
	virtual ~C3DRoleData();

public:
	void	Init(void);

	DWORD GetActionTimeInterval(DWORD dwActionIndex);
	const ActionMapEffectInfo* GetActionMapEffect (int nLook, int nAction, int nTerrain) const;
	const char* GetRolePart3DEffect(DWORD idxAction, DWORD idxPart, DWORD idxVar);
	const char* GetActionSound (DWORD dwMount, DWORD dwTerrain, DWORD idxLook, DWORD idxWeapon, DWORD idxAction);
	const CMonsterInfo* GetMonsterInfo(const char* pszMonster);
	int GetLeaderMaxLife()		{return m_nLeaderMaxLife;}
	int GetAssistantMaxLife()	{return m_nAssistantMaxLife;}
	int GetSubLeaderMaxLife()	{return m_nSubLeaderMaxLife;}
	int GetLeaderScale()		{return m_nLeaderScale;}
	int GetAssistantScale()	{return m_nAssistantScale;}
	int GetSubLeaderScale()	{return m_nSubLeaderScale;}
	CTransformInfo*	GetTransformInfo(int nIndex);
	const CMy3DEffectInfo* GetMy3DEffectInfo(const char* pszIndex);
	C3DSimpleObjInfo*	Get3DSimpleObjInfo(OBJID idType);
	void				DestroySimpleObjInfo();
	NpcTypeInfo*		GetNpcTypeInfo(OBJID idType);
	EffectInfo* GetEffectInfo(char* pszIndex);
	void		CreateEffectInfo();
	MapMagicItemInfo*			GetMapMagicItemInfo(int nType);
	FlyingObjInfo*				GetFlyingObjInfo(OBJID idItem);
	StatusEffectInfo*			GetStatusEffectInfoByIndex(int nIndex);
	DWORD						GetStatusEffectInfoAmount();
	TerrainNpcTypeInfo*			GetTerrainNpcInfo(OBJID idType);
	int							GetTipsAmount();
	int							GetTextActionAmount();
	PetInfo*					GetPetInfo(int nIndex);
	LightInfo*					GetLightInfoByIndex(int nIndex);
	DWORD						GetRolePartLightInfo(OBJID idType);
	BOOL						Get3DItem(OBJID idItemType, OBJID& idMesh, OBJID& idTexture,
											unsigned short& usBoxSize, unsigned short& usMapSize);
	const char*					GetHonorTitle(int nIndex);
	const char*					GetNobilityTitle(int nIndex);
	const char*					GetMedal(int nIndex);
	RolePartInfo*				GetRoleRartInfo(int nRolePartIndex, const char* pszTitle);
	int							GetMaleFaceAmount()		{return m_nMaleFaceAmount;}
	int							GetFemaleFaceAmount()	{return m_nFemaleFaceAmount;}
	int							GetEmblemAmount()		{return m_nEmblemAmount;}
private:
	MAP_DATA					m_setActionInfo;
	DEQUE_ACTIONMAPEFFECT		m_setMapEffectInfo;
	DEQUE_WEAPONCOMBIN			m_setWeaponCombinInfo;
	MAP_GAME3DEFFECTINFO		m_setGame3DEffectInfo;
	MAP_GAMESOUNDINFO			m_setSoundInfo;
	DEQUE_MONSTERINFO			m_setMonsterInfo;
	VECTOR_TRANSFORMINFO		m_setTransFormInfo;
	DEQUE_MY3DEFFECTINFO		m_setMy3DEffectInfo;
	MAP_ROLEPARTINFO			m_setArmor;
	MAP_ROLEPARTINFO			m_setArmet;
	MAP_ROLEPARTINFO			m_setWeapon;
	MAP_ROLEPARTINFO			m_setMantle;
	MAP_ROLEPARTINFO			m_setMount;
	int							m_nMaleFaceAmount;
	int							m_nFemaleFaceAmount;
	int							m_nEmblemAmount;
	vector<TextActionInfo*>		m_setTextAction;
	vector<TipsInfo*>			m_setTipsInfo;
	vector<TerrainNpcTypeInfo*> m_setTerrainNpcTypeInfo;
	vector<C3DSimpleObjInfo*>	m_vct3DSimpleObjInfo;
	vector<NpcTypeInfo*>		m_setNpcType;
	vector<Npc2DTypeInfo*>		m_set2DNpcType;
	vector<PkTitleInfo*>		m_setPkTitle;
	vector<EffectInfo*>			m_setEffectInfo;
	vector<MapMagicItemInfo*>	m_setMapMagicItem;
	vector<FlyingObjInfo*>		m_setFlyObjInfo;
	vector<TerrainWeatherInfo*> m_setTerrainWeatherInfo;
	vector<StatusEffectInfo*>	m_setStatusEffectInfo;
	vector<UserHelpInfo*>		m_setUserHelpInfo;
	vector<PetInfo*>			m_setPetInfo;
	vector<LightInfo*>			m_setLightInfo;
	vector<string>				m_setHonorTitle;
	vector<string>				m_setNobilityTitle;
	vector<string>				m_setMedal;
	MAP_DATA					m_setRolePartLightInfo;
	map<OBJID, C3DItemInfo>		m_set3DItemInfo;
	int							m_nLeaderScale;
	int							m_nAssistantScale;
	int							m_nSubLeaderScale;
	int							m_nLeaderMaxLife;
	int							m_nAssistantMaxLife;
	int							m_nSubLeaderMaxLife;
private:
	BOOL	CreateActionInfo();
	void	DestroyActionInfo();
	BOOL	CreateActionMapEffectInfo();
	void	DestroyActionMapEffectInfo();
	BOOL	CreateWeaponCombinInfo();
	void	DestroyWeaponCombinInfo();
	BOOL	Create3DEffectInfo();
	void	Destroy3DEffectInfo();
	void	CreateSoundInfo();
	void	DestroySoundInfo();
	BOOL	CreateMonsterInfo();
	void	DestroyMonsterInfo();
	void	DestroyTransFormInfo();
	void	CreateMy3DEffectInfo();
	void	DestroyMy3DEffectInfo();
	void	CreateRolePartInfo();
	void	CreateRolePartInfo(MAP_ROLEPARTINFO& m_setInfo, const char* pszFilename);
	void	DestroyRolePartInfo();
	void	DestroyRolePartInfo(MAP_ROLEPARTINFO& m_setInfo);
	RolePartInfo* GetRoleRartInfo(MAP_ROLEPARTINFO& m_setInfo, const char* pszTitle);
	void	LoadCommonIni();
	void	Create3DSimpleObjInfo();
	BOOL	CreateNpcTypeInfo();
	void	DestroyNpcTypeInfo();
	void	DestroyPkTitleInfo();
	void	DestroyEffectInfo();
	void	DestroyMapMagicItemInfo();
	void	DestroyFlyObjInfo();
	void	DestroyTerrainWeatherInfo();
	BOOL	CreateStatusEffectInfo();
	void	DestroyStatusEffectInfo();
	void	DestroyUserHelpInfo();
	void	DestroyTerrainNpcTypeInfo();
	void	DestroyTipsInfo();
	void	DestroyTextAction();
	void	DestroyPetInfo();
	BOOL	CreateLightLInfo();
	void	DestroyLightInfo();
	BOOL	CreateRolePartLightInfo();
	void	DestroyRolePartLightInfo();
	BOOL	Create3DItemInfo();
	void	Destroy3DItemInfo();
	BOOL	CreateHonorTitleInfo();
	void	DestroyHonorTitleInfo();
	BOOL	CreateNobilityTitleInfo();
	void	DestroyNobilityTitleInfo();
	BOOL	CreateMedalInfo();
	void	DestroyMedalInfo();
};
extern C3DRoleData g_obj3DRoleData;

#endif
