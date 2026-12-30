#if !defined(AFX_MSGDIR_H__950C0770_DB2D_4D79_970C_E2863ECE9614__INCLUDED_)
#define AFX_MSGDIR_H__950C0770_DB2D_4D79_970C_E2863ECE9614__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

enum {
		actionNone				=0, 
		actionChgDir			=1, 
		actionPosition			=2, 
		actionEmotion			=3,
		actionBroadcastPos		=4,
		actionDivorce			=5,
		actionSelfUnfreeze		=6,
		actionChgMap			=7,
		actionFlyMap			=8,
		actionChgWeather		=9,
		actionFireworks			=10,
		actionDie				=11,
		actionQuitSyn			=12,
		actionWalk				=13,
		actionEnterMap			=14,
		actionGetItemSet		=15,
		actionGetGoodFriend		=16,
		actionForward			=17,
		actionLeaveMap			=18,
		actionJump				=19,
		actionRun				=20,
		actionEquip				=21,
		actionUnequip			=22,
		actionUplev				=23,
		actionXpCLear			=24,
		actionReborn			=25,
		actionDelRole			=26,
		actionGetWeaponSkillSet	=27,
		actionGetMagicSet		=28,
		actionSetPkMode			=29,
		actionGetSynAttr		=30,
		actionGhost				=31,
		actionSynchro			=32,
		actionQueryFriendInfo	=33,
		actionQueryLeaveWord	=34,
		actionChangeFace		=35,
		actionMine				=36,
		actionTeamMemeberPos	=37,
		actionQueryPlayer		=38,
		actionAbortMagic		=39,
		actionMapARGB			=40,
		actionMapStatus			=41,
		actionQueryTeamMember	=42,
		actionCreateBooth		=43,
		actionSuspendBooth		=44,
		actionResumeBooth		=45,
		actionDestroyBooth		=46,
		actionQueryCryOut		=47,
		actionPostCmd			=48,
		actionQueryEquipment	=49,
		actionAbortTransform	=50,
		actionCombineSubSyn		=51,
		actionLanding			=52,
		actionGetMoney			=53,
		actionDischarge			=54,
		actionQueryEnemyInfo	=55,
		actionMoveStop			=56,
		actionKickBack			=57,
		actionDropMagic			=58,
		actionDropSkill			=59,
		actionSoundEffect		=60,
 
		actionQueryMedal		=61,
		actionDelMedal			=62,
		actionAddMedal			=63,
		actionSelectMedal		=64,

		actionQueryHonorTitle	=65,
		actionDelHonorTitle		=66,
		actionAddHonorTitle		=67,
		actionSelectHonorTitle	=68,
		actionOpenDialog		=69,
		actionFlashStatus		=70,
		
		actionQuerySynInfo		=71,
		actionStudentApply		=72,
		actionTeacherApply		=73,
		
		actionAgreeStudentApply	=74,
		actionAgreeTeacherApply	=75,
		actionDismissStudent    =76,
		actionLeaveTeacher		=77,
		actionQuerySchoolMember	=78,
		actionTeacherRequest	=79,
				
		actionQueryPlayerTaskAcceptedList		=80,
		actionQueryPlayerTaskUnacceptedList		=81,
		actionQueryPlayerTaskCompletedList		=82,
		actionQueryPlayerMyTaskList				=83,
		actionQueryPlayerTaskDetail				=84,
				
		actionAcceptPlayerTask					=88,
		actionCompletePlayerTask				=89,
		actionCancelPlayerTask					=90,

		actionLockUser							=91,
		actionUnLockUser						=92,
		actionMagicTrack						=93,

		actionQueryStudentsOfStudent			=94,

		actionBurstXp							=95,
		actionChangeToRandomPos					=96,
		actionDisappear							=97,		

};

class CMsgAction : public CNetMsg
{
public:
	CMsgAction();
	virtual ~CMsgAction();

	BOOL	Create	(OBJID idPlayer, int nPosX, int nPosY, USHORT usDir, USHORT usAction, DWORD dwData=0);
	BOOL	Create	(OBJID idPlayer, int nPosX, int nPosY, USHORT usDir, USHORT usAction, USHORT usTargetPosX, USHORT usTargetPosY, DWORD dwTimeStamp=0);

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct {
		USHORT		unMsgSize;
		USHORT		unMsgType;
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
