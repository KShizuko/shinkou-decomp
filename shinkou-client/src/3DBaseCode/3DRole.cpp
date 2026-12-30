#include "3DRole.h"
#include "GameDataSet.h"
#include "3DRoleData.h"
#include "../ndsound/ndsound.h"

const char HAIR_INI[] = "ini/hair.ini";

#ifdef _ANALYSIS_ON
DWORD g_dw3DRoleDrawTime = 0;
DWORD g_dw3DRoleDrawAmount = 0;
DWORD g_dw3DRoleDrawTimeMax = 0;
DWORD g_dw3DRoleDrawTimeFrame = 0;
DWORD g_dw3DRoleDrawAmountFrame = 0;
#endif

C3DRole::C3DRole ()
{
	m_nPosX = m_nPosY = 0;
	m_nRotateZ = 0;
	m_nRotateX = -45;
	m_nRotateY = 0;
	m_fScale = 1.0f;
	m_LightOffset.x = 0;
	m_LightOffset.y = 0;
	m_LightOffset.z = -1000;
	m_nShadowType = 2;
	m_a = 1.0f;
	m_r = 0.3f;
	m_g = 0.3f;
	m_b = 0.3f;
	m_pArmor	= NULL;
	m_pLWeapon	= NULL;
	m_pRWeapon	= NULL;
	m_pLShield	= NULL;
	m_pRShield	= NULL;
	m_pMount	= NULL;
	m_pArmet	= NULL;
	m_pMantle	= NULL;
	m_pArmorClone	= NULL;
	m_nLook		= 0;
	m_nHair		= 0;
	m_nLookClone = 0;
	m_usStatus  = 0;
	m_pMotionArmor	= NULL;
	m_pMotionArmet	= NULL;
	m_pMotionWeaponR= NULL;
	m_pMotionWeaponL= NULL;
	m_pMotionMount	= NULL;
	m_pMotionMantle	= NULL;
	m_min.x = m_min.y = m_min.z = 0;
	m_max.x = m_max.y = m_max.z = 0;
}

C3DRole::~C3DRole ()
{
	SAFE_DELETE(m_pArmor);
	SAFE_DELETE(m_pLWeapon);
	SAFE_DELETE(m_pRWeapon);
	SAFE_DELETE(m_pLShield);
	SAFE_DELETE(m_pRShield);
	SAFE_DELETE(m_pMount);
	SAFE_DELETE(m_pArmet);
	SAFE_DELETE(m_pMantle);
	SAFE_DELETE(m_pArmorClone);
}

void C3DRole::ResetMotion	(void)
{
	m_pMotionArmor	= NULL;
	m_pMotionArmet	= NULL;
	m_pMotionWeaponR= NULL;
	m_pMotionWeaponL= NULL;
	m_pMotionMount	= NULL;
	m_pMotionMantle	= NULL;
}

DWORD C3DRole::GetWeaponActionData (void)
{
	if (m_pRWeapon && !m_pLWeapon)
	{
		OBJID idType = m_pRWeapon->GetTypeID();
		return (idType%1000000)/1000;
	}
	if (!m_pRWeapon && m_pLWeapon)
	{
		OBJID idType = m_pLWeapon->GetTypeID();
		return 741;
	}
	if (m_pRWeapon && m_pLWeapon)
	{
		if (((m_pLWeapon->GetTypeID()%1000000)/100000) == 9)
		{
			OBJID idTypeR = m_pRWeapon->GetTypeID();
			OBJID idTypeL = m_pLWeapon->GetTypeID();
			return 7*100 + ((idTypeR%1000000)/10000);
		}
		else if (((m_pLWeapon->GetTypeID()%1000000)/100000) == 4)
		{
			OBJID idTypeR = m_pRWeapon->GetTypeID();
			OBJID idTypeL = m_pLWeapon->GetTypeID();
			return 6*100 + ((idTypeR%100000)/10000)*10 + ((idTypeL%100000)/10000);
		}
		if(m_pRWeapon->GetTypeID() / 1000 == 500)
			return 500;
	}
	return 0;
}

DWORD C3DRole::GetMountActionData (void)
{
	if (!m_pMount)
		return 0;

	return 1;
}

int  C3DRole::SetCloneAction (int nActionType, BOOL bPlaySound, int nWorldX, int nWorldY, BOOL bSetEffect)
{
	MYASSERT (m_pArmor);
	OBJID idBodyMotion = m_nLookClone *1000000 + nActionType;
	C3DMotion* pBodyMotion = g_objGameDataSet.Get3DMotion(idBodyMotion);
	if (!pBodyMotion)
	{
		::LogMsg("Error: motion(%u) can't found.", idBodyMotion);
		OBJID idDefaultMotion = m_nLook *1000000 + nActionType;
		pBodyMotion	 = g_objGameDataSet.Get3DMotion(idDefaultMotion);
		if (!pBodyMotion)
		{
			const OBJID idActionError =  500000;
			::ErrorOut(g_objGameDataSet.GetStr(idActionError), idBodyMotion, idDefaultMotion);
			return 0;
		}
		else
			return pBodyMotion->GetFrameAmount();
	}
	if (m_pArmorClone)
	{
		if (bSetEffect)
			m_pArmorClone->Set3DEffect(nActionType, m_pArmor->GetTypeID()%1000);
		m_pArmorClone->SetMotion(pBodyMotion);
	}
	return pBodyMotion->GetFrameAmount();
}

C3DMotion* C3DRole::GetWeaponMotion	(OBJID idWeapon, int nActionType)
{
	idWeapon = (idWeapon/10)*10;
	OBJID idMotion = idWeapon*1000+nActionType;
	C3DMotion* pMotion  = g_objGameDataSet.Get3DWeaponMotion(idMotion);
	if (pMotion)
		return pMotion;
	idMotion = idWeapon*1000+999;
	pMotion  = g_objGameDataSet.Get3DWeaponMotion(idMotion);
	if (pMotion)
		return pMotion;
	idMotion = ((idWeapon/1000)*1000+999)*1000+nActionType;
	pMotion  = g_objGameDataSet.Get3DWeaponMotion(idMotion);
	if (pMotion)
		return pMotion;
	idMotion = ((idWeapon/1000)*1000+999)*1000+999;
	pMotion  = g_objGameDataSet.Get3DWeaponMotion(idMotion);
	if (pMotion)
		return pMotion;
	return NULL;
}

BOOL C3DRole::SetLWeapon(OBJID idType)
{
	this->ResetMotion();
	SAFE_DELETE(m_pLWeapon);
	if(idType == ID_NONE)
		return false;
	m_pLWeapon = C3DWeapon::CreateNew(idType);
	m_pLWeapon->CreateLight(idType);
	return true;
}

BOOL C3DRole::SetRWeapon(OBJID idType)
{
	this->ResetMotion();
	idType %= 1000000;
	SAFE_DELETE(m_pRWeapon);
	if(idType == ID_NONE)
		return false;
	m_pRWeapon = C3DWeapon::CreateNew(idType);
	m_pRWeapon->CreateLight(idType);
	return true;
}

void C3DRole::SetArmor(OBJID idType)
{
	this->ResetMotion();
	idType %= 1000000;
	SAFE_DELETE(m_pArmor);
	m_pArmor = C3DArmor::CreateNew(m_nLook*1000000+idType/10*10);
	m_pArmor->CreateLight(idType);
	MYASSERT (m_pArmor);
}

void C3DRole::SetMantle	(OBJID idType)
{
	this->ResetMotion();
	SAFE_DELETE(m_pMantle);
	if(idType == ID_NONE)
		return;

	idType %= 1000000;
	idType = m_nLook * 1000000 + idType;

	m_pMantle = C3DMantle::CreateNew(idType);
	m_pMantle->CreateLight(idType);
	MYASSERT(m_pMantle);
}

void C3DRole::SetMount(OBJID idMountType)
{
	this->ResetMotion();
	idMountType %= 1000000;
	SAFE_DELETE(m_pMount);
	if(idMountType == ID_NONE)
		return;
	m_pMount = C3DMount::CreateNew(idMountType);
	m_pMount->CreateLight(idMountType);
	MYASSERT (m_pMount);
}

void C3DRole::SetLook(int nLook)
{
	MYASSERT (nLook>0 && nLook<1000);
	m_nLook = nLook;
	if (!m_pArmor)
	{
		m_pArmor = C3DArmor::CreateNew(m_nLook*1000000);
		MYASSERT (m_pArmor);
	}
	else
	{
		OBJID idType = m_pArmor->GetTypeID();
		if ((idType%1000000) == 0)
		{
			SAFE_DELETE(m_pArmor);
			m_pArmor = C3DArmor::CreateNew(m_nLook*1000000);
			MYASSERT (m_pArmor);
		}
	}
}

void C3DRole::SetArmet(OBJID idArmetType)
{
	this->ResetMotion();
	idArmetType = idArmetType%1000000;
	if (119 != (idArmetType%1000000)/1000)
		idArmetType = (idArmetType/10)*10;
	int nSubType = (idArmetType%1000000)/1000;
	if (nSubType == 117 || nSubType == 118 || (nSubType == 112 && (idArmetType/10)%10 == 8))
	{
		if (m_pArmet)
		{
			int nSubType = (m_pArmet->GetTypeID()%1000000)/1000;
			if (nSubType == 119)
				return;
			else
			{
				SAFE_DELETE(m_pArmet);
				if (m_nHair != 0)
				{
					OBJID idNewType = 119000+m_nHair;
					m_pArmet = C3DArmet::CreateNew(m_nLook*1000000+idNewType);
					MYASSERT (m_pArmet);
				}
			}
		}
		return;
	}
	else if (nSubType == 119)
	{
		if (m_pArmet)
		{
			int nSubType = (m_pArmet->GetTypeID()%1000000)/1000;
			if (nSubType == 119)
			{
				SAFE_DELETE(m_pArmet);
				if ((idArmetType%1000) != 0)
				{
					m_pArmet = C3DArmet::CreateNew(m_nLook*1000000+idArmetType);
					MYASSERT (m_pArmet);
				}
			}
		}
		else
		{
			if (idArmetType%1000)
			{
				m_pArmet = C3DArmet::CreateNew(m_nLook*1000000+idArmetType);
				MYASSERT (m_pArmet);
			}
		}
		return;
	}
	else
	{
		if (idArmetType == ID_NONE)
		{
			if (m_pArmet)
			{
				int nSubType = (m_pArmet->GetTypeID()%1000000)/1000;
				if (nSubType == 119)
				{
				}
				else
				{
					SAFE_DELETE(m_pArmet);
					if (m_nHair != 0)
					{
						m_pArmet = C3DArmet::CreateNew(m_nLook*1000000+119000+m_nHair);
						MYASSERT (m_pArmet);
					}
				}
			}
		}
		else
		{
			SAFE_DELETE(m_pArmet);
			m_pArmet = C3DArmet::CreateNew(m_nLook*1000000+idArmetType);
			MYASSERT (m_pArmet);
		}
	}
}

void C3DRole::SetHair(int nHair)
{
	m_nHair = nHair;
	this->SetArmet(nHair+119000);
}

void C3DRole::Transform(int nLook)
{
	m_nLookClone = nLook;
	SAFE_DELETE(m_pArmorClone);
	if(nLook == 99 || nLook == 98)
	{
		return;
	}
	else if(nLook > 0)
	{
		m_pArmorClone = C3DArmor::CreateNew(nLook * 1000000);
	}
}

void C3DRole::SetFrame (DWORD dwFrame)
{
	if(m_pArmorClone)
		m_pArmorClone->SetFrame(dwFrame);
	else
	{
		if(m_pArmor)
			m_pArmor->SetFrame(dwFrame);
		if(m_pMount)
			m_pMount->SetFrame(dwFrame);
		if(m_pArmet)
			m_pArmet->SetFrame(dwFrame);
		if(m_pRWeapon)
			m_pRWeapon->SetFrame(dwFrame);
		if(m_pLWeapon)
			m_pLWeapon->SetFrame(dwFrame);
		if(m_pMantle)
			m_pMantle->SetFrame(dwFrame);
	}
}

BOOL	C3DRole::SetVariable(int nVariableType, DWORD dwData)
{
	switch(nVariableType)
	{
	case _VAR_LOOK:
		this->SetLook((int)dwData);
		return true;
	case _VAR_HAIR:
		this->SetHair((int)dwData);
		return true;
	case _VAR_TRANSFORM:
		this->Transform((int)dwData);
		return true;
	case _VAR_ARMOR:
		this->SetArmor(dwData);
		return true;
	case _VAR_ARMET:
		this->SetArmet(dwData);
		return true;
	case _VAR_RWEAPON:
		return this->SetRWeapon(dwData);
	case _VAR_LWEAPON:
		return this->SetLWeapon(dwData);
	case _VAR_MOUNT:
		this->SetMount(dwData);
		return true;
	case _VAR_FRAME:
		this->SetFrame(dwData);
		return true;
	case _VAR_ROTATEX:
		this->SetRotateX(dwData);
		return true;
	case _VAR_MANTLE:
		this->SetMantle(dwData);
		return true;
	}
	return false;
}

DWORD	C3DRole::GetVariable(int nVariableType)
{
	switch(nVariableType)
	{
		case _VAR_RWEAPON_ID:
			if(!m_pRWeapon)
				return ID_NONE;
			return m_pRWeapon->GetTypeID();
		case _VAR_WEAPON_ACTION_DATA:
			return this->GetWeaponActionData();
		case _VAR_LOOKCLONE:
			return m_nLookClone;
	}
	return 0;
}

int		C3DRole::SetAction(int nActionType, BOOL bResetMotion, BOOL bPlaySound, int nWorldX, int nWorldY, BOOL bSetEffect, DWORD dwTerrain)
{
	MYASSERT (m_pArmor);
	m_nActionType = nActionType;
	if (bResetMotion || !m_pMotionArmor)
	{
		OBJID idBodyMotion = this->GetMountActionData() *1000000000 +
			m_nLook *1000000 +
			this->GetWeaponActionData()*1000 +
			nActionType;
		m_pMotionArmor = g_objGameDataSet.Get3DMotion(idBodyMotion);
		if (!m_pMotionArmor)
		{
			::LogMsg("Error: motion(%u) can't found.", idBodyMotion);
			OBJID idDefaultMotion = m_nLook *1000000 + nActionType;
			m_pMotionArmor	 = g_objGameDataSet.Get3DMotion(idDefaultMotion);
			if (!m_pMotionArmor)
			{
				const OBJID idActionError =  500000;
				::ErrorOut(g_objGameDataSet.GetStr(idActionError), idBodyMotion, idDefaultMotion);
				return 0;
			}
			else
				return m_pMotionArmor->GetFrameAmount();
		}
	}
	if (m_pArmor)
	{
		if (bSetEffect)
			m_pArmor->Set3DEffect(nActionType, m_pArmor->GetTypeID()%1000);
		m_pArmor->SetMotion(m_pMotionArmor);
	}
	if (m_pMount)
	{
		if (bSetEffect)
			m_pMount->Set3DEffect(nActionType, m_pMount->GetTypeID()%1000);
		if (bResetMotion || !m_pMotionMount)
			m_pMotionMount = g_objGameDataSet.Get3DMountMotion(m_pMount->GetTypeID()%1000/100*1000 + nActionType);
		if(bResetMotion || m_pMotionMount)
			m_pMount->SetMotion(m_pMotionMount);
	}
	if (m_pArmet)
	{
		if (bSetEffect)
			m_pArmet->Set3DEffect(nActionType, m_pArmet->GetTypeID()%1000);
	}
	if (m_pMantle)
	{
		if (bResetMotion || !m_pMotionMantle)
			m_pMotionMantle = g_objGameDataSet.Get3DMantleMotion(this->GetMountActionData()*1000000000 + m_nLook*1000000 +
				this->GetWeaponActionData()*1000 + m_nActionType);
		if (m_pMotionMantle)
			m_pMantle->SetMotion(m_pMotionMantle);
		else
			m_pMantle->SetDefaultMotion();
	}
	if (m_pRWeapon)
	{
		if (bSetEffect)
			m_pRWeapon->Set3DEffect(nActionType, m_pRWeapon->GetTypeID()%1000);
		if (bResetMotion || !m_pMotionWeaponR)
			m_pMotionWeaponR = this->GetWeaponMotion(m_pRWeapon->GetTypeID(), nActionType);
		if (m_pMotionWeaponR)
			m_pRWeapon->SetMotion(m_pMotionWeaponR);
		else
			m_pRWeapon->SetDefaultMotion();
	}
	if (m_pLWeapon)
	{
		if (bSetEffect)
			m_pLWeapon->Set3DEffect(nActionType, m_pLWeapon->GetTypeID()%1000);
		if (bResetMotion || !m_pMotionWeaponL)
			m_pMotionWeaponL = this->GetWeaponMotion(m_pLWeapon->GetTypeID(), nActionType);
		if (m_pMotionWeaponL)
			m_pLWeapon->SetMotion(m_pMotionWeaponL);
		else
			m_pLWeapon->SetDefaultMotion();
	}
	if(m_pArmorClone)
		return this->SetCloneAction(nActionType, bPlaySound, nWorldX, nWorldY, bSetEffect);
	if (bPlaySound)
	{
		const char* pszSound = g_obj3DRoleData.GetActionSound(this->GetMountActionData(), dwTerrain, m_nLook, this->GetWeaponActionData(), nActionType);
		if (pszSound)
		{
			const int nRange = 3000;
			::DXPlaySound ((char*)pszSound, nWorldX, nWorldY, nRange);
		}
	}
	return m_pMotionArmor->GetFrameAmount();
}

void	C3DRole::SetPos ( int nX, int nY, int nHeight, int nRotate, float fScale )
{
	m_nPosX = nX;
	m_nPosY = nY;
	m_nRotateZ = nRotate;
	m_fScale = fScale;
	m_nPosH = nHeight*2;
}

void	C3DRole::SetLightOffset( int type, float x, float y, float z, float a, float r, float g, float b )
{
	m_nShadowType = type;
	m_LightOffset.x = x;
	m_LightOffset.y = -y;
	m_LightOffset.z = -z;
	m_a = a;
	m_r = r;
	m_g = g;
	m_b = b;
}

void	C3DRole::SetRGBA ( float alpha, float red, float green, float blue )
{
	if(m_pArmor)
		m_pArmor->SetARGB(alpha, red, green, blue);
	if(m_pLWeapon)
		m_pLWeapon->SetARGB(alpha, red, green, blue);
	if(m_pRWeapon)
		m_pRWeapon->SetARGB(alpha, red, green, blue);
	if(m_pMount)
		m_pMount->SetARGB(alpha, red, green, blue);
	if(m_pArmet)
		m_pArmet->SetARGB(alpha, red, green, blue);
	if(m_pArmorClone)
		m_pArmorClone->SetARGB(alpha, red, green, blue);
	if(m_pMantle)
		m_pMantle->SetARGB(alpha, red, green, blue);
}

BOOL	C3DRole::HitTest ( int nHitScreenX, int nHitScreenY, int nMapX, int nMapY )
{
	float temp;
	if ( m_min.x > m_max.x )
	{
		temp = m_min.x;
		m_min.x = m_max.x;
		m_max.x = temp;
	}
	if ( m_min.y > m_max.y )
	{
		temp = m_min.y;
		m_min.y = m_max.y;
		m_max.y = temp;
	}
	if ( m_min.z > m_max.z )
	{
		temp = m_min.z;
		m_min.z = m_max.z;
		m_max.z = temp;
	}
	RECT rect;
	rect.left	= int(m_min.x-nMapX);
	rect.right	= int(m_max.x-nMapX);
	rect.top	= int(m_min.z-nMapY);
	rect.bottom = int(m_max.z-nMapY);
	if(rect.bottom - rect.top < 70)
	{
		rect.bottom += 35;
		rect.top -= 35;
	}
	if(rect.right - rect.left < 70)
	{
		rect.right += 35;
		rect.left -= 35;
	}
	if(nHitScreenX >= rect.left && nHitScreenY >= rect.top &&
		nHitScreenX <= rect.right && nHitScreenY <= rect.bottom)
		return true;
	return false;
}

BOOL	C3DRole::Draw ( int nMapX, int nMapY )
{
#ifdef _ANALYSIS_ON
	DWORD dwAnalysisTime = ::TimeGet();
#endif
	if (CMyBitmap::s_nShowMode != modeMesh)
		C3DObj::Prepare();

	D3DXMATRIXA16 matrix;
	D3DXMatrixIdentity ( &matrix );
	Common_Translate ( &matrix, 0, 0, m_nPosH );
	Common_Rotate ( &matrix, 0, 0, D3DXToRadian ( ( float )m_nRotateZ ) );
	Common_Rotate ( &matrix, D3DXToRadian ( m_nRotateX ), 0, 0 );
	Common_Scale ( &matrix, m_fScale, m_fScale, m_fScale );
	Common_Translate ( &matrix, m_nPosX, 0, m_nPosY );

	if(m_pArmorClone)
	{
		m_pArmorClone->SetTexture();
		m_pArmorClone->MuliplyPhy(&matrix);
		m_pArmorClone->Draw(m_nShadowType, m_LightOffset.x, m_LightOffset.y, m_LightOffset.z, m_a, m_r, m_g, m_b);
		m_pArmorClone->TransformCoord(&m_min, &m_max, &matrix);
	}
	else
	{
		if (m_pArmor)
		{
			m_pArmor->SetTexture();
			m_pArmor->MuliplyPhy(&matrix);
			m_pArmor->TransformCoord(&m_min, &m_max, &matrix);
			m_pArmor->Draw(m_nShadowType, m_LightOffset.x, m_LightOffset.y, m_LightOffset.z, m_a, m_r, m_g, m_b);
		}
		if (m_pLWeapon )
		{
			m_pLWeapon->SetTexture();
			if(m_pLWeapon->GetTypeID()/10000 == 105)
			{
				m_pLWeapon->SetVirtualMotion(m_pArmor->GetVirtualMotion("v_r_weapon"));
				if(m_nActionType == _ACTION_ATTACK0 ||
					m_nActionType == _ACTION_ATTACK1 ||
					m_nActionType == _ACTION_ATTACK2 ||
					m_nActionType == _ACTION_FLY_ATTACK ||
					m_nActionType == _ACTION_FAST_SHOOT)
				{
					m_pLWeapon->Draw ( m_nShadowType, m_LightOffset.x, m_LightOffset.y, m_LightOffset.z, m_a, m_r, m_g, m_b );
					m_pLWeapon->DrawAlpha ( m_nShadowType, m_LightOffset.x, m_LightOffset.y, m_LightOffset.z, m_a, m_r, m_g, m_b, m_nPosH );
				}
			}
			else
			{
				m_pLWeapon->SetVirtualMotion(m_pArmor->GetVirtualMotion("v_l_weapon"));
				m_pLWeapon->Draw ( m_nShadowType, m_LightOffset.x, m_LightOffset.y, m_LightOffset.z, m_a, m_r, m_g, m_b );
				m_pLWeapon->DrawAlpha ( m_nShadowType, m_LightOffset.x, m_LightOffset.y, m_LightOffset.z, m_a, m_r, m_g, m_b, m_nPosH );
			}
		}
		if (m_pRWeapon)
		{
			m_pRWeapon->SetTexture();
			if ((m_pRWeapon->GetTypeID()/1000)%1000 == 500)
				m_pRWeapon->SetVirtualMotion(m_pArmor->GetVirtualMotion("v_l_weapon"));
			else
				m_pRWeapon->SetVirtualMotion(m_pArmor->GetVirtualMotion("v_r_weapon"));
			m_pRWeapon->Draw ( m_nShadowType, m_LightOffset.x, m_LightOffset.y, m_LightOffset.z, m_a, m_r, m_g, m_b );
			m_pRWeapon->DrawAlpha ( m_nShadowType, m_LightOffset.x, m_LightOffset.y, m_LightOffset.z, m_a, m_r, m_g, m_b, m_nPosH );
		}
		if(m_pMantle)
		{
			m_pMantle->SetTexture();
			m_pMantle->SetVirtualMotion(m_pArmor->GetVirtualMotion("v_back"));
			m_pMantle->Draw ( m_nShadowType, m_LightOffset.x, m_LightOffset.y, m_LightOffset.z, m_a, m_r, m_g, m_b );
		}
		if (m_pMount)
		{
			m_pMount->SetTexture();
			m_pMount->SetVirtualMotion(m_pArmor->GetVirtualMotion("v_pet"));
			m_pMount->Draw ( m_nShadowType, m_LightOffset.x, m_LightOffset.y, m_LightOffset.z, m_a, m_r, m_g, m_b );
		}
		if (m_pArmet)
		{
			m_pArmet->SetTexture();
			m_pArmet->SetVirtualMotion(m_pArmor->GetVirtualMotion("v_armet"));
			m_pArmet->Draw(m_nShadowType, m_LightOffset.x, m_LightOffset.y, m_LightOffset.z, m_a, m_r, m_g, m_b);
		}
	}
	if(m_pArmorClone)
	{
		m_pArmorClone->DrawAlpha ( m_nShadowType, m_LightOffset.x, m_LightOffset.y, m_LightOffset.z, m_a, m_r, m_g, m_b, m_nPosH );
	}
	else
	{
		if (m_pArmor)
		{
			m_pArmor->DrawAlpha ( m_nShadowType, m_LightOffset.x, m_LightOffset.y, m_LightOffset.z, m_a, m_r, m_g, m_b, m_nPosH);
		}
		if (m_pMantle)
		{
			m_pMantle->DrawAlpha ( m_nShadowType, m_LightOffset.x, m_LightOffset.y, m_LightOffset.z, m_a, m_r, m_g, m_b, m_nPosH );
		}
		if (m_pMount)
		{
			m_pMount->DrawAlpha ( m_nShadowType, m_LightOffset.x, m_LightOffset.y, m_LightOffset.z, m_a, m_r, m_g, m_b, m_nPosH );
		}
		if (m_pArmet)
		{
			m_pArmet->DrawAlpha(m_nShadowType, m_LightOffset.x, m_LightOffset.y, m_LightOffset.z, m_a, m_r, m_g, m_b, m_nPosH);
		}
	}
#ifdef _ANALYSIS_ON
	DWORD dwTimePass = ::TimeGet()  - dwAnalysisTime;
	g_dw3DRoleDrawTime += dwTimePass;
	g_dw3DRoleDrawAmount ++;
	g_dw3DRoleDrawTimeFrame += dwTimePass;
	g_dw3DRoleDrawAmountFrame ++;
	if(dwTimePass > g_dw3DRoleDrawTimeMax)
		g_dw3DRoleDrawTimeMax = dwTimePass;
#endif
	return true;
}

IRoleView* C3DRole::CreateNewView()
{
	C3DRole* p3DRole = new C3DRole;
	MYASSERT(p3DRole);
	return p3DRole;
}
