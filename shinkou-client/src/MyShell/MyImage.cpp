#include "stdafx.h"
#include "MyShell.h"
#include "MyImage.h"
#include "Hero.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CMyImage::CMyImage()
{
	m_bImageLoad = false ;
	m_bMouseMove = false ;
	m_uFrame = 0 ;
	m_ShowRect.left = 0 ;
	m_ShowRect.top = 0  ;
	m_nImageTypeID = 0 ;
	m_dwImageID = 0 ;
	m_bImgZoom = false ;
	m_btFaceFrame = 0 ;
	m_nCurMoney = 0 ;
	m_btMilNum = 0 ;
	m_btThoNum = 0 ;
	m_btHunNum = 0 ;
	m_btGoldStar = 0 ;
	m_btSillerStar = 0 ;
	m_btCopperStar = 0 ;
	m_nPosition = 0 ;
	strcpy ( m_szTip, "" ) ;
	m_bEnable = true ;
}

CMyImage::~CMyImage()
{
}


BEGIN_MESSAGE_MAP(CMyImage, CButton)
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
END_MESSAGE_MAP()

BOOL CMyImage::Init(int xPos, int yPos, char *ImageID, BYTE btItemType, int nItemPos )
{
	CRect rect ;
	CMyImage::GetWindowRect ( rect ) ;
	m_IntPoint.x = rect.left - xPos ;
	m_IntPoint.y = rect.top - yPos ;
	m_nWidth = rect.Width() ;
	m_nHeight = rect.Height() ;
	m_btItemType = btItemType ;

	switch ( btItemType )
	{
	case NORMAL_IMAGE:
		strcpy ( m_strAni, g_strControlAni ) ;
		m_nItemPos = nItemPos ;
		break ;
	case ITEM_IMAGE:
		m_nItemPos = nItemPos ;
		break ;
	case BG_IMAGE:
		strcpy ( m_strAni, g_strControlAni ) ;
		m_nItemPos = nItemPos ;
		break ;
	case SKILL_IMAGE:
		strcpy( m_strAni, g_strMagicAni ) ;
		break ;
	case NPCITEM_IMAGE:
		m_nItemPos = nItemPos ;
		break ;
	default:
		break ;
	}

	if ( ImageID != NULL )
	{
		m_bImageLoad = true ;
		CMySize Size = { 0, 0 } ;
		if ( m_btItemType != ITEM_IMAGE && m_btItemType != NPCITEM_IMAGE )
		{
			strcpy ( m_strImageID, ImageID ) ;
			CAni* pSizeAni = g_objGameDataSet.GetDataAni ( ( char * )m_strAni, ImageID, EXIGENCE_IMMEDIATE ) ;
			if ( pSizeAni != NULL )
				Size = pSizeAni->GetSize ( m_uFrame ) ;
			else
				return false;
			m_ShowRect.right = Size.iWidth ;
			m_ShowRect.bottom = Size.iHeight ;
		}
	}
	return true ;

}

BOOL CMyImage::InsertImage(char *ImageID, DWORD dwImageID, int nImageTypeID, BOOL bImgZoom, BYTE btFaceFrame )
{
	m_bImageLoad = true ;
	m_bImgZoom = bImgZoom ;
	m_dwImageID = dwImageID ;
	m_nImageTypeID = nImageTypeID ;
	m_btFaceFrame = btFaceFrame ;
	CMySize Size = { 0, 0 } ;

	switch ( m_btItemType )
	{
	case ITEM_IMAGE:
		break ;
	case MEDAL_IMAGE:
		break ;
	case FACE_IMAGE:
		break ;
	case NPCITEM_IMAGE:
		break ;
	case EMBLEM_IMAGE:
		break ;
	default:
		{
			strcpy ( m_strImageID, ImageID ) ;
			CAni* pSizeAni = g_objGameDataSet.GetDataAni ( ( char * )m_strAni, ImageID, EXIGENCE_IMMEDIATE ) ;
			if ( pSizeAni != NULL )
				Size = pSizeAni->GetSize ( m_uFrame ) ;
			else
				return false ;
			m_ShowRect.right = Size.iWidth ;
			m_ShowRect.bottom = Size.iHeight ;
		}
		break ;
	}
	return true ;
}

void CMyImage::RemoveImage()
{
	m_bImageLoad = false ;
}

void CMyImage::Show(int x, int y)
{
	m_Point = CPoint ( x + m_IntPoint.x, y + m_IntPoint.y ) ;

	if ( m_bMouseMove && ( m_btItemType == ITEM_IMAGE || m_btItemType == NPCITEM_IMAGE ) )
	{
		CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni, "Image2", EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			RECT rect = { 0,
					      0,
						 32,
						 32 } ;
			ShowAni->ShowEx( 0,
							m_Point.x,
							m_Point.y,
							&rect,
							m_nWidth,
							m_nHeight ) ;
		}
		if (!m_bImageLoad && m_nPosition !=0 && m_nPosition <= 10)
		{
			CMyBitmap::ShowString( m_Point.x,
						   m_Point.y + 40,
						   0xffffff,
						   g_objGameDataSet.GetStr( 10530 + m_nPosition ) ) ;
		}
	}
	if ( m_bImageLoad )
	{
		switch ( m_btItemType )
		{
		case ITEM_IMAGE:
			{
				CItem *pItem = g_objHero.GetItem( m_dwImageID, false ) ;
				if ( pItem != NULL )
				{
					BOOL bScale = true ;
					if ( m_bImgZoom )
					{
						bScale = false ;
					}
					if ( m_bMouseMove )
					{
						pItem->Show( m_Point.x + m_nWidth / 2,
									 m_Point.y + m_nHeight, true, bScale);
					}
					else
					{
						pItem->Show( m_Point.x + m_nWidth / 2,
									 m_Point.y + m_nHeight, false, bScale);
					}
				}
			}
			break ;
		case NPCITEM_IMAGE:
			{
				CItem *pItem = g_objHero.m_objPlayerDummy.GetEquipment( m_nPosition ) ;
				if ( pItem != NULL )
				{
					BOOL bScale = true ;
					if ( m_bImgZoom )
					{
						bScale = false ;
					}
					if ( m_bMouseMove )
					{
						pItem->Show( m_Point.x + m_nWidth / 2,
									 m_Point.y + m_nHeight, true, bScale);
					}
					else
					{
						pItem->Show( m_Point.x + m_nWidth / 2,
									 m_Point.y + m_nHeight, false, bScale );
					}
				}
			}
			break ;
		case FACE_IMAGE:
			{
				CAni *pAni = g_objGameDataSet.GetPlayerFaceIcon( m_dwImageID, m_nImageTypeID, EXIGENCE_IMMEDIATE ) ;
				if ( pAni != NULL )
				{
					if ( m_bImgZoom )
					{
						pAni->ShowEx( 0,
									m_Point.x,
									m_Point.y,
									NULL,
									m_nWidth,m_nHeight) ;
					}
					else
					{
						pAni->Show( m_btFaceFrame,
									m_Point.x,
									m_Point.y ) ;
					}
				}
			}
			break ;
		case EMBLEM_IMAGE:
			{
				CAni *pAni = g_objGameDataSet.GetEmblemIcon( m_dwImageID, EXIGENCE_IMMEDIATE ) ;
				pAni->Show( 0,
							m_Point.x,
							m_Point.y ) ;
			}
			break ;
		case MEDAL_IMAGE:
			{
				CAni *pAni = g_objGameDataSet.GetMedal( m_dwImageID, EXIGENCE_IMMEDIATE ) ;
				if ( pAni != NULL )
				{
					if ( m_bImgZoom )
					{
						pAni->Show( 0,
									m_Point.x,
									m_Point.y ) ;
					}
					else
					{
						pAni->Show( 1,
									m_Point.x,
									m_Point.y ) ;
					}
				}
			}
			break ;
		case SKILL_IMAGE:
			{
				CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * ) m_strAni,
															  m_strImageID,
															  EXIGENCE_IMMEDIATE ) ;
				if ( ShowAni != NULL )
				{
					if ( !m_bImgZoom )
					{
						ShowAni->Show ( m_uFrame,
										m_Point.x,
										m_Point.y ) ;
					}
					else
					{
						RECT rect = { 0, 0, 50, 50 } ;
						ShowAni->ShowEx( m_uFrame,
									     m_Point.x,
										 m_Point.y,
										 &rect,
										 32,
										 32 ) ;
					}
				}
				if ( !m_bEnable )
				{
					CAni* pDisableAni = g_objGameDataSet.GetDataAni ( ( char * ) g_strControlAni,
																	  "Image0",
																	  EXIGENCE_IMMEDIATE ) ;
					if ( pDisableAni != NULL )
					{
						if ( !m_bImgZoom )
						{
							pDisableAni->Show ( m_uFrame,
												m_Point.x,
												m_Point.y ) ;
						}
						else
						{
							RECT rect = { 0, 0, 50, 50 } ;
							pDisableAni->ShowEx( m_uFrame,
												 m_Point.x,
												 m_Point.y,
												 &rect,
												 32,
												 32 ) ;
						}
					}
				}
			}
			break ;
		default:
			{
				CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * ) m_strAni,
														  m_strImageID,
														  EXIGENCE_IMMEDIATE ) ;

				if ( ShowAni != NULL )
				{
					if ( m_btItemType == BG_IMAGE )
						ShowAni->Show ( m_uFrame,
										m_Point.x,
										m_Point.y ) ;
					else
						ShowAni->ShowEx ( m_uFrame,
										  m_Point.x,
										  m_Point.y,
										  m_ShowRect,
										  m_nWidth,
										  m_nHeight ) ;
				}
			}
			break ;
		}
	}

	char* pszTip = m_szTip ;
	if ( m_bMouseMove && pszTip && strlen ( pszTip ) > 0 )
	{
		CMyBitmap::ShowBlock ( m_Point.x,
							   m_Point.y + m_nHeight,
							   m_Point.x + strlen ( pszTip ) * 6,
							   m_Point.y + m_nHeight + 12,
							   0xff000000 ) ;
		CMyBitmap::ShowString ( m_Point.x,
								m_Point.y + m_nHeight,
								0xffffff,
								pszTip ) ;
	}

	this->MouseMoveText () ;
}


void CMyImage::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
}

BOOL CMyImage::GetImageLoadState()
{
	return m_bImageLoad ;
}

void CMyImage::OnMouseMove(UINT nFlags, CPoint point)
{
	switch ( m_btItemType )
	{
	case ITEM_IMAGE:
		if ( m_bImageLoad && !m_bMouseMove )
		{
			m_bMouseMove = true ;
			if ( m_nPosition != 0 )
			{
				DWORD lParam = MAKELONG( m_Point.x, m_Point.y ) ;
				CMyImage::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, ON_MSGDLG_POINT, lParam ) ;
				CMyImage::GetParent()->PostMessage( WM_MY_MESSAGE, ON_MSGDLG_IMAGE, m_nPosition ) ;
			}
		}
		else if ( !m_bImageLoad && !m_bMouseMove )
		{
			m_bMouseMove = true ;
		}
		break ;
	case NPCITEM_IMAGE:
		if ( m_bImageLoad && !m_bMouseMove )
		{
			m_bMouseMove = true ;
			if ( m_nPosition != 0 )
			{
				DWORD lParam = MAKELONG( m_Point.x, m_Point.y ) ;
				CMyImage::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, ON_MSGDLG_POINT, lParam ) ;
				CMyImage::GetParent()->PostMessage( WM_MY_MESSAGE, ON_MSGDLG_IMAGE, m_nPosition ) ;
			}
		}
		else if ( !m_bImageLoad && !m_bMouseMove )
		{
			m_bMouseMove = true ;
		}
		break ;
	case NORMAL_IMAGE:
		if ( m_bImageLoad && !m_bMouseMove )
		{
			m_bMouseMove = true ;
		}
		break ;
	case SKILL_IMAGE:
		if ( m_bImageLoad && !m_bMouseMove && !g_bMouseMoveIn )
		{
			m_bMouseMove = true ;
			DWORD lParam = MAKELONG( m_Point.x, m_Point.y ) ;
			CMyImage::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, ON_MSGDLG_POINT, lParam ) ;
			CMyImage::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, ON_MSGDLG_IMAGE, m_nImageTypeID ) ;
		}
		break ;
	case FACE_IMAGE:
		if ( m_bImageLoad && !m_bMouseMove )
		{
			m_bMouseMove = true ;
			if ( m_nPosition != 0 )
			{
				DWORD lParam = MAKELONG( m_Point.x, m_Point.y ) ;
				CMyImage::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, ON_MSGDLG_POINT, lParam ) ;
				CMyImage::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, ON_MSGDLG_FACE, m_nPosition ) ;
			}
		}
		break ;
	default:
		break ;
	}
	CButton::OnMouseMove( nFlags, point ) ;
}

void CMyImage::MouseMoveText()
{
	POINT MousePoint ;
	GetCursorPos ( &MousePoint ) ;
	CRect rect ;
	CMyImage::GetWindowRect ( rect ) ;
	if ( m_bMouseMove )
	{
		if ( !rect.PtInRect ( MousePoint ) )
		{
			m_bMouseMove = false ;
			CMyImage::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, ON_MSGDLG_HIDE ) ;
		}
	}
}

void CMyImage::ShowFocus()
{
	if ( !m_bImageLoad )
		return ;

	CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char* )g_strControlAni,
												  "ImageFocus",
												  EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni != NULL )
		ShowAni->ShowEx ( 0,
						  m_Point.x,
						  m_Point.y,
						  CRect ( 0, 0, 128, 128 ),
						  m_nWidth,
						  m_nHeight ) ;
}

void CMyImage::OnLButtonDown(UINT nFlags, CPoint point)
{
	if ( !m_bEnable )
		return ;
	switch ( m_btItemType )
	{
	case ITEM_IMAGE:
		if ( g_bPickUp )
		{
			if ( m_bImageLoad )
			{
				CMyImage::GetParent()->PostMessage( WM_MY_MESSAGE, WM_RBUTTONDBLCLK, m_nPosition ) ;
			}
			else
			{
				CMyImage::GetParent()->PostMessage( WM_MY_MESSAGE, WM_LBUTTONDOWN, m_nPosition ) ;
			}
		}
		else
		{
			if ( m_bImageLoad )
			{
				CMyImage::GetParent()->PostMessage( WM_MY_MESSAGE, WM_LBUTTONDBLCLK, m_nPosition ) ;
			    m_bImageLoad = false ;
			}
		}
		break ;
	case MEDAL_IMAGE:
		if ( m_bImageLoad )
			CMyImage::GetParent()->PostMessage( WM_MY_MESSAGE, WM_LBUTTONDOWN, m_nPosition ) ;
		break ;
	case SKILL_IMAGE:
		if ( m_bImageLoad )
		{
			LPARAM lParam ;
			CPoint MousePnt ;
			CMyImage::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_ICON_ID, m_nImageTypeID ) ;
			GetCursorPos ( &MousePnt ) ;
			lParam = MAKELONG ( MousePnt.x, MousePnt.y ) ;
			CMyImage::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_ICON_PNT, lParam ) ;
			CMyImage::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_ICON_PICKUP, DLG_MAGIC ) ;
		}
		break ;
	default:
		break ;
	}
	CButton::OnLButtonDown(nFlags, point);
}

void CMyImage::OnRButtonDown(UINT nFlags, CPoint point)
{
	if ( !m_bEnable )
		return ;
	switch ( m_btItemType )
	{
	case ITEM_IMAGE:
		if ( m_nPosition != 0 && m_bImageLoad )
			CMyImage::GetParent()->PostMessage( WM_MY_MESSAGE, WM_RBUTTONDOWN, m_nPosition ) ;
		break ;
	default:
		break ;
	}
}

void CMyImage::OnLButtonUp(UINT nFlags, CPoint point)
{
	if ( !m_bEnable )
		return ;
	switch ( m_btItemType )
	{
	case SKILL_IMAGE:
		CMyImage::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_ICON_DROP, DLG_MAGIC ) ;
		break ;
	default:
		break ;
	}
	CButton::OnLButtonUp(nFlags, point);
}

void CMyImage::SetCurFrame(UINT uFrame)
{
	m_uFrame = uFrame ;
}

void CMyImage::SetMoney ( int nMoney )
{
	if ( m_nCurMoney != nMoney )
	{
		m_nCurMoney = nMoney ;
		m_btMilNum = nMoney / 10000 ;
		nMoney -= 10000 * m_btMilNum ;
		m_btThoNum = nMoney / 1000 ;
		nMoney -= 1000 * m_btThoNum ;
		m_btHunNum = nMoney / 100 ;
	}
}

void CMyImage::ShowHp(int x, int y, int nCurHp, int nMaxHp)
{
	if ( nCurHp == 0 || nMaxHp == 0 )
		return ;
	if ( nCurHp > nMaxHp )
	{
		nCurHp = nMaxHp ;
	}
	float fUnit ;
	fUnit = 64.0f / nMaxHp ;
	int nUpLeft = 64 - nCurHp * fUnit ;

	CPoint Point = CPoint( x + m_IntPoint.x , y + m_IntPoint.y + nUpLeft) ;

	CAni *ShowAni = g_objGameDataSet.GetDataAni( g_strControlAni,
												 "ImageSHp",
												 EXIGENCE_IMMEDIATE ) ;
	RECT rect = { 0,
				  nUpLeft ,
				  12,
				  64 } ;

	if ( ShowAni != NULL )
	{
		ShowAni->ShowEx( 0,
			             Point.x,
						 Point.y,
						 &rect,
						 12,
						 64 - nUpLeft) ;
	}
}

void CMyImage::SetItemPos(int nPos)
{
	if ( m_btItemType == ITEM_IMAGE || m_btItemType == FACE_IMAGE || m_btItemType == NPCITEM_IMAGE )
		m_nPosition = nPos ;
}

void CMyImage::SetEnable(BOOL bEnable)
{
	m_bEnable = bEnable ;
}

void CMyImage::SetTip(char *pszTip)
{
	if ( pszTip )
		strcpy ( m_szTip, pszTip ) ;
}
