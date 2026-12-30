#include "AllMsg.h"
#include "User.h"
#include "MapGroup.h"
#include "netmsg.h"
#include "ItemType.h"
#include "MapItem.h"
#include "Package.h"
#include "ActionDefine.h"
#include "TaskDetail.h"
#include "Syndicate.h"
#include "npc.h"
#include "WantedList.h"

const int VAL_SKIPTEST	=999;
const int	PRESENTMONEY_LIMIT		= 10000;

bool CUser::TestTask(CTaskData* pTask)
{
	CHECKF(pTask);

	try
	{
		if(!CheckItem(pTask))
			return false;

		if (this->GetMoney() < pTask->GetInt(TASKDATA_MONEY))
			return false;

		if (pTask->GetInt(TASKDATA_PROFESSION) && this->GetProfession() != pTask->GetInt(TASKDATA_PROFESSION))
			return false;

		if (this->GetPk() < pTask->GetInt(TASKDATA_MINPK) || this->GetPk() > pTask->GetInt(TASKDATA_MAXPK))
			return false;

		if (pTask->GetInt(TASKDATA_TEAM) != VAL_SKIPTEST)
		{
		}

		if (pTask->GetInt(TASKDATA_SEX) != VAL_SKIPTEST)
		{
			if (this->GetSex() != pTask->GetInt(TASKDATA_SEX))
				return false;
		}
		int nMarriageChk = pTask->GetInt(TASKDATA_MARRIAGE);
		if (-1 != nMarriageChk)
		{
			if (0 == nMarriageChk && this->IsMarried())
				return false;

			if (1 == nMarriageChk && !this->IsMarried())
				return false;
		}

		return true;
	}
	catch(...)
	{
		ASSERT(!"catch");
		::LogSave("exception catched In CGameTask::TestUser.");
		return false;
	}
}

bool CUser::CheckItem(CTaskData* pTask)
{
	if(strlen(pTask->GetStr(TASKDATA_ITEMNAME1)) > 0)
	{
		if(!this->GetTaskItem(pTask->GetStr(TASKDATA_ITEMNAME1)))
			return false;

		if(strlen(pTask->GetStr(TASKDATA_ITEMNAME2)) > 0)
		{
			if(!this->GetTaskItem(pTask->GetStr(TASKDATA_ITEMNAME2)))
				return false;
		}
	}

	return true;
}

bool CUser::ProcessClientTask(OBJID idTask, LPCTSTR pszAccept)
{
	CTaskData* pTask = TaskSet()->GetObj(idTask);
	CHECKF(pTask && pTask->GetInt(TASKDATA_CLIENTACT));

	CNpc* pNpc = NULL;
	GetMap()->QueryObj(GetPosX(), GetPosY(), OBJ_NPC, m_idTaskNpc, IPP_OF(pNpc));

	if (!this->TestTask(pTask))
	{
		OBJID idNext	= pTask->GetInt(TASKDATA_IDNEXTFAIL);
		if (idNext != ID_NONE)
		{
			GameAction()->ProcessAction(idNext, this, pNpc ? pNpc->QueryRole() : NULL, NULL, pszAccept);
			return true;
		}

		this->SendSysMsg(STR_UNQUALIFIED);
		return false;
	}

	OBJID idNext	= pTask->GetInt(TASKDATA_IDNEXT);
	if (idNext != ID_NONE)
		GameAction()->ProcessAction(idNext, this, pNpc ? pNpc->QueryRole() : NULL, NULL, pszAccept);

	return true;
}

int CUser::PushTaskID(OBJID idTask, OBJID idIter)
{
	if(idTask != ID_NONE && m_setTaskID.size() < MAX_MENUTASKSIZE)
	{
		m_setTaskID.push_back(idTask);
		m_setIterID.push_back(idIter);
		return m_setTaskID.size()-1;
	}
	return INDEX_NONE;
}

bool CUser::ProcessTask(int idx, LPCTSTR pszAccept)
{
	if(m_idTaskNpc == ID_NONE)
		return false;
	CNpc* pNpc = NULL;
	if(!GetMap()->QueryObj(GetPosX(), GetPosY(), OBJ_NPC, m_idTaskNpc, IPP_OF(pNpc)))
	{
		return false;
	}
	CHECKF(pNpc);

	OBJID	idTask = GetTaskID(idx);
	if (idTask == ID_NONE)
		return false;
	SetIterID(idx);
	ClearTaskID();

	CTaskData* pTask = TaskSet()->GetObj(idTask);
	IF_NOT(pTask)
	{
		LOGERROR("Don't find ACTION ID in menu: %d", idTask);
		return false;
	}

	if (!this->TestTask(pTask))
	{
		OBJID idNext	= pTask->GetInt(TASKDATA_IDNEXTFAIL);
		if (idNext != ID_NONE)
		{
			GameAction()->ProcessAction(idNext, this, pNpc->QueryRole(), NULL, pszAccept);
			return true;
		}

		this->SendSysMsg(STR_UNQUALIFIED);
		return false;
	}

	OBJID idNext	= pTask->GetInt(TASKDATA_IDNEXT);
	if (idNext != ID_NONE)
		GameAction()->ProcessAction(idNext, this, pNpc->QueryRole(), NULL, pszAccept);

	return true;
}

void CUser::AddTaskMask		(int idx)
{
	IF_NOT (idx >= 0 && idx < 32)
		return;

	DWORD dwMask = m_data.GetTaskMask()|(1<<idx);
	m_data.SetTaskMask(dwMask);
}

void CUser::ClrTaskMask		(int idx)
{
	IF_NOT (idx >= 0 && idx < 32)
		return;

	DWORD dwMask = m_data.GetTaskMask();
	dwMask	&= ~(1<<idx);
	m_data.SetTaskMask(dwMask);
}

bool CUser::ChkTaskMask		(int idx)
{
	IF_NOT (idx >= 0 && idx < 32)
		return false;

	return (m_data.GetTaskMask() & (1<<idx)) != 0;
}

const int	DOUBLEEXP_HOUR			= 60*60;
const int	DOUBLEEXP_MAX_DAY		= 2;
const int	DOUBLEEXP_MAX_STORED	= 10;
const int	DOUBLEEXP_MAX_STARTED	= 2;
const OBJID	DOUBLEEXP_TASK_STORED	= 900001;
const OBJID	DOUBLEEXP_TASK_STARTED	= 900002;

int CUser::GetDoubleExpData(OBJID idTask, int idx)
{
	if (!m_pTaskDetail)
		return 0;

	CTaskDetailData* pData = m_pTaskDetail->QueryData(GetID(), idTask);
	if (!pData)
		return 0;
	return pData->GetInt((TASKDETAILDATA)idx);
}

void CUser::SetDoubleExpData(OBJID idTask, int idx, int nData)
{
	CHECK(m_pTaskDetail);

	CTaskDetailData* pData = m_pTaskDetail->QueryData(GetID(), idTask);
	if (!pData)
	{
		ST_TASKDETAILDATA info;
		info.idUser			= GetID();
		info.idTask			= idTask;
		info.nTaskPhase		= 0;
		info.nCompleteNum	= 0;
		if (!m_pTaskDetail->CreateNewTaskDetailData(&info))
			return;
		pData = m_pTaskDetail->QueryData(GetID(), idTask);
		CHECK(pData);
		pData->SetInt(TASKDETAILDATA_TASKBEGINTIME, 0);
	}
	pData->SetInt((TASKDETAILDATA)idx, nData, true);
}

int CUser::GetDoubleExpSecs()
{
	int nLeft = GetDoubleExpData(DOUBLEEXP_TASK_STARTED, TASKDETAILDATA_TASKBEGINTIME) - (int)time(NULL);
	return __max(0, nLeft);
}

int CUser::GetDoubleExpStored()
{
	return GetDoubleExpData(DOUBLEEXP_TASK_STORED, TASKDETAILDATA_TASKPHASE);
}

bool CUser::StartDoubleExp()
{
	int nStored	= GetDoubleExpStored();
	int nLeft	= GetDoubleExpSecs();
	if (nStored <= 0 || nLeft + DOUBLEEXP_HOUR > DOUBLEEXP_MAX_STARTED*DOUBLEEXP_HOUR)
		return false;

	SetDoubleExpData(DOUBLEEXP_TASK_STARTED, TASKDETAILDATA_TASKBEGINTIME, (int)time(NULL) + nLeft + DOUBLEEXP_HOUR);
	if (GetDoubleExpSecs() <= nLeft)
		return false;
	SetDoubleExpData(DOUBLEEXP_TASK_STORED, TASKDETAILDATA_TASKPHASE, nStored-1);

	CMsgUserAttrib msg;
	IF_OK(msg.Create(GetID(), _USERATTRIB_QUESTSECS, GetDoubleExpSecs()))
		SendMsg(&msg);
	return true;
}

void CUser::ProcDoubleExp()
{
	if (!m_tDoubleExp.IsActive())
	{
		m_tDoubleExp.Startup(DOUBLEEXP_HOUR);
		return;
	}
	if (!m_tDoubleExp.ToNextTime())
		return;

	int nToday = 0;
	if (GetDoubleExpData(DOUBLEEXP_TASK_STORED, TASKDETAILDATA_TASKBEGINTIME) == ::DateStamp())
		nToday = GetDoubleExpData(DOUBLEEXP_TASK_STORED, TASKDETAILDATA_TASKCOMPLETENUM);
	int nStored = GetDoubleExpStored();
	if (nToday >= DOUBLEEXP_MAX_DAY || nStored >= DOUBLEEXP_MAX_STORED)
		return;

	SetDoubleExpData(DOUBLEEXP_TASK_STORED, TASKDETAILDATA_TASKBEGINTIME, ::DateStamp());
	SetDoubleExpData(DOUBLEEXP_TASK_STORED, TASKDETAILDATA_TASKCOMPLETENUM, nToday+1);
	SetDoubleExpData(DOUBLEEXP_TASK_STORED, TASKDETAILDATA_TASKPHASE, nStored+1);
}

bool CUser::ChooseSynEmblem(int nEmblem)
{
	const int SYNEMBLEM_AMOUNT = 50;
	if (nEmblem < 1 || nEmblem > SYNEMBLEM_AMOUNT || GetSynID() != ID_NONE)
		return false;
	m_nSynEmblem = 100 + nEmblem;
	return true;
}

int CUser::GetMantleTypeID()
{
	const int MANTLE_BASE = 999000;
	CSyndicate* pSyn = GetSyndicate();
	if (pSyn)
		pSyn = pSyn->GetMasterSyn();
	if (pSyn && pSyn->GetInt(SYNDATA_MANTLE_FALG) > 0)
		return MANTLE_BASE + pSyn->GetInt(SYNDATA_MANTLE_FALG);
	if (m_pMantle)
		return m_pMantle->GetInt(ITEMDATA_TYPE);
	return ID_NONE;
}
