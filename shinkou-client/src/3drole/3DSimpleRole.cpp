#include "3DSimpleRole.h"
#include "GameDataSet.h"
#include "3DGameMap.h"
#include "Role.h"

C3DSimpleRole::C3DSimpleRole()
{
	m_nIndex			= -1;
	m_nLook				= -1;
	m_dwBegin			= ::TimeGet();
	m_idSimpleObj		= ID_NONE;
	m_idMotionStandBy	= ID_NONE;
	m_idMotionBlaze		= ID_NONE;
	m_bBlaze			= false;
	m_obj3DSimpleObj.SetOblique(false);
	m_obj3DSimpleObj.SetShadowType(CRole::SHADOW_NONE);
	m_pSound			= NULL;
}

C3DSimpleRole::~C3DSimpleRole()
{

}
void C3DSimpleRole::Blaze()
{
	m_dwBegin			= ::TimeGet();
	m_bBlaze			= true;

	const char szIniFile[]="ini/3DSimpleRole.ini";
	char szTitle[64], szSubtitle[64];
	sprintf(szTitle, "Role%d", m_nIndex);

	char szSoundFile[_MAX_PATH];
	strcpy(szSubtitle, "BlazeSound");
	if(m_pSound)
	{
		DXClose2DSound(m_pSound);
		m_pSound = NULL;
	}
	if(::IniStrGet(szIniFile, szTitle, szSubtitle, szSoundFile))
	{
		m_pSound = (CSound*)::DXPlaySound(szSoundFile);
	}
}
void C3DSimpleRole::Show(int nIndex, CMyPos posScr, int nZoomPercent, int nRotateX, int nStatus)
{
	if(m_nIndex != nIndex)
	{
		m_nIndex = nIndex;
		m_bBlaze = true;

		const char szIniFile[]="ini/3DSimpleRole.ini";
		char szTitle[64], szSubtitle[64];
		sprintf(szTitle, "Role%d", m_nIndex);
		strcpy(szSubtitle, "Look");
		int nData;
		MYASSERT(::IniDataGet(szIniFile, szTitle, szSubtitle, nData));
		m_obj3DRole.SetLook(nData);
		m_dwFrameAmount = m_obj3DRole.SetAction(_ACTION_REST1);
		m_bPose = true;
		m_bResetPose = true;
		m_dwBegin = ::TimeGet();
	}

	CMySize sizeCamera = {_SCR_WIDTH, _SCR_HEIGHT};
	CMyBitmap::GameCameraBuild(sizeCamera);
	CMyBitmap::GameCameraSet(_SCR_WIDTH/2, _SCR_HEIGHT/2);

	const DWORD dwFrameInterval = 33;
	DWORD dwFrame = (::TimeGet() - m_dwBegin)/dwFrameInterval;
	if(dwFrame > m_dwFrameAmount)
	{
		m_dwBegin = ::TimeGet();
		dwFrame = 0;
		if(m_bPose)
		{
			m_dwFrameAmount = m_obj3DRole.SetAction(_ACTION_STANDBY);
			m_bPose = false;
		}
	}
	m_obj3DRole.SetFrame(dwFrame);
	m_obj3DRole.SetPos(posScr.x ,posScr.y , 0, nRotateX, nZoomPercent*0.01);
	m_obj3DRole.SetRotateX(0);
	m_obj3DRole.SetLightOffset(CRole::SHADOW_NONE, 300, -300, -1000, 0.8f, 0.1f, 0.1f, 0.1f);
	if(nStatus == 0 && !m_bPose)
		m_bResetPose = true;
	m_obj3DRole.Draw(0, 0);
}
