#include "AllMsg.h"
#include "mapgroup.h"
#include "transformation.h"
#include "User.h"

static void AcceptStudent(CUser* pUser, OBJID idStudent)
{
	if (pUser->GetLev() < _MIN_TUTOR_LEVEL)
	{
		pUser->SendSysMsg(STR_LOW_LEVEL);
		return;
	}
	if (pUser->GetTutorExp() < ADDSTUDENT_TUTOREXP)
	{
		pUser->SendSysMsg(STR_NOT_ENOUGH_TUTOREXP);
		return;
	}
	if (pUser->IsStudentFull())
	{
		pUser->SendSysMsg(STR_STUDENT_FULL2);
		return;
	}
	if (pUser->GetStudent(idStudent))
	{
		pUser->SendSysMsg(STR_YOUR_STUDENT_ALREADY);
		return;
	}

	CUser* pTarget = NULL;
	if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_USER, idStudent, IPP_OF(pTarget)))
		return;

	if (pTarget->FetchApply(CUser::APPLY_TEACHERAPPLY, pUser->GetID()))
	{
		if (pTarget->AddTutor(pUser->GetID(), pUser->GetName()))
		{
			MSGBUF szMsg;
			sprintf(szMsg, STR_MAKE_TEACHERSTUDENT, pUser->GetName(), pTarget->GetName());
			pTarget->BroadcastRoomMsg(szMsg, true);
		}
		else
			::LogSave("Error: add tutor failed.");
	}
	else
	{
		pUser->SendSysMsg(STR_NO_TEACHER_APPLY);
	}
}

CMsgAction::CMsgAction()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgAction::~CMsgAction()
{

}

BOOL CMsgAction::Create(OBJID idPlayer, int nPosX, int nPosY, USHORT usDir, USHORT usAction, DWORD dwData)
{
	DEBUG_CREATEMSG("ACTION",idPlayer,usAction,"",usDir,0);

	if (idPlayer == ID_NONE)
		return false;

	this->Init();

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_ACTION;
	m_pInfo->dwTimeStamp=::TimeGet();	

	m_pInfo->idUser		=idPlayer;
	m_pInfo->unPosX		=(USHORT)nPosX;
	m_pInfo->unPosY		=(USHORT)nPosY;
	m_pInfo->unDir		=usDir;
	m_pInfo->dwData		=dwData;
	m_pInfo->usAction	=usAction;

	return true;
}

BOOL CMsgAction::Create(OBJID idPlayer, int nPosX, int nPosY, USHORT usDir, USHORT usAction, USHORT usTargetPosX, USHORT usTargetPosY)
{
	DEBUG_CREATEMSG("ACTION",idPlayer,usAction,"",usDir,0);

	if (idPlayer == ID_NONE)
		return false;

	this->Init();

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_ACTION;
	m_pInfo->dwTimeStamp=::TimeGet();	

	m_pInfo->idUser		=idPlayer;
	m_pInfo->unPosX		=(USHORT)nPosX;
	m_pInfo->unPosY		=(USHORT)nPosY;
	m_pInfo->unDir		=usDir;
	m_pInfo->usAction	=usAction;

	m_pInfo->usTargetPosX	=usTargetPosX;
	m_pInfo->usTargetPosY	=usTargetPosY;

	return true;
}

BOOL CMsgAction::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_ACTION != this->GetType())
		return false;

	return true;
}

void CMsgAction::Process(void *pInfo)
{
#ifdef _MSGDEBUG
	::LogMsg("Process CMsgAction, idUser:%u, data:%u",
					m_pInfo->idUser,
					m_pInfo->dwData);
#endif

	IRole* pRole	= RoleManager()->QueryRole(this, m_pInfo->idUser);
	if (!pRole)
	{
		if(IsNpcMsg())
			return;

		switch(m_pInfo->usAction)
		{
		case actionQueryFriendInfo:
			{
				CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
				if(pTarget)
				{
					CMsgFriendInfo	msg;
					IF_OK(msg.Create(_FRIEND_INFO, pTarget->GetID(), pTarget->GetLookFace(), pTarget->GetLev(), 
							pTarget->GetProfession(), pTarget->GetPk(), pTarget->GetSynID(), pTarget->GetSynRankShow(), 
							pTarget->GetMate()))
						SendMsg(&msg);
				}
			}
			break;
		case actionQueryEnemyInfo:
			{
				CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
				if(pTarget)
				{
					CMsgFriendInfo	msg;
					IF_OK(msg.Create(_ENEMY_INFO, pTarget->GetID(), pTarget->GetLookFace(), pTarget->GetLev(), 
							pTarget->GetProfession(), pTarget->GetPk(), pTarget->GetSynID(), pTarget->GetSynRankShow(), 
							pTarget->GetMate()))
						SendMsg(&msg);
				}
			}
			break;
		}
		return;
	}

	CUser* pUser = NULL;
	pRole->QueryObj(OBJ_USER, IPP_OF(pUser));

	if(m_pInfo->usAction != actionXpCLear)
		m_pInfo->idUser	= pRole->GetID();

	switch(m_pInfo->usAction)
	{
	case actionQueryFriendInfo:
	case actionQueryEnemyInfo:
	case actionQueryLeaveWord:
	case actionQueryPlayer:
	case actionXpCLear:
	case actionQueryTeamMember:
	case actionQueryEquipment:
	case actionQuerySynInfo:
		break;

	default:
		pRole->ClrAttackTarget();
		break;
	}

	DEBUG_TRY
	switch(m_pInfo->usAction)
	{
	case actionQueryTeamMember:
		{
			if (pUser)
			{
				CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
				if (pTarget && pTarget->GetMapID() == pUser->GetMapID())
				{
					CMsgAction msg;
					IF_OK (msg.Create(m_pInfo->idUser, pTarget->GetPosX(), pTarget->GetPosY(), 0, actionQueryTeamMember, m_pInfo->idTarget))
						pUser->SendMsg(&msg);
				}
			}
		}
		break;

	case actionQueryPlayer:
		{
			if (pUser)
			{
				IRole* pRole = pUser->FindAroundRole(m_pInfo->idTarget);
				if (pRole)
				{
					if (pRole->GetDistance(pUser->GetPosX(), pUser->GetPosY()) <= CELLS_PER_VIEW)
					{
						pRole->QueryMapThing()->SendShow(pUser->QueryRole());
					}
				}
				if(pUser->IsGM())
				{
					pUser->SendSysMsg("actionQueryPlayer: [%d]", m_pInfo->idTarget);
					if(pRole)
						pUser->SendSysMsg("target: [%s][%d], pos: [%d][%d]", pRole->GetName(), pRole->GetID(), pRole->GetPosX(), pRole->GetPosY());
#ifdef	PALED_DEBUG
					LOGERROR("actionQueryPlayer: [%d]", m_pInfo->idTarget);
					if(pRole)
					{
						LOGERROR("target: [%s][%d], pos: [%d][%d]", pRole->GetName(), pRole->GetID(), pRole->GetPosX(), pRole->GetPosY());
					}
#endif
				}
			}
		}
		break;

	case actionChangeFace:
		{
			if (pUser)
			{
				if (!pUser->SpendMoney(500, true))
				{
					pUser->SendSysMsg(STR_NOT_SO_MUCH_MONEY);
					return;
				}

				pUser->SetFace(m_pInfo->dwData);

				pUser->BroadcastRoomMsg(this, true);

				CTeam* pTeam = pUser->GetTeam();
				if (pTeam)
					pTeam->BroadcastTeamMsg(this, pUser);
			}
		}
		break;
	case actionChgDir:
		{
			pRole->SetDir(m_pInfo->unDir);
			pRole->BroadcastRoomMsg(this, EXCLUDE_SELF);
		}
		break;
	case actionPosition:
		{
		}
		break;
	case actionEmotion:
		{
			if (pUser)
			{
				pRole->SetPose(m_pInfo->dwData);

				if (_ACTION_COOL == m_pInfo->dwData)
				{
					if (::TimeGet()-pUser->m_dwLastCoolShow > 3000)
					{
						if (pUser->IsAllNonsuchEquip())
							m_pInfo->dwData	|= (pUser->GetProfession()*0x00010000 + 0x01000000);
						else if ((pUser->GetArmorTypeID()%10) == 9)
							m_pInfo->dwData |= pUser->GetProfession()*0x010000;

						pUser->m_dwLastCoolShow = ::TimeGet();
					}
				}
#if	defined(PALED_DEBUG)
				if(m_pInfo->dwData >= 1 && m_pInfo->dwData <= 10)
					pUser->GetMap()->BroadcastDance(pUser, m_pInfo->dwData);
				else
#endif
				pRole->BroadcastRoomMsg(this, INCLUDE_SELF);
			}
		}
		break;
	case actionChgMap:
		{
			if (pUser && !pUser->IsAlive())
			{
					pUser->SendSysMsg(STR_DIE);
					return;
			}

			if(!pUser)
				break;
			pRole->ProcessOnMove(MOVEMODE_CHGMAP);
			pUser->ChangeMap();
		}
		break;
	case actionFlyMap:
		{
			if (pUser && !pUser->IsAlive())
			{
					pUser->SendSysMsg(STR_DIE);
					return;
			}

			ASSERT(!"actionFlyMap");
			return ;

			if(!pUser)
				break;
			pRole->ProcessOnMove(MOVEMODE_CHGMAP);
			OBJID idMap = m_pInfo->idTarget;
			pUser->FlyMap(idMap, m_pInfo->unPosX, m_pInfo->unPosY);
		}
		break;
	case actionEnterMap:
		{
			if(pUser)
			{
				OBJID idMapDoc = ID_NONE;
				CGameMap* pMap = MapManager()->QueryMap(pUser->GetMapID());
				IF_OK (pMap)
				{
					idMapDoc = pMap->GetDocID();

					CMsgAction	msg;
					if(msg.Create(pUser->GetMapID(), pUser->GetPosX(), pUser->GetPosY(), pUser->GetDir(), actionEnterMap, idMapDoc))
						SendMsg(&msg);

					pUser->EnterMap();
				}
				else
				{
					LOGERROR("Error: invalid map id[%u] of user:%u", pUser->GetMapID(), pUser->GetID());
				}
			}
		}
		break;
	case actionGetItemSet:
		{
			if(!pUser)
				break;
			pUser->SendItemSet();

			pUser->SendBonusInfo();

			CMsgAction	msg;
			if(msg.Create(pUser->GetID(), 0, 0, 0, actionGetItemSet, 0, 0))
				SendMsg(&msg);
		}
		break;
	case actionGetGoodFriend:
		{
			if(!pUser)
				break;
			CMsgAction	msg;
			if(msg.Create(pUser->GetID(), 0, 0, 0, actionGetGoodFriend, 0, 0))
				SendMsg(&msg);

			pUser->SendGoodFriend();
			pUser->QueryEnemy()->SendToClient();

			LeaveWord()->ShowWords(pUser);
		}
		break;
	case actionGetWeaponSkillSet:
		{
			if(!pUser)
				break;
			CMsgAction	msg;
			if(msg.Create(pUser->GetID(), 0, 0, 0, actionGetWeaponSkillSet, 0, 0))
				SendMsg(&msg);

			pUser->SendAllWeaponSkillInfo();
		}
		break;
	case actionGetMagicSet:
		{
			if(!pUser)
				break;
			CMsgAction	msg;
			if(msg.Create(pUser->GetID(), 0, 0, 0, actionGetMagicSet, 0, 0))
				SendMsg(&msg);

			pUser->SendAllMagicInfo();
		}
		break;
	case actionGetSynAttr:
		{
			if(!pUser)
				break;
			CMsgAction	msg;
			if(msg.Create(pUser->GetID(), 0, 0, 0, actionGetSynAttr, 0, 0))
				SendMsg(&msg);

			pUser->QuerySynAttr()->SendInfoToClient();

			CSynPtr pSyn = SynManager()->QuerySyndicate(pUser->GetSynID());
			if(pSyn)
			{
				pSyn = pSyn->GetMasterSyn();
				pSyn->SendInfoToClient(pUser);
			}

			if(pSyn && pSyn->GetInt(SYNDATA_MONEY) <= 0)
				pUser->SendSysMsg(_TXTATR_GM, STR_DESTROY_SYNDICATE_SOON);

			if(pSyn && pSyn->GetInt(SYNDATA_DISMISS_TIME))
			{
				if(pSyn->GetInt(SYNDATA_MONEY) < DISMISSSYN_MONEY_LIMIT)
					pUser->SendSysMsg(_TXTATR_SYNDICATE, STR_SYN_MONEY_LIMIT);
				if(pSyn->GetSynAmount() < DISMISSSYN_AMOUNT_LIMIT)
					pUser->SendSysMsg(_TXTATR_SYNDICATE, STR_SYN_AMOUNT_LIMIT);
			}

			OBJID idSyn = _SynManager(PID)->GetMapSynID(WHITE_SYN_MAP_ID);
			if(idSyn != ID_NONE)
			{
				CMsgSyndicate	msg;
				IF_OK(msg.Create(SET_WHITE_SYN, idSyn))
					pUser->SendMsg(&msg);
			}
			 idSyn = _SynManager(PID)->GetMapSynID(BLACK_SYN_MAP_ID);
			if(idSyn != ID_NONE)
			{
				CMsgSyndicate	msg;
				IF_OK(msg.Create(SET_BLACK_SYN, idSyn))
					pUser->SendMsg(&msg);
			}
		}
		break;

	case actionJump:
		{
			if (pUser)
			{
				pUser->m_dwLastJump = m_pInfo->dwTimeStamp;

				if (!pUser->IsAlive())
				{
					pUser->SendSysMsg(STR_DIE);
					return;
				}

				if (!pUser->IsGM() && pUser->GetDistance(m_pInfo->usTargetPosX, m_pInfo->usTargetPosY) >= 2*CELLS_PER_BLOCK)
				{
					pUser->SendSysMsg(STR_INVALID_MSG);
					UserManager()->KickOutSocket(m_idSocket, "Jump 超远");
					return;
				}
				if (pUser->QueryTransformation() && !pUser->QueryTransformation()->IsJumpEnable())
				{
					UserManager()->KickOutSocket(m_idSocket, "不能跳！");
					return;
				}
			}

			{
				pRole->BroadcastRoomMsg(this, INCLUDE_SELF);

				if(pRole->GetDistance(m_pInfo->usTargetPosX, m_pInfo->usTargetPosY) >= CELLS_PER_BLOCK)
				{
					pRole->ProcessOnMove(MOVEMODE_TRANS);
					pRole->TransPos(m_pInfo->usTargetPosX, m_pInfo->usTargetPosY);
				}
				else
				{
					pRole->ProcessOnMove(MOVEMODE_JUMP);
					pRole->JumpPos(m_pInfo->usTargetPosX, m_pInfo->usTargetPosY);
				}
			}
		}
		break;
	case actionSynchro:
		{
			if (pUser && pUser->IsAlive())
			{
				if(pUser->IsSynchro())
				{
					LOGERROR("★Receive synchro msg when no flag!!![%s]", pUser->GetName());
				}
				pUser->SetSynchro(true);
			}

			if (pRole->GetPosX() != m_pInfo->usTargetPosX || pRole->GetPosY() != m_pInfo->usTargetPosY)
			{
				pRole->BroadcastRoomMsg(this, EXCLUDE_SELF);

				if(pRole->GetDistance(m_pInfo->usTargetPosX, m_pInfo->usTargetPosY) >= CELLS_PER_BLOCK)
				{
					pRole->ProcessOnMove(MOVEMODE_SYNCHRO);
					pRole->TransPos(m_pInfo->usTargetPosX, m_pInfo->usTargetPosY);
				}
				else
				{
					pRole->ProcessOnMove(MOVEMODE_SYNCHRO);
					pRole->JumpPos(m_pInfo->usTargetPosX, m_pInfo->usTargetPosY);
				}
			}
		}
		break;
	case actionXpCLear:
		{
			if(!pUser)
				break;

			if(m_pInfo->idUser == 809834)
			{
				OBJID	idCheatKind = m_pInfo->unDir;
				DWORD	dwCheatMark	= m_pInfo->dwData;
				pUser->SetCheatMark(idCheatKind, dwCheatMark);
	
				::MyLogSave("gmlog/cheat", "client cheater found: name=%s, type=%u", pUser->GetName(), m_pInfo->unDir);
				break;
			}
			
			pUser->ClsXpVal();
		}
		break;

	case actionReborn:
		{
			if(pUser && !pUser->IsAlive())
			{
				pUser->Reborn();
			}
		}
		break;
	case actionGhost:
		{
			if(pUser && !pUser->IsAlive())
			{
				pUser->TransformGhost();
			}
		}
		break;

	case actionDelRole:
		{
			if (pUser)
			{
				pUser->SaveInfo();
				if(pUser->GetSynID())
					pUser->QuerySynAttr()->LeaveSyn(false, DELRECORD_FALSE, SYNCHRO_TRUE);

				if (pUser->IsMarried())
				{
					CUser* pMate = UserManager()->GetUser(pUser->GetMate());
					if (pMate)
					{
						pMate->UpdateMate(NOMATE_NAME, true);
					}
					else
					{
						SQLBUF szSQL = "";
						sprintf(szSQL, "UPDATE %s SET mate='%s' WHERE name='%s' LIMIT 1",
								_TBL_USER,
								NOMATE_NAME,
								CDbText(pUser->GetMate()).Str());

						Database()->ExecuteSQL(szSQL);
					}
				}

				SQLBUF szSQL;

				sprintf(szSQL, "DELETE FROM %s WHERE userid=%u or friendid=%u", _TBL_FRIEND, pUser->GetID(), pUser->GetID());
				Database()->ExecuteSQL(szSQL);
				sprintf(szSQL, "DELETE FROM %s WHERE userid=%u or enemy=%u", _TBL_ENEMY, pUser->GetID(), pUser->GetID());
				Database()->ExecuteSQL(szSQL);
				sprintf(szSQL, "DELETE FROM %s WHERE userid=%u", _TBL_TASKDETAIL, pUser->GetID());
				Database()->ExecuteSQL(szSQL);

				sprintf(szSQL, "INSERT INTO %s SELECT * FROM %s WHERE id=%u", _TBL_DELUSER, _TBL_USER, pUser->GetID());
				Database()->ExecuteSQL(szSQL);

				sprintf(szSQL, "DELETE FROM %s WHERE id=%u", _TBL_USER, pUser->GetID());
				Database()->ExecuteSQL(szSQL);

				UserManager()->KickOutSocket(m_idSocket, "玩家删角色");
			}
		}
		break;

	case actionSetPkMode:
		{
			if(pUser)
			{
				int	nMode = m_pInfo->dwData;
				char* pMsg = NULL;
				switch(nMode)
				{
				case	PKMODE_FREE:
					pMsg = STR_FREE_PK_MODE;
					break;
				case	PKMODE_SAFE:
					pMsg = STR_SAFE_PK_MODE;
					break;
				case	PKMODE_TEAM:
					pMsg = STR_TEAM_PK_MODE;
					break;
				case	PKMODE_SYNDICATE:
					pMsg = STR_SYNDICATE_PK_MODE;
					break;
				case	PKMODE_ARRESTMENT:
					pMsg = STR_ARRESTMENT_PK_MODE;
					break;
				default:
					ASSERT(!"switch pk mode");
					return ;
				}

				pUser->SetPkMode(nMode);
				pUser->SendMsg(this);
				pUser->SendSysMsg("%s", pMsg);
			}
		}
		break;

	case actionQueryFriendInfo:
		{
			if(pUser)
			{
				CFriend* pFriend = pUser->GetFriend(m_pInfo->idTarget);
				if(pFriend)
				{
					CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
					if(pTarget)
					{
						CMsgFriendInfo	msg;
						IF_OK(msg.Create(_FRIEND_INFO, pTarget->GetID(), pTarget->GetLookFace(), pTarget->GetLev(), 
								pTarget->GetProfession(), pTarget->GetPk(), pTarget->GetSynID(), pTarget->GetSynRankShow(), 
								pTarget->GetMate()))
							pUser->SendMsg(&msg);
					}
					else
						MapGroup(m_idProcess)->QueryIntraMsg()->TransmitMsg(this, GetSocketID(), GetNpcID());
				}
			}
		}
		break;
	case actionQueryEnemyInfo:
		{
			if(pUser)
			{
				if(pUser->QueryEnemy()->GetName(m_pInfo->idTarget))
				{
					CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
					if(pTarget)
					{
						CMsgFriendInfo	msg;
						IF_OK(msg.Create(_ENEMY_INFO, pTarget->GetID(), pTarget->GetLookFace(), pTarget->GetLev(), 
								pTarget->GetProfession(), pTarget->GetPk(), pTarget->GetSynID(), pTarget->GetSynRankShow(), 
								pTarget->GetMate()))
							pUser->SendMsg(&msg);
					}
					else
						MapGroup(m_idProcess)->QueryIntraMsg()->TransmitMsg(this, GetSocketID(), GetNpcID());
				}
			}
		}
		break;
	case actionQueryLeaveWord:
		{
			if(pUser)
			{
				if(pUser->IsMoreLeaveWord())
				{
					LeaveWord()->ShowWords(pUser);
				}
			}
		}
		break;
	case actionCreateBooth:
		{
			if(pUser)
			{
				if(pUser->CreateBooth(m_pInfo->unPosX, m_pInfo->unPosY, m_pInfo->unDir))
				{
					m_pInfo->dwData = pUser->QueryBooth()->GetID();
					pUser->SendMsg(this);
				}
			}
		}
		break;
	case actionDestroyBooth:
		{
			if(pUser)
				pUser->DestroyBooth();
		}
		break;
	case actionQueryEquipment:
		{
			CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(!pTarget)
				return ;

			pTarget->SendAllEquipInfoTo(pUser);
		}
		break;
	case actionAbortTransform:
		{
			if(pUser)
				pUser->AbortTransform();
		}
		break;
	case actionSelectMedal:
	case actionSelectHonorTitle:
		{
			if(pUser)
				pUser->ProcessMsgAction(m_pInfo->usAction, m_pInfo->dwData, m_pInfo->idUser);
		}
		break;

	case actionQuerySynInfo:
		break;
	case actionStudentApply:
		{
			if (!pUser)
				break;
			if (m_pInfo->idTarget == ID_NONE)
				break;
			if (pUser->GetLev() < _MIN_TUTOR_LEVEL)
			{
				pUser->SendSysMsg(STR_LOW_LEVEL);
				return;
			}
			if (pUser->GetTutorExp() < ADDSTUDENT_TUTOREXP)
			{
				pUser->SendSysMsg(STR_NOT_ENOUGH_TUTOREXP);
				return;
			}
			if (pUser->IsStudentFull())
			{
				pUser->SendSysMsg(STR_STUDENT_FULL);
				return;
			}

			if (pUser->GetStudent(m_pInfo->idTarget))
			{
				pUser->SendSysMsg(STR_YOUR_STUDENT_ALREADY);
				return;
			}

			CUser* pTarget = NULL;
			if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_USER, m_pInfo->idTarget, IPP_OF(pTarget)))
				break;

			if (!pTarget->IsAlive())
				return;

			if (pTarget->GetTutor())
			{
				pUser->SendSysMsg(STR_HAVE_TEACHER_ALREADY);
				return;
			}

			if (pTarget->GetLev() >= NEWBIE_LEVEL)
			{
				pUser->SendSysMsg(STR_HEIGHT_LEV2);
				return ;
			}

			pUser->SetApply(CUser::APPLY_STUDENTAPPLY, m_pInfo->idTarget);
			pTarget->SendMsg(this);

			pTarget->SendSysMsg(STR_STUDENT_APPLY, pUser->GetName());
			pUser->SendSysMsg(STR_STUDENT_APPLY_SENT);
		}
		break;
	case actionTeacherApply:
		{
			if (!pUser)
				break;
			CUser* pStudent = NULL;
			if (pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_USER, m_pInfo->idTarget, IPP_OF(pStudent))
					&& pStudent->HasApply(CUser::APPLY_TEACHERAPPLY, pUser->GetID()))
			{
				AcceptStudent(pUser, m_pInfo->idTarget);
				break;
			}
			if (pUser->GetLev() >= NEWBIE_LEVEL)
			{
				pUser->SendSysMsg(STR_HEIGHT_LEV);
				return;
			}
			if (pUser->GetTutor())
			{
				return;
			}
			CUser* pTarget = NULL;
			if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_USER, m_pInfo->idTarget, IPP_OF(pTarget)))
				break;

			if (pTarget->GetLev() < _MIN_TUTOR_LEVEL)
			{
				pUser->SendSysMsg(STR_LOW_LEV2);
				return ;
			}
			if (pTarget->GetTutorExp() < ADDSTUDENT_TUTOREXP)
			{
				pUser->SendSysMsg(STR_NOT_ENOUGH_TUTOREXP2);
				return;
			}
			if (pTarget->IsStudentFull())
			{
				pUser->SendSysMsg(STR_STUDENT_FULL2);
				return;
			}

			pUser->SetApply(CUser::APPLY_TEACHERAPPLY, m_pInfo->idTarget);
			pTarget->SendSysMsg(STR_TEACHER_APPLY, pUser->GetName());
			pUser->SendSysMsg(STR_TEACHER_APPLY_SENT);
		}
		break;
	case actionAgreeStudentApply:
		{
			if (!pUser)
				break;
			AcceptStudent(pUser, m_pInfo->idTarget);
		}
		break;
	case actionAgreeTeacherApply:
		{
			if (pUser && pUser->GetTutor())
				pUser->DelTutor();
		}
		break;
	case actionDismissStudent:
		{
			if (!pUser)
				break;
			if (pUser->DelStudent(m_pInfo->idTarget))
			{
			}
			else
			{
			}
		}
		break;
	default:
		ASSERT(!"switch");
		break;
	}
	DEBUG_CATCH2("switch(MSGACTION) [%d]", m_pInfo->usAction)
}
