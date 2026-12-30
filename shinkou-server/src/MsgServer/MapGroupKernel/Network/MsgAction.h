#if !defined(AFX_MSGDIR_H__950C0770_DB2D_4D79_970C_C1BA980F4844__INCLUDED_)
#define AFX_MSGDIR_H__950C0770_DB2D_4D79_970C_C1BA980F4844__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

enum {	actionNone				=0, 
		actionChgDir			=1, 
		actionPosition			=2, 
		actionEmotion			=3,
		actionBroadcastPos		=4,
		actionDivorce			= 5,
		actionSelfUnfreeze		=6,
		actionChgMap			=7,
		actionFlyMap			=8,
		actionChgWeather		=9,
		actionFireworks			= 10,
		actionDie				=11,
		actionQuitSyn			=12,
		actionWalk				=13,
		actionEnterMap			=14,
		actionGetItemSet		= 15,
		actionGetGoodFriend		=16,
		actionForward			=17,
		actionLeaveMap			=18,
		actionJump				=19,
		actionRun				= 20,
		actionEquip				=21,
		actionUnequip			=22,
		actionUplev				=23,
		actionXpCLear			=24,
		actionReborn			= 25,
		actionDelRole			=26,
		actionGetWeaponSkillSet	=27,
		actionGetMagicSet		=28,
		actionSetPkMode			=29,
		actionGetSynAttr		= 30,
		actionGhost				=31,
		actionSynchro			=32,
		actionQueryFriendInfo	=33,
		actionQueryLeaveWord	=34,
		actionChangeFace		= 35,
		actionTeamMemeberPos	=37,
		actionQueryPlayer		=38,
		actionAbordMagic		=39,
		actionMapARGB			= 40,
		actionMapStatus			=41,
		actionQueryTeamMember	=42,
		actionCreateBooth		=43,
		actionSuspendBooth		=44,
		actionResumeBooth		= 45,
		actionDestroyBooth		=46,
		actionQueryCryOut		=47,
		actionPostCmd			=48,
		actionQueryEquipment	=49,
		actionAbortTransform	= 50,
		actionCombineSubSyn		=51,
		actionGetMoney			=53,
		actionQueryEnemyInfo	= 55,
		actionMoveStop			=56,
		actionKickBack			=57,
		actionDropMagic			=58,
		actionDropSkill			=59,
		actionSoundEffect		= 60,
		actionQueryMedal		=61,
		actionDelMedal			=62,
		actionAddMedal			=63,
		actionSelectMedal		=64,
		actionQueryHonorTitle	= 65,
		actionDelHonorTitle		=66,
		actionAddHonorTitle		=67,
		actionSelectHonorTitle	=68,
		actionOpenDialog		=69,
		actionFlashStatus		= 70,
		actionQuerySynInfo		=71,

		actionStudentApply		=72,
		actionTeacherApply		=73,
		actionAgreeStudentApply	=74,
		actionAgreeTeacherApply	= 75,
		actionDismissStudent	=76,
		actionLeaveTeacher		=77,
		actionQuerySchoolMember	=78,
		actionTeacherRequest    =79,
 
		actionQueryPlayerTaskAcceptedList		=80,
		actionQueryPlayerTaskUnacceptedList		=81,
		actionQueryPlayerMyTaskList				=83,
		actionQueryPlayerTaskDetail				=84,

		actionAcceptPlayerTask					=88,
		actionCancelPlayerTask					=90,

		actionLockUser							=91,
		actionUnlockUser						=92,
		actionMagicTrack						=93,
		
		actionQueryStudentsOfStudent			=94,
		
		actionBurstXp			=95,
		actionTransPos			=96,
		actionDisappear			=97,

		actionSuperChgMap		= 200,
		actionFullItem			= 201,
		actionChangeMapDoc		= 202,
		actionAddTerrainObj		= 203,
		actionDelTerrainObj		= 204,
};

enum { PKMODE_FREE=0, PKMODE_SAFE, PKMODE_TEAM, PKMODE_ARRESTMENT, PKMODE_SYNDICATE };
const int _ACTION_DANCE1		=001;
const int _ACTION_STANDBY		=100;
const int _ACTION_LAUGH			=150;
const int _ACTION_GUFFAW		=151;
const int _ACTION_FURY          =160;
const int _ACTION_SAD	        =170;
const int _ACTION_EXCITEMENT	=180;
const int _ACTION_SAYHELLO		=190;
const int _ACTION_SALUTE		=200;
const int _ACTION_GENUFLECT     =210;
const int _ACTION_KNEEL			=220;
const int _ACTION_COOL			=230;
const int _ACTION_SWIM			=240;
const int _ACTION_SITDOWN       =180;
const int _ACTION_ZAZEN			=260;
const int _ACTION_FAINT	        =270;
const int _ACTION_LIE	        =271;

class CMsgAction : public CNetMsg  
{
public:
	CMsgAction();
	virtual ~CMsgAction();

	BOOL	Create	(OBJID idPlayer, int nPosX, int nPosY, USHORT usDir, USHORT usAction, DWORD dwData=0);
	BOOL	Create	(OBJID idPlayer, int nPosX, int nPosY, USHORT usDir, USHORT usAction, USHORT usTargetPosX, USHORT usTargetPosY);

public:	
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void *pInfo);

protected:
	typedef struct {
		MSGHEAD_DEFINE

		DWORD		dwTimeStamp;

		OBJID		idUser;
		USHORT		unPosX, unPosY;
		USHORT		unDir;
		union {
			OBJID		idTarget;
			DWORD		dwData;
			INT			iData;
			BOOL		bSucDone;
			struct {
				USHORT usTargetPosX;
				USHORT usTargetPosY;
			};
		};
		USHORT		usAction;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
