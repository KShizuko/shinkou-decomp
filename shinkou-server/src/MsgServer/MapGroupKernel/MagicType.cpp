#include "MagicType.h"
#include "MapGroup.h"
#include "UserTable.h"

MYHEAP_IMPLEMENTATION(CMagicTypeData, s_heap)

char	szMagicTypeTable[] = _TBL_MAGICTYPE;
int CMagicTypeData::StatusFromClient(DWORD dwStatus)
{
	switch (dwStatus)
	{
	case 0:				return STATUS_NORMAL;
	case 0x00000001:	return STATUS_DIE;
	case 0x00000002:	return STATUS_DETACH_BADLY;
	case 0x00000004:	return STATUS_POISON;
	case 0x00000008:	return STATUS_DETACH_ALL;
	case 0x00000010:	return STATUS_VAMPIRE;
	case 0x00000020:	return STATUS_HITRATE;
	case 0x00000080:	return STATUS_ATTACK;
	case 0x00000400:	return STATUS_SUPER_MDEF;
	case 0x00020000:	return STATUS_HIDDEN;
	case 0x00200000:	return STATUS_SUPER_DEF;
	case 0x00400000:	return STATUS_SUPER_ATK;
	case 0x00800000:	return STATUS_SUPER_MATK;
	case 0x01000000:	return STATUS_STOP;
	}
	LOGERROR("cq_magictype: status [%u] is none of the client's", dwStatus);
	return STATUS_NORMAL;
}

bool CMagicTypeData::Create(IRecordset* pRes)
{
	IF_NOT (pRes)
		return false;

	m_pData = CGameMagicTypeData::CreateNew();
	IF_NOT (m_pData)
		return false;

	if (!m_pData->Create(pRes))
	{
		m_pData->Release();
		return false;
	}

	m_setTrackS.clear();
	m_setTrackT.clear();
	int nCount = 0;
	OBJID idTrack = m_pData->GetInt(MAGICTYPEDATA_TRACK_ID);
	while (idTrack != ID_NONE && (nCount++)<50)
	{
		CMagicTrackData* pTrack = MagicTrackSet()->GetObj(idTrack);
		if (!pTrack)
		{
			::LogSave("Get track failed! [id=%u]", idTrack);
			break;
		}
		ST_TRACK track;
		track.ucDir = pTrack->GetInt(MAGICTRACKDATA_DIR);
		if (track.ucDir < 0 || track.ucDir > 7)
		{
			::LogSave("Load an invalid track ! [id=%u, dir=%u]", idTrack, track.ucDir);
			break;
		}
		track.ucStep	= pTrack->GetInt(MAGICTRACKDATA_STEP);
		track.ucAlt		= pTrack->GetInt(MAGICTRACKDATA_ALT);
		track.idAction	= pTrack->GetInt(MAGICTRACKDATA_ACTION);
		track.nPower	= pTrack->GetInt(MAGICTRACKDATA_POWER);
		track.nApplyMS	= pTrack->GetInt(MAGICTRACKDATA_APPLY_MS);
		m_setTrackS.push_back(track);
		idTrack = pTrack->GetInt(MAGICTRACKDATA_ID_NEXT);
	}
	nCount = 0;
	idTrack = m_pData->GetInt(MAGICTYPEDATA_TRACK_ID2);
	while (idTrack != ID_NONE && (nCount++)<50)
	{
		CMagicTrackData* pTrack = MagicTrackSet()->GetObj(idTrack);
		if (!pTrack)
		{
			::LogSave("Get track failed! [id=%u]", idTrack);
			break;
		}
		ST_TRACK track;
		track.ucDir = pTrack->GetInt(MAGICTRACKDATA_DIR);
		if (track.ucDir < 0 || track.ucDir > 7)
		{
			::LogSave("Load an invalid track ! [id=%u, dir=%u]", idTrack, track.ucDir);
			break;
		}
		track.ucStep	= pTrack->GetInt(MAGICTRACKDATA_STEP);
		track.ucAlt		= pTrack->GetInt(MAGICTRACKDATA_ALT);
		track.idAction	= pTrack->GetInt(MAGICTRACKDATA_ACTION);
		track.nPower	= pTrack->GetInt(MAGICTRACKDATA_POWER);
		track.nApplyMS	= pTrack->GetInt(MAGICTRACKDATA_APPLY_MS);
		m_setTrackT.push_back(track);
		idTrack = pTrack->GetInt(MAGICTRACKDATA_ID_NEXT);
	}
	return true;
}
