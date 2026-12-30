#if !defined(AFX_MYIMAGE_H__A0276D1F_52DC_4D7C_83DB_FB3D265B03F9__INCLUDED_)
#define AFX_MYIMAGE_H__A0276D1F_52DC_4D7C_83DB_FB3D265B03F9__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

const int NORMAL_IMAGE  = 0 ;
const int ITEM_IMAGE	= 1 ;
const int BG_IMAGE		= 2 ;
const int FACE_IMAGE	= 3 ;
const int MEDAL_IMAGE	= 4 ;
const int SKILL_IMAGE	= 5 ;
const int NPCITEM_IMAGE = 6 ;
const int EMBLEM_IMAGE	= 7 ;

class CMyImage : public CButton
{
public:
	CMyImage();
	BOOL		m_bMouseMove ;
private:
	CPoint		m_IntPoint ;
	CPoint		m_Point ;
	BOOL		m_bImageLoad ;
	UINT		m_uFrame ;
	char		m_strImageID[64] ;
	DWORD		m_dwImageID ;
	int			m_nWidth ;
	int			m_nHeight ;
	CRect		m_ShowRect ;
	BOOL		m_btItemType ;
	char		m_strAni[63] ;
	int			m_nItemPos ;
	int			m_nImageTypeID ;
	BOOL		m_bImgZoom ;
	BYTE		m_btFaceFrame ;
	int			m_nCurMoney ;
	BYTE		m_btMilNum ;
	BYTE		m_btThoNum ;
	BYTE		m_btHunNum ;
	BYTE		m_btGoldStar ;
	BYTE		m_btSillerStar ;
	BYTE		m_btCopperStar ;
	int			m_nPosition ;
	BOOL		m_bEnable ;
	char		m_szTip[128] ;
public:

	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);

public:
	void SetItemPos( int nPos );
	void ShowHp( int x, int y, int nCurHp, int nMaxHp );
	void SetMoney ( int nMoney );
	void SetCurFrame(UINT uFrame);
	void ShowFocus();
	BOOL Init ( int xPos, int yPos, char *ImageID = NULL, BYTE btItemType = 0, int nItemPos = -1 );
	void MouseMoveText();
	OBJID GetImageRealID() {return m_dwImageID;}
	BOOL GetImageLoadState ();
	void Show ( int x, int y );
	void RemoveImage ();
	BOOL InsertImage ( char *ImageID, DWORD dwImageID = 0, int nImageTypeID = 0, BOOL bImgZoom = false, BYTE btFaceFrame = 0 );
	void SetEnable ( BOOL bEnable );
	void SetTip ( char* pszTip );
	virtual ~CMyImage();

protected:
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);

	DECLARE_MESSAGE_MAP()
};

#endif
