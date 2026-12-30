#if !defined(AFX_3DSIMPLEROLE_H__A5F50D6D_99F0_418C_8C83_B00F713AC6B8__INCLUDED_)
#define AFX_3DSIMPLEROLE_H__A5F50D6D_99F0_418C_8C83_B00F713AC6B8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "3DSimpleObj.h"
#include "NDsound.h"
#include "3DRole.h"

class C3DSimpleRole
{
public:
	C3DSimpleRole();
	virtual ~C3DSimpleRole();

private:
	int		m_nIndex;
	int		m_nLook;
	DWORD	m_dwBegin;
	OBJID	m_idSimpleObj;
	OBJID	m_idMotionStandBy;
	OBJID	m_idMotionBlaze;
	BOOL	m_bBlaze;
	BOOL	m_bPose;
	CSound* m_pSound;
	C3DSimpleObj	m_obj3DSimpleObj;
	CGame3DEffectEx m_objEffectF;
	CGame3DEffectEx m_objEffectB;
	C3DRole			m_obj3DRole;
	DWORD			m_dwFrameAmount;
	BOOL			m_bResetPose;
public:
	void Show(int nIndex, CMyPos posScr, int nZoomPercent= 100, int nRotateX = 0, int nStatus=0);
	void Blaze();
	void Reset(){m_nIndex = -1;	}
};

#endif
