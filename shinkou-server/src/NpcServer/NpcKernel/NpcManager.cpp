#include "windows.h"
#include "NpcWorld.h"
#include "NpcGenerator.h"
#include "NpcType.h"

CNpcManager::CNpcManager()
{
	m_pNpcSet		= CNpcBigSet::CreateNew(true);
	m_pNpcGenSet	= CNpcGenSet::CreateNew(true);
	m_pNpcTypeSet	= CNpcTypeSet::CreateNew(true);

	m_idLastNewNpc	= MONSTERID_FIRST-1;
	m_idxCurrGen	= 0;
	m_nStep			= 1;
}

CNpcManager::~CNpcManager()
{
	if(m_pNpcSet)
		m_pNpcSet->Release();
	if(m_pNpcGenSet)
		m_pNpcGenSet->Release();
	if(m_pNpcTypeSet)
		m_pNpcTypeSet->Release();

}

bool CNpcManager::Create()
{
	CHECKF(m_pNpcSet);
	CHECKF(m_pNpcGenSet);
	CHECKF(m_pNpcTypeSet);

	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", _TBL_GENERATOR);
	IRecordset* pRes = Database()->CreateNewRecordset(szSQL, false);
	if(!pRes)
		return false;
	for(int i = 0; i < pRes->RecordCount(); i++,pRes->MoveNext())
	{
		CGenPtr pGen = CNpcGenerator::CreateNew();
		if(!pGen)
		{
			pRes->Release();
			return false;
		}
		if(!pGen->Create(pRes))
		{
			pGen->ReleaseByOwner();
#ifdef	PALED_DEBUG
			continue;
#endif
			pRes->Release();
			return false;
		}
		QueryGenSet()->AddObj(pGen);
	}
	pRes->Release();

	sprintf(szSQL, "SELECT * FROM %s", _TBL_MONSTERTYPE);
	pRes = Database()->CreateNewRecordset(szSQL, false);
	if(!pRes)
		return false;
	for( i = 0; i < pRes->RecordCount(); i++,pRes->MoveNext())
	{
		CNpcTypePtr pType = CNpcType::CreateNew();
		if(!pType)
		{
			pRes->Release();
			return false;
		}
		if(!pType->Create(pRes))
		{
			pRes->Release();
			pType->ReleaseByOwner();
			return false;
		}
		QueryNpcTypeSet()->AddObj(pType);
	}
	pRes->Release();

	return true;
}

OBJID CNpcManager::SpawnNewNpcID()
{
	if(m_idLastNewNpc < MONSTERID_LAST)
	{
		return ++m_idLastNewNpc;
	}
	else if(m_setRecycle.size())
	{
		return m_setRecycle.pop();
	}
	else
	{
		m_idLastNewNpc = MONSTERID_FIRST;
		LOGERROR("NPC的ID空间不足，强行回卷! NPC再生系统出现故障!");
		return m_idLastNewNpc;
	}
}

void CNpcManager::OnTimer(DWORD nCurr)
{
	int	nMaxSpawn	= MAXNPC_PER_ONTIMER;
	for(int i = 0; i < QueryGenSet()->GetAmount(); i++)
	{
		DEBUG_TRY
			int nSpawn = QueryGenSet()->GetObjByIndex(m_idxCurrGen)->Generator(::CutOverflow(nMaxSpawn, m_nStep));
		nMaxSpawn	-= nSpawn;
		if(nMaxSpawn <= 0)
			break;
		DEBUG_CATCH("CNpcManager::OnTimer(1)")

		m_idxCurrGen++;
		if(m_idxCurrGen >= QueryGenSet()->GetAmount())
			m_idxCurrGen = 0;
	}

	if(nMaxSpawn <= 0)
	{
		m_nStep = ::CutTrail(1, m_nStep-1);
	}
	else
	{
		ASSERT(m_nStep != 0);
		int nActiveGen = (MAXNPC_PER_ONTIMER - nMaxSpawn) / m_nStep;
		if(nActiveGen)
			m_nStep = ::CutRange(MAXNPC_PER_ONTIMER/nActiveGen, 1, MAXNPC_PER_ONTIMER);
		else
			m_nStep = MAXNPC_PER_ONTIMER;
	}

	for(CNpcBigSet::Iter iter = QuerySet()->Begin(); iter != QuerySet()->End(); iter++)
	{
		DEBUG_TRY
		CNpcPtr pNpc = QuerySet()->GetObjByIter(iter);
		CNpc* pMonster;
		if(pNpc && !(Cast(&pMonster, pNpc) && pMonster->IsDormancy()))
		{
			pNpc->OnTimer();
		}
		DEBUG_CATCH("CNpcManager::OnTimer(1)")
	}

}

int CNpcManager::CountActiveNpc()
{
	int nCount = 0;
	for(CNpcBigSet::Iter iter = QuerySet()->Begin(); iter != QuerySet()->End(); iter++)
	{
		CNpcPtr pNpc = QuerySet()->GetObjByIter(iter);
		CNpc* pMonster;
		if(pNpc && !(Cast(&pMonster, pNpc) && pMonster->IsDormancy()))
		{
			nCount++;
		}
	}
	return nCount;
}
