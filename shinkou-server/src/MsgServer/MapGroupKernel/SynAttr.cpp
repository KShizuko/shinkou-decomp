#include "allmsg.h"
#include "common.h"
#include "SynAttr.h"
#include "MapGroup.h"
#include "AutoPtr.h"

const int	MINI_SUB_SYN			= 20;

MYHEAP_IMPLEMENTATION(CSynAttr,s_heap)
char	szSynAttrTable[]	= _TBL_SYNATTR;
CSynAttr::CSynAttr()
{
	m_pData	= NULL;
	m_nProfferInc=0;
}

CSynAttr::~CSynAttr()
{
	SaveInfo();
	if(m_pData)
		m_pData->Release();
}

CSynAttr* CSynAttr::CreateNew(PROCESS_ID idProcess, CUser* pUser)
{
	CSynAttr* pSynAttr = new CSynAttr;
	CHECKF(pSynAttr);

	pSynAttr->m_idProcess	= idProcess;
	pSynAttr->m_pUser		= pUser;

	return pSynAttr;
}

bool CSynAttr::Create()
{
	CHECKF(CMapGroup::IsValidMapGroupProcessID(m_idProcess));
	CHECKF(!m_pData);
	CHECKF(m_pUser);

	m_pData	= CSynAttrData::CreateNew();
	CHECKF(m_pData);

	if(!m_pData->Create(m_pUser->GetID(), Database()))
	{
		SAFE_RELEASE (m_pData);
		return true;
	}

	if(SynManager()->QuerySyndicate(GetSynID()) == NULL)
	{
		SAFE_RELEASE (m_pData);
		return true;
	}

	return true;
}

bool CSynAttr::SendInfoToClient()
{
	SynAttrInfoStruct	info;
	GetInfo(&info);

	CSyndicate* pSyn = SynManager()->QuerySyndicate(GetSynID());
	if (pSyn)
		pSyn = pSyn->GetMasterSyn();

	CMsgSynAttrInfo msg;
	IF_OK(msg.Create(&info, pSyn))
		m_pUser->SendMsg(&msg);

	return true;
}

bool CSynAttr::SaveInfo()
{
	if(m_pData)
		return m_pData->Update();
	return true;
}

bool CSynAttr::GetInfo(SynAttrInfoStruct* pInfo)
{
	CHECKF(pInfo);

	memset(pInfo, 0, sizeof(SynAttrInfoStruct));
	pInfo->id			= m_pUser->GetID();
	if(m_pData)
	{
		pInfo->idSyn		= m_pData->GetInt(SYNATTRDATA_SYNID);
		pInfo->ucRank		= m_pData->GetInt(SYNATTRDATA_RANK);
		pInfo->ucRankShow	= GetSynRankShow();
		pInfo->nProffer		= m_pData->GetInt(SYNATTRDATA_PROFFER);
		pInfo->nProfferInc	= m_pData->GetInt(SYNATTRDATA_PROFFERINC);
		CSyndicate* pSyn = SynManager()->QuerySyndicate(GetSynID());
		if(pSyn)
			pSyn = pSyn->GetMasterSyn();
		pInfo->usMantle		= pSyn ? pSyn->GetInt(SYNDATA_MANTLE_FALG) : 0;
		pInfo->ucLevel		= m_pData->GetInt(SYNATTRDATA_MEMBERLEVEL);

	}

	return true;
}

bool CSynAttr::AppendSynAttr(SynAttrInfoStruct* pInfo)
{
	CHECKF(!m_pData);
	if(pInfo->idSyn != ID_NONE)
	{
		m_pData = CSynAttrData::CreateNew();
		CHECKF(m_pData);
		IF_NOT(m_pData->Create(GameDataDefault()->GetSynAttrData(), pInfo->id))
			return false;

		m_pData->SetInt(SYNATTRDATA_SYNID, pInfo->idSyn);
		m_pData->SetInt(SYNATTRDATA_RANK, pInfo->ucRank);
		m_pData->SetInt(SYNATTRDATA_PROFFER, pInfo->nProffer);
		m_pData->SetInt(SYNATTRDATA_PROFFERINC, pInfo->nProfferInc);
		m_pData->SetInt(SYNATTRDATA_MEMBERLEVEL, pInfo->ucLevel);
		m_pData->ClearUpdateFlags();
	}

	return true;
}

bool CSynAttr::CreateSyndicate(LPCTSTR szName, int nLevel, int nMoney, int nMoneyLeave)
{
	CHECKF(!m_pData);

	if(m_pUser->GetLev() < nLevel)
	{
		m_pUser->SendSysMsg(STR_NOT_ENOUGH_LEV, nLevel);
		return false;
	}

	if(m_pUser->GetMoney() < nMoney)
	{
		m_pUser->SendSysMsg(STR_NOT_ENOUGH_MONEY, nMoney);
		return false;
	}

	CreateSyndicateInfo	info;
	info.idSyn	= ID_NONE;
	SafeCopy(info.szName, szName, _MAX_NAMESIZE);
	SafeCopy(info.szTenet, DEFAULT_TENET, MAX_TENETSIZE);
	SafeCopy(info.szLeaderTitle, DEFAULT_LEADERTITLE, _MAX_NAMESIZE);
	SafeCopy(info.szMemberTitle, DEFAULT_MEMBERTITLE, _MAX_NAMESIZE);
	info.idLeader	= m_pUser->GetID();
	SafeCopy(info.szLeader, m_pUser->GetName(), _MAX_NAMESIZE);
	info.nMoney		= nMoneyLeave;
	info.idFealty	= ID_NONE;
	info.nMantle	= m_pUser->GetSynEmblem();
	info.nSynFlag	= 0;

	OBJID idSyn = SynManager()->QueryModify()->CreateSyndicate(&info);
	if(idSyn == ID_NONE)
	{
		m_pUser->SendSysMsg(STR_FORBIDDEN_GUILD_NAME);
		return false;
	}

	if(!JoinSyn(idSyn, RANK_LEADER, nMoneyLeave))
	{
		::GmLogSave("错误：玩家[%s]创帮成功，但无法创建帮主记录!", m_pUser->GetName());
		LOGERROR("错误：玩家[%s]创帮成功，但无法创建帮主记录!", m_pUser->GetName());
	}
	CHECKF(m_pData);
	m_pUser->SpendMoney(nMoney, SYNCHRO_TRUE);

	return true;
}

bool CSynAttr::ChangeLeader(LPCTSTR szSyn, int nLevel)
{
	CHECKF(m_pData);

	if(m_pUser->GetLev() < nLevel)
	{
		m_pUser->SendSysMsg(STR_NOT_ENOUGH_LEV, nLevel);
		return false;
	}

	CSyndicate* pSyn = SynManager()->QuerySyndicate(GetSynID());
	CHECKF(pSyn);

	CSyndicate* pTargetSyn = SynManager()->QuerySynByName(szSyn);
	if(!pTargetSyn)
	{
		m_pUser->SendSysMsg(STR_GUILD_INEXIST);
		return false;
	}

	OBJID idOldLeader = pTargetSyn->GetInt(SYNDATA_LEADERID);

	CUser * pUser = UserManager()->GetUser(idOldLeader);
	pSyn->QueryModify()->Demise(idOldLeader, pUser ? pUser->QuerySynAttr()->GetSynMemberLevel() : 0,m_pUser->GetID(), m_pUser->GetName(),m_pUser->QuerySynAttr()->GetSynMemberLevel(), GetSynID(), true);

	return true;
}

bool CSynAttr::DestroySyndicate()
{
	CHECKF(m_pData);
	CHECKF(GetInt(SYNATTRDATA_RANK) == RANK_LEADER);

	SynManager()->QueryModify()->DestroySyndicate(GetSynID());
	return true;
}

bool CSynAttr::JoinSyn(OBJID idSyn, int nRank, int nProffer)
{
	CHECKF(!m_pData);

	m_pData	= CSynAttrData::CreateNew();
	CHECKF(m_pData);
	IF_NOT(m_pData->Create(GameDataDefault()->GetSynAttrData(), m_pUser->GetID()))
	{
		m_pData->Release();
		m_pData = NULL;
		return false;
	}
	m_pData->SetInt(SYNATTRDATA_ID, m_pUser->GetID());
	m_pData->SetInt(SYNATTRDATA_SYNID, idSyn);
	m_pData->SetInt(SYNATTRDATA_RANK, nRank);
	m_pData->SetInt(SYNATTRDATA_PROFFER, nProffer);
	m_pData->SetInt(SYNATTRDATA_PROFFERINC, nProffer);

	m_pData->SetInt(SYNATTRDATA_TIMEONLINE, 0);
	time_t tm = time(NULL);
	m_pData->SetInt(SYNATTRDATA_TIMEDETECTED, (int)tm);

	if(m_pData->InsertRecord() != m_pUser->GetID())
	{
		m_pData->SetInt(SYNATTRDATA_SYNID, idSyn);
		m_pData->SetInt(SYNATTRDATA_RANK, nRank);
		m_pData->SetInt(SYNATTRDATA_PROFFER, nProffer);
		m_pData->SetInt(SYNATTRDATA_PROFFERINC, nProffer);
		m_pData->Update();
	}

	CSyndicate* pSyn = SynManager()->QuerySyndicate(GetSynID());
	if(pSyn)
	{
		pSyn->QueryModify()->AddData(SYNDATA_AMOUNT, 1);
	}

	AddMemberList(idSyn, m_pUser->GetName(), m_pUser->GetLev());

	SynchroInfo(true);
	if(pSyn)
		pSyn->SendInfoToClient(m_pUser);
	return true;
}

bool CSynAttr::AddMemberList(OBJID idSyn, LPCTSTR szName, int nLevel, int nRank)
{
	MESSAGESTR	buf;
	SynFuncInfo0*	pInfo = (SynFuncInfo0*)&buf;
	pInfo->idSyn		= idSyn;
	pInfo->nRank		= nRank != RANK_NONE ? nRank : this->GetSynRank();
	pInfo->nSynMemberLevel = this->GetSynMemberLevel();
	pInfo->ucFuncType	= SYNFUNC_ADD_MEMBER;
	SafeCopy(pInfo->StrParam, szName, _MAX_NAMESIZE);
	pInfo->ucSaveFlag		= true;
	pInfo->nSize		= sizeof(SynFuncInfo0) + _MAX_NAMESIZE;
	MapGroup(PID)->QuerySynMessage()->ChangeSyndicate(pInfo);

	return true;
}

void CSynAttr::UpLevel(int nLevel)
{
	CHECK(GetSynID());

	MESSAGESTR	buf;
	SynFuncInfo0*	pInfo = (SynFuncInfo0*)&buf;
	pInfo->idSyn		= GetSynID();
	pInfo->ucFuncType	= SYNFUNC_UP_LEVEL;
	pInfo->IntParam[0]	= m_pUser->GetLev();
	SafeCopy((char*)&pInfo->IntParam[1], m_pUser->GetName(), _MAX_NAMESIZE);
	pInfo->ucSaveFlag		= true;
	pInfo->nSize		= sizeof(SynFuncInfo0) + sizeof(int) + _MAX_NAMESIZE;
	MapGroup(PID)->QuerySynMessage()->ChangeSyndicate(pInfo);
}

void CSynAttr::SynchroInfo(BOOL bAnnounce)
{
	SynAttrInfoStruct	info;
	GetInfo(&info);
	CSyndicate* pSyn = SynManager()->QuerySyndicate(GetSynID());
	CMsgSynAttrInfo msg;
	IF_OK(msg.Create(&info, pSyn))
		m_pUser->SendMsg(&msg);

	CMsgPlayer msgPlayer;
	IF_OK(msgPlayer.Create(m_pUser->QueryRole()))
		m_pUser->BroadcastRoomMsg(&msgPlayer, INCLUDE_SELF);
	
	if(bAnnounce)
	{
		LPCTSTR pAnnounce = "";
		if(pSyn)
		{
			CSyndicate* pMaster = pSyn->GetMasterSyn();
			ASSERT(pMaster);
			pAnnounce = pMaster->GetStr(SYNDATA_ANNOUNCE);
		}
		m_pUser->SendSysMsg(_TXTATR_SYNANNOUNCE, "%s", pAnnounce);
	}
}

bool CSynAttr::LeaveSyn(bool bKickout, bool bDeleteRecord, bool bSynchro)
{
	CHECKF(m_pData);

	OBJID idOldSyn = GetSynID();

	if(bDeleteRecord)
		m_pData->DeleteRecord();
	m_pData->Release();
	m_pData	= NULL;

	if(bSynchro)
	{
		CSyndicate* pSyn = SynManager()->QuerySyndicate(idOldSyn);
		IF_OK(pSyn && pSyn->GetInt(SYNDATA_AMOUNT) > 0)
		{
			pSyn->QueryModify()->AddData(SYNDATA_AMOUNT, -1);
		}

		DelMemberList(idOldSyn, m_pUser->GetName());
		SynchroInfo();
	}

	return true;
}

bool CSynAttr::DelMemberList(OBJID idOldSyn, LPCTSTR szName)
{
	MESSAGESTR	buf;
	SynFuncInfo0*	pInfo = (SynFuncInfo0*)&buf;
	pInfo->idSyn		= idOldSyn;
	pInfo->nRank		= this->GetSynRank();
	pInfo->nSynMemberLevel = this->GetSynMemberLevel();

	pInfo->ucFuncType	= SYNFUNC_DEL_MEMBER;
	SafeCopy(pInfo->StrParam, szName, _MAX_NAMESIZE);
	pInfo->ucSaveFlag		= true;
	pInfo->nSize		= sizeof(SynFuncInfo0) + _MAX_NAMESIZE;
	MapGroup(PID)->QuerySynMessage()->ChangeSyndicate(pInfo);

	return true;
}

bool CSynAttr::DonateMoney(int nMoney)
{
	if(!m_pData)
		return false;

	if(nMoney <= 0)
		return false;

	CSynPtr pSyn = SynManager()->QuerySyndicate(GetSynID());
	if(!pSyn)
		return false;
	pSyn = pSyn->GetMasterSyn();
	CHECKF(pSyn);

	if(m_pUser->GetMoney() < nMoney)
	{
		m_pUser->SendSysMsg(STR_NOT_SO_MUCH_MONEY);
		return false;
	}

	if(pSyn->QueryModify()->AddData(SYNDATA_MONEY, nMoney))
	{
		m_pUser->SpendMoney(nMoney, SYNCHRO_TRUE);
		AddProffer(nMoney);

		MSGBUF szMsg;
		sprintf(szMsg, STR_DONATE_ssd, m_pUser->GetName(), nMoney);
		CMsgTalk	msg;
		IF_OK (msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xFFFFFF, _TXTATR_SYNDICATE))
			pSyn->BroadcastSynMsg(&msg);

		if(nMoney >= CHANGELEADER_MONEY)
			ChangeLeader();

		SynchroInfo();
		return true;
	}

	return false;
}

bool CSynAttr::AddProffer(int nData)
{
	CHECKF(m_pData && nData > 0);

	int	nProffer = ::AddToTop(m_pData->GetInt(SYNATTRDATA_PROFFER), nData, SYNPROFFER_LIMIT);
	m_pData->SetInt(SYNATTRDATA_PROFFER, nProffer);

	nProffer = ::AddToTop(m_pData->GetInt(SYNATTRDATA_PROFFERINC), nData, SYNPROFFER_LIMIT);
	m_pData->SetInt(SYNATTRDATA_PROFFERINC, nProffer);

	m_nProfferInc += nData;
	if(m_nProfferInc>=200)
	{
		AddProfferToLeader(m_nProfferInc);
		m_nProfferInc =0;
	}
	CMsgUserAttrib	msg;
	IF_OK(msg.Create(m_pUser->GetID(), _USERATTRIB_PROFFER, nProffer))
		m_pUser->SendMsg(&msg);
	return true;
}

bool CSynAttr::DecProffer(int nData)
{
	CHECKF(m_pData && nData > 0);

	int	nProffer = __max(0, (int)m_pData->GetInt(SYNATTRDATA_PROFFER) - nData);
	m_pData->SetInt(SYNATTRDATA_PROFFER, nProffer);

	CMsgUserAttrib	msg;
	IF_OK(msg.Create(m_pUser->GetID(), _USERATTRIB_PROFFER, nProffer))
		m_pUser->SendMsg(&msg);

	return true;
}

void CSynAttr::SetProffer(int nData)
{
	CHECK (m_pData && nData > 0);
	nData = __min(nData, SYNPROFFER_LIMIT);

	m_pData->SetInt(SYNATTRDATA_PROFFER, nData);

	CMsgUserAttrib	msg;
	IF_OK(msg.Create(m_pUser->GetID(), _USERATTRIB_PROFFER, nData))
		m_pUser->SendMsg(&msg);
}

bool CSynAttr::ChangeLeader()
{
	CHECKF(m_pData);

	CSynPtr pSyn = SynManager()->QuerySyndicate(GetSynID());
	CHECKF(pSyn);

	OBJID idOldLeader = pSyn->GetInt(SYNDATA_LEADERID);
	if(UserManager()->GetUser(idOldLeader))
		return false;

	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT * FROM %s WHERE rank=%d && syn_id=%u", _TBL_SYNATTR, RANK_LEADER, pSyn->GetID());
	IRecordset* pRes = Database()->CreateNewRecordset(szSQL);
	if(pRes)
	{
		IF_NOT_(pRes->RecordCount() <= 1 && pRes->LoadDWord("id") == idOldLeader)
		{
			pRes->Release();
			return false;
		}
		sprintf(szSQL, "SELECT * FROM %s WHERE id=%u", _TBL_USER, idOldLeader);
		IRecordset* pUserRes = Database()->CreateNewRecordset(szSQL);
		if(pUserRes)
		{
			int nLastLogin = pUserRes->LoadDWord("last_login");
			pUserRes->Release();

			if(::DateStamp() <= ::DateStampPass(nLastLogin, CHANGELEADER_DAYS))
			{
				pRes->Release();
				return false;
			}

			pRes->SetInt(SYNATTRDATA_RANK, RANK_NEWBIE);
			pRes->UpdateRecord();
		}

		pRes->Release();
	}

	MSGBUF	szMsg;
	sprintf(szMsg, STR_SYN_LEADER_LOSE_uss, pSyn->GetID(), pSyn->GetStr(SYNDATA_NAME), m_pUser->GetName());
	::GmLogSave("%s", szMsg);
	LOGMSG("%s", szMsg);

	sprintf(szSQL, "SELECT * FROM %s WHERE rank=%d && syn_id=%u", _TBL_SYNATTR, RANK_LEADER, pSyn->GetID());
	IRecordset* pTempRes = Database()->CreateNewRecordset(szSQL);
	if(pTempRes)
	{
		pTempRes->Release();
		return false;
	}
	CUser * pUser = UserManager()->GetUser(idOldLeader);
	pSyn->QueryModify()->Demise(idOldLeader, pUser ? pUser->QuerySynAttr()->GetSynMemberLevel() : 0,m_pUser->GetID(), m_pUser->GetName(),m_pUser->QuerySynAttr()->GetSynMemberLevel(), GetSynID(), true);

	return true;
}

bool CSynAttr::SetRank(int nRank, bool bLeader)
{
	CHECKF(nRank != RANK_LEADER && m_pData->GetInt(SYNATTRDATA_RANK) != RANK_LEADER || bLeader);

	m_pData->SetInt(SYNATTRDATA_RANK, nRank);
	m_pData->Update();

	SynchroInfo();
	return true;
}

bool CSynAttr::SetIdRank(OBJID idSyn, int nRank, bool bSynchro)
{
	CHECKF(m_pData);
	m_pData->SetInt(SYNATTRDATA_SYNID, idSyn);
	m_pData->SetInt(SYNATTRDATA_RANK, nRank);
	m_pData->Update();

	if(bSynchro)
		SynchroInfo();
	return true;
}

int CSynAttr::GetAssistantCount()
{
	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT COUNT(*) FROM %s as s LEFT JOIN %s AS u ON u.id=s.id WHERE s.syn_id=%u && s.rank=%d && u.id IS NOT NULL", _TBL_SYNATTR, _TBL_USER, GetSynID(), RANK_SUBLEADER);
	CAutoPtr<IRecordset> pStatRes = Database()->CreateNewRecordset(szSQL);
	IF_OK(pStatRes)
		return pStatRes->GetInt(0);

	ASSERT(!"GetAssistantCount");
	return MAX_ASSISTANTSIZE;
}

bool CSynAttr::KickoutMember(LPCTSTR szTarget)
{
	CHECKF(szTarget);

	OBJID idSyn = GetSynID();

	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT id FROM %s WHERE name='%s' LIMIT 1", _TBL_USER, CDbText(szTarget).Str());
	IRecordset* pRes = Database()->CreateNewRecordset(szSQL);
	if(!pRes)
		return false;
	OBJID idUser = pRes->GetInt(0);
	pRes->Release();

	sprintf(szSQL, "SELECT id FROM %s WHERE id=%u && syn_id=%u && rank!=%u LIMIT 1", _TBL_SYNATTR, idUser, idSyn, RANK_LEADER);
	pRes = Database()->CreateNewRecordset(szSQL);
	if(!pRes)
		return false;
	pRes->Release();

	sprintf(szSQL, "DELETE FROM %s WHERE id=%u && syn_id=%u && rank!=%u LIMIT 1", _TBL_SYNATTR, idUser, idSyn, RANK_LEADER);
	Database()->ExecuteSQL(szSQL);

	char	buf[1024];
	REMOTE_CALL0* pInfo = (REMOTE_CALL0*)&buf;
	pInfo->idUser		= idUser;
	pInfo->ucFuncType	= REMOTE_CALL_LEAVE_SYN;
	pInfo->IntParam[0]	= GetSynID();
	SafeCopy((char*)&pInfo->IntParam[1], m_pUser->GetName(), _MAX_NAMESIZE);
	pInfo->nSize		= sizeof(REMOTE_CALL0) + sizeof(int) + _MAX_NAMESIZE;
	MapGroup(PID)->QueryIntraMsg()->RemoteCall(pInfo);

	OBJID	idOldSyn = GetSynID();
	{
		CSyndicate* pSyn = SynManager()->QuerySyndicate(idOldSyn);
		IF_OK(pSyn && pSyn->GetInt(SYNDATA_AMOUNT) > 0)
		{
			pSyn->QueryModify()->AddData(SYNDATA_AMOUNT, -1);
		}
	}
	DelMemberList(idOldSyn, szTarget);
	return true;
}

DWORD CSynAttr::GetSynRankShow		()
{
	if(GetSynID() != ID_NONE)
	{
		int nRankShow = m_pData->GetInt(SYNATTRDATA_RANK);
		if(nRankShow > 50)
		{
			CSynPtr pSyn = SynManager()->QuerySyndicate(GetSynID());
			while (pSyn && pSyn->GetInt(SYNDATA_FEALTY) != ID_NONE)
			{
				nRankShow	-= RANK_SUB;
				pSyn = SynManager()->QuerySyndicate(pSyn->GetInt(SYNDATA_FEALTY));
			}
		}
		return nRankShow;
	}
	return RANK_NONE;
}

LPCTSTR CSynAttr::GetRankTitle()
{
	switch(GetSynRankShow())
	{
	case	100:
		return STR_SYNDICATE_LEADER;
		break;
	case	90:
		return STR_SYNDICATE_LEADER2;
		break;
	case	80:
		return STR_SYNDICATE_LEADER3;
		break;
	case	70:
		return STR_SYNDICATE_LEADER4;
		break;
	case	60:
		return STR_SYNDICATE_LEADER5;
		break;
	case	50:
		return STR_SYNDICATE_MEMBER;
		break;
	}
	return STR_ERROR;
}

bool CSynAttr::ChangeSyn(CSyndicate *pSyn, CSyndicate *pTarget)
{
	CHECKF(pSyn && pTarget);
	CHECKF(m_pData->GetInt(SYNATTRDATA_RANK) != RANK_LEADER);

	if(pSyn->GetMasterSynID() != pTarget->GetMasterSynID())
		return false;

	pSyn->QueryModify()->AddData(SYNDATA_AMOUNT, -1);
	DelMemberList(pSyn->GetID(), m_pUser->GetName());

	pTarget->QueryModify()->AddData(SYNDATA_AMOUNT, 1);
	AddMemberList(pTarget->GetID(), m_pUser->GetName(), m_pUser->GetLev());

	this->SetIdRank(pTarget->GetID(), RANK_NEWBIE);
	m_pData->SetInt(SYNATTRDATA_TIMEONLINE, 0);
	time_t tm = time(NULL);
	m_pData->SetInt(SYNATTRDATA_TIMEDETECTED, (int)tm);

	return true;
}

CSyndicate* CSynAttr::QuerySyndicate()
{
	if(GetSynID() == ID_NONE)
		return NULL;

	if(m_linkSyn && m_linkSyn->GetID() == GetSynID())
		return m_linkSyn;

	CSyndicate* pSyn = SynManager()->QuerySyndicate(GetSynID());
	if(pSyn)
	{
		m_linkSyn	= pSyn->QueryLink();
	}

	return m_linkSyn;
}

unsigned int CSynAttr::GetTimeOnline()
{
	DEBUG_TRY

	if(m_pData) 
		return m_pData->GetInt(SYNATTRDATA_TIMEONLINE); 

	DEBUG_CATCH(" CSynAttr::GetTimeOnline()")

	return ID_NONE; 
}
void CSynAttr::IncTimeOnline(unsigned short usTimeInc)
{
	DEBUG_TRY

	unsigned int uiTimeOnline = GetTimeOnline();

	if( uiTimeOnline >= TIMEONLINE_FIRSTJOIN )
		return ;

	unsigned int uiTimeSum = uiTimeOnline + usTimeInc;

	m_pData->SetInt(SYNATTRDATA_TIMEONLINE,uiTimeSum);
	m_pData->Update();

	DetectIsBetrySyn();

	DEBUG_CATCH("void CSynAttr::IncTimeOnline(UINT8 uiTimeInc)")

}
bool CSynAttr::DetectIsBetrySyn()
{   
	DEBUG_TRY

	int nTimeDetected = m_pData->GetInt(SYNATTRDATA_TIMEDETECTED);
	time_t tDetected = (time_t) nTimeDetected;
	tm*	pTmDetected	= localtime(&tDetected);
	
	tm	tmE;	
	memset(&tmE, 0, sizeof(tm));	
	tmE =*pTmDetected;

	tmE.tm_mon += 2;

	time_t	tE	= mktime(&tmE);

	time_t tCurTime = time(NULL);
	
	if(tCurTime >= tE)
	{	
		unsigned int uiTimeOnline = m_pData->GetInt(SYNATTRDATA_TIMEONLINE);

		if (m_pUser->GetSynRank()==RANK_RESERVED)
		{
			if(uiTimeOnline < TIMEONLINE_FIRSTJOIN)
			{
				this->Betray();
				return true;
			}
			else
			{
				m_pData->SetInt(SYNATTRDATA_TIMEONLINE,0);
				m_pData->SetInt(SYNATTRDATA_TIMEDETECTED,tCurTime);
				m_pData->Update();
				return false;
			}
		}
		else
		{
			if(uiTimeOnline < TIMEONLINE_FIRSTJOIN/2)
			{				
				this->Betray();
				return true;
			}
			else
			{
				m_pData->SetInt(SYNATTRDATA_TIMEONLINE,0);
				m_pData->SetInt(SYNATTRDATA_TIMEDETECTED,tCurTime);
				m_pData->Update();
				return false;
			}
		}
	
	}

	DEBUG_CATCH("bool CSynAttr::IsFullTimeOnline(int iMonth, int iDay)")

	return true;

}
void CSynAttr::Betray()
{
	DEBUG_TRY

	if (m_pUser->GetSynRank()==RANK_RESERVED)
	{
		OBJID idOldSyn = GetSynID();
		if(m_pData)
		{
			m_pData->DeleteRecord();
			m_pData->Release();
			m_pData	= NULL;
		}
		else
			return;
		DelMemberList(idOldSyn, m_pUser->GetName());	
		
	}

	int  nDecProffer =0 ;
	
	switch(m_pUser->GetSynRank()) {
	case RANK_NEWBIE:
		{
			nDecProffer = 200;
			this->DecProffer(nDecProffer);			
			this->SetRank(RANK_NEWBIE);

		}
		break;			
	case RANK_SUBLEADER:
		{
			nDecProffer = 200;
			this->DecProffer(nDecProffer);
			this->SetRank(RANK_NEWBIE);
		}
		break;
	case RANK_TEAMLEADER:
		{
			nDecProffer = 500;
			this->DecProffer(nDecProffer);
			this->SetRank(RANK_NEWBIE);
		}
		break;
	default:
		break;
	}

	SynchroInfo();

	DEBUG_CATCH("void CSynAttr::Betray()")
}

void CSynAttr::ResetSynProfferInc()
{
	m_pData->SetInt(SYNATTRDATA_PROFFERINC, 0);
}

static int	PROFFER_TIME_DIV[]	= {10, 20, 40};
void CSynAttr::AddProfferToLeader(int nProffer)
{
	int nTime = 0;

	CSyndicate* pSyn = QuerySyndicate();
	if (pSyn)
	{
		CUser* pUser = NULL;

		if (pSyn->GetInt(SYNDATA_LEADERID) != ID_NONE
			&& pSyn->GetInt(SYNDATA_LEADERID) != m_pUser->GetID())
		{
			CUser* pUser = UserManager()->GetUser(pSyn->GetInt(SYNDATA_LEADERID));
			if (pUser && pUser->QuerySynAttr())
			{
				CHECK(nTime<3);
				int nAddProffer = nProffer/PROFFER_TIME_DIV[nTime];
				pUser->QuerySynAttr()->AddProffer(nAddProffer);
			}
			++nTime;
		}

		while (!pSyn->IsMasterSyn())
		{
			pSyn = SynManager()->QuerySyndicate(pSyn->GetInt(SYNDATA_FEALTY));
			if (pSyn && pSyn->GetInt(SYNDATA_LEADERID) != ID_NONE)
			{
				pUser = UserManager()->GetUser(pSyn->GetInt(SYNDATA_LEADERID));
				if (pUser)
				{
					CHECK(nTime<3);
					int nAddProffer = nProffer/PROFFER_TIME_DIV[nTime];
					pUser->QuerySynAttr()->AddProffer(nAddProffer);
				}
				++nTime;
			}
		}
	}
}

bool CSynAttr::SetSynMemberLevel(int nLevel)
{
	if(m_pData)
	{
		m_pData->SetInt(SYNATTRDATA_MEMBERLEVEL,nLevel); 
		return true;
	}
	return false;
}

int CSynAttr::GetSynMemberLevel()
{
	if(m_pData)
		return m_pData->GetInt(SYNATTRDATA_MEMBERLEVEL);
	return -1;
}

bool CSynAttr::CreateSubSubSyn(LPCTSTR szName, int nLevel,int nProffer, int nMoney, int nMoneyLeave)
{
	return true;
}

void CSynAttr::UpdateMemberList()
{
	CHECK(m_pData);
	DelMemberList(GetSynID(), m_pUser->GetName());
	AddMemberList(GetSynID(), m_pUser->GetName(), m_pUser->GetLev());
}

OBJID CSynAttr::CreateEscort(CSyndicate* pMaster, const char* pszName)
{
	CHECKF(m_pData && pMaster && pszName);

	CreateSyndicateInfo	info;
	memset(&info, 0, sizeof(info));
	info.idSyn	= ID_NONE;
	SafeCopy(info.szName, pszName, _MAX_NAMESIZE);
	SafeCopy(info.szTenet, DEFAULT_TENET, MAX_TENETSIZE);
	SafeCopy(info.szLeaderTitle, DEFAULT_LEADERTITLE, _MAX_NAMESIZE);
	SafeCopy(info.szMemberTitle, DEFAULT_MEMBERTITLE, _MAX_NAMESIZE);
	info.idLeader	= m_pUser->GetID();
	SafeCopy(info.szLeader, m_pUser->GetName(), _MAX_NAMESIZE);
	info.nMoney		= 0;
	info.idFealty	= pMaster->GetID();
	info.nMantle	= pMaster->GetInt(SYNDATA_MANTLE_FALG);
	info.nSynFlag	= 0;

	OBJID idNewSyn = SynManager()->QueryModify()->CreateSyndicate(&info);
	if(idNewSyn == ID_NONE)
		return ID_NONE;

	pMaster->QueryModify()->AddData(SYNDATA_AMOUNT, -1);
	DelMemberList(pMaster->GetID(), m_pUser->GetName());
	AddMemberList(idNewSyn, m_pUser->GetName(), m_pUser->GetLev(), RANK_LEADER);

	SQLBUF	szSQL;
	sprintf(szSQL, "UPDATE %s SET syn_id=%u,rank=%d WHERE id=%u LIMIT 1", _TBL_SYNATTR, idNewSyn, RANK_LEADER, m_pUser->GetID());
	Database()->ExecuteSQL(szSQL);

	pMaster->SetEscortWait(true);
	return idNewSyn;
}

OBJID CSynAttr::CreateSubSyn(OBJID idFealty, const char* pszName)
{
	if (ID_NONE == idFealty)
		return ID_NONE;

	CSyndicate* pFealty = SynManager()->QuerySyndicate(idFealty);
	CHECKF(pFealty);
	
	CreateSyndicateInfo	info;
	info.idSyn	= ID_NONE;
	SafeCopy(info.szName, pszName, _MAX_NAMESIZE);
	SafeCopy(info.szTenet, DEFAULT_TENET, MAX_TENETSIZE);
	SafeCopy(info.szLeaderTitle, DEFAULT_LEADERTITLE, _MAX_NAMESIZE);
	SafeCopy(info.szMemberTitle, DEFAULT_MEMBERTITLE, _MAX_NAMESIZE);
	info.idLeader	= ID_NONE;
	SafeCopy(info.szLeader, "", _MAX_NAMESIZE);
	info.nMoney		= 0;
	info.idFealty	= idFealty;
	info.nSynFlag	= 1;

	OBJID idNewSyn = SynManager()->QueryModify()->CreateSyndicate(&info);
	if(idNewSyn == ID_NONE)
	{
		m_pUser->SendSysMsg(STR_FORBIDDEN_GUILD_NAME);
		return ID_NONE;
	}

	CMsgSyndicate	msg;
	IF_OK(msg.Create(SET_SYN, idNewSyn))
		pFealty->BroadcastSynMsg(&msg);
	return idNewSyn;
}

OBJID CSynAttr::CreateSubSubSyn(OBJID idFealty,const char szName[])
{
	IF_NOT(idFealty)
		return ID_NONE;

	CreateSyndicateInfo	info;
	info.idSyn	= ID_NONE;
	SafeCopy(info.szName, szName, _MAX_NAMESIZE);
	SafeCopy(info.szTenet, DEFAULT_TENET, MAX_TENETSIZE);
	SafeCopy(info.szLeaderTitle, DEFAULT_LEADERTITLE, _MAX_NAMESIZE);
	SafeCopy(info.szMemberTitle, DEFAULT_MEMBERTITLE, _MAX_NAMESIZE);
	info.idLeader	= NULL;
	SafeCopy(info.szLeader, "", _MAX_NAMESIZE);
	info.nMoney		= 0;
	info.idFealty	= idFealty;
	info.nSynFlag	= 2;

	OBJID idNewSyn = SynManager()->QueryModify()->CreateSyndicate(&info);
	if(idNewSyn == ID_NONE)
	{
		m_pUser->SendSysMsg(STR_FORBIDDEN_GUILD_NAME);
		return ID_NONE;
	}
	CSyndicate* pFealty = SynManager()->QuerySyndicate(idFealty);
	CHECKF(pFealty);

	CMsgSyndicate	msg;
	IF_OK(msg.Create(SET_SYN, idNewSyn))
		pFealty->BroadcastSynMsg(&msg);
	return idNewSyn;
	
}

int CSynAttr::GetSynRank()
{
	if(GetSynID() != ID_NONE)
		return m_pData->GetInt(SYNATTRDATA_RANK);
	else
		return RANK_NONE;
}
