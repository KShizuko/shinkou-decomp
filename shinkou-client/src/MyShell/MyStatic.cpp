#include "stdafx.h"
#include "MyShell.h"
#include "MyStatic.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define MY_STATIC		0
#define MY_PICTURE		1
#define MY_MULTILINE	2

CMyStatic::CMyStatic()
{
	m_dwFontColor = 0xffffff ;
	m_bImageLoad = false ;
	m_nLightType = -1 ;
	m_uFrame = 0 ;
}

CMyStatic::~CMyStatic()
{
}


BEGIN_MESSAGE_MAP(CMyStatic, CStatic)
END_MESSAGE_MAP()

BOOL CMyStatic::Init(int xPos, int yPos, BYTE nType, char *PictureID)
{
	CRect rect ;
	CMyStatic::GetWindowRect ( rect ) ;
	m_IntPoint.x = rect.left - xPos ;
	m_IntPoint.y = rect.top - yPos ;

	m_nNum = ( float ) ( rect.right - rect.left ) * 0.13333334f;

	m_btType = nType ;
	if ( nType == MY_PICTURE )
	{
		strcpy ( m_strPictureID, PictureID ) ;
	}
	CMyStatic::ShowWindow ( SW_HIDE ) ;
	return true ;
}

void CMyStatic::Show(int x, int y)
{
	switch ( m_btType )
	{
	case MY_STATIC:
		{
			char Static[1024] ;
			CMyStatic::GetWindowText ( Static, 1024 ) ;

			CMyBitmap::ShowString ( m_IntPoint.x + x,
				m_IntPoint.y + y,
				m_dwFontColor,
				Static,NULL,0) ;
			if ( m_nLightType != -1 )
			{
				char strLight[32] ;
				sprintf ( strLight, "Light%d", m_nLightType ) ;
				CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
															  strLight,
															  EXIGENCE_IMMEDIATE ) ;
				if ( ShowAni != NULL )
					ShowAni->Show ( m_uFrame,
									m_IntPoint.x + x - 30,
									m_IntPoint.y + y - 6) ;
			}
		}
		break ;
	case MY_PICTURE:
		CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
													m_strPictureID,
													EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
				if (m_bImageLoad )
					ShowAni->Show ( 1,
									m_IntPoint.x + x,
									m_IntPoint.y + y);
				else
					ShowAni->Show ( 0,
									m_IntPoint.x + x,
									m_IntPoint.y + y);
		}
		break ;
	}
}

void CMyStatic::SetFontColor(DWORD dwColor)
{
	m_dwFontColor = dwColor ;
}

void CMyStatic::InsertImage()
{
	m_bImageLoad = true ;
}

void CMyStatic::RemoveImage()
{
	m_bImageLoad = false ;
}
