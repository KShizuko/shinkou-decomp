#include	<windows.h>
#include	"nd_bitmap.h"
#include	"c3_capscreen.h"
#include	"basefunc.h"
#include	"GameDataSet.h"
#include	"3DRoleData.h"
#include	 <direct.h>

int	_SCR_WIDTH	=800;
int	_SCR_HEIGHT	=600;

C3Font*	CMyBitmap::s_GameFont	=NULL;
deque	<C3Font*>* CMyBitmap::s_pOtherFontSet = NULL;
C3Camera*   CMyBitmap::s_pCamera = NULL;
DWORD CMyBitmap::s_dwFontSize	=12;
int CMyBitmap::s_nShowMode		=modeNone;
float CMyBitmap::s_fZoom = 1.0;

#ifdef _ANALYSIS_ON
	DWORD g_dwBitmapLoadAmount = 0;
	DWORD g_dwBitmapLoadTime = 0;
	DWORD g_dwBitmapLoadTimeMax = 0;
	DWORD g_dwBitmapLoadTimeFrame = 0;

	DWORD g_dw3DObjLoadAmount = 0;
	DWORD g_dw3DObjLoadTime = 0;
	DWORD g_dw3DObjLoadTimeMax = 0;
	DWORD g_dw3DObjLoadTimeFrame = 0;

	DWORD g_dw3DMotionLoadAmount = 0;
	DWORD g_dw3DMotionLoadTime = 0;
	DWORD g_dw3DMotionLoadTimeMax = 0;
	DWORD g_dw3DMotionLoadTimeFrame = 0;

	DWORD g_dw3DTextureLoadAmount = 0;
	DWORD g_dw3DTextureLoadTime = 0;
	DWORD g_dw3DTextureLoadTimeMax = 0;
	DWORD g_dw3DTextureLoadTimeFrame = 0;

	DWORD g_dwFrameInterval = 0;
	DWORD g_dwBigTexture = 0;
#endif

CMyBitmap::CMyBitmap ( void )
{
	m_sprite = 0;
	m_pMask = NULL;
}

CMyBitmap::~CMyBitmap ( void )
{
	Destroy ();
}
void CMyBitmap::Destroy ( void )
{
	Sprite_Unload ( &m_sprite );
	SAFE_DELETE(m_pMask);
}
BOOL CMyBitmap::Load(char* pszBmpFile,DWORD dwLoadWay)
{
#ifdef _ANALYSIS_ON
	g_dwBitmapLoadAmount++;
	DWORD dwTimeAnalysis = ::TimeGet();
#endif
	if( !pszBmpFile )
		return false;
	SAFE_DELETE(m_pMask);
	char szBmpFile[256];
	strcpy(szBmpFile, pszBmpFile);
	strupr(szBmpFile);
	if(strstr(szBmpFile, ".MSK"))
	{
		m_pMask = new CAlphaMask;
		if(!m_pMask)
			return false;
		char szPicFileName[256];
		strcpy(szPicFileName, pszBmpFile);
		int nLength = strlen(pszBmpFile);
		szPicFileName[nLength-3] = 'D';
		szPicFileName[nLength-2] = 'D';
		szPicFileName[nLength-1] = 'S';
		if(!Sprite_Load ( &m_sprite, szPicFileName ))
		{
			int nLength = strlen(pszBmpFile);
			szPicFileName[nLength-3] = 'T';
			szPicFileName[nLength-2] = 'G';
			szPicFileName[nLength-1] = 'A';
			if(!Sprite_Load ( &m_sprite, szPicFileName ))
				return false;
		}
		CMySize sizeInfo;
		this->GetSize(sizeInfo.iWidth, sizeInfo.iHeight);
		if(!m_pMask->Load(sizeInfo, pszBmpFile))
		{
			this->Destroy();
			return false;
		}
#ifdef _ANALYSIS_ON
		if(m_sprite->lpTex->Info.Width > 256 || m_sprite->lpTex->Info.Height > 256)
		{
			g_dwBigTexture ++;
		}
#endif
		return true;
	}

	BOOL bReturn = Sprite_Load( &m_sprite, pszBmpFile ,D3DPOOL_MANAGED , 0, dwLoadWay);
	#ifdef _ANALYSIS_ON
	if(m_sprite->lpTex->Info.Width > 256 || m_sprite->lpTex->Info.Height > 256)
	{
		g_dwBigTexture ++;
		}
	DWORD dwTimePass = ::TimeGet() - dwTimeAnalysis;
	g_dwBitmapLoadTime += dwTimePass;
	g_dwBitmapLoadTimeFrame += dwTimePass;
	if(g_dwBitmapLoadTimeMax < dwTimePass)
		g_dwBitmapLoadTimeMax = dwTimePass;
	#endif
	if(!bReturn)
		::ErrorOut("Load Bitmap: %s Error", pszBmpFile);
	return bReturn;
}
void CMyBitmap::Show ( int x, int y, int alpha, DWORD dwShowWay )
{
	if(s_fZoom == 1.0)
	{
		if (CMyBitmap::s_nShowMode != modeSprite)
			CMyBitmap::PrepareSprite();
		if (alpha != 0)
			Sprite_SetColor ( m_sprite, alpha, 255, 255, 255 );
		Sprite_SetCoor ( m_sprite, 0, x, y );
		Sprite_Draw ( m_sprite,dwShowWay );
	}
	else
	{
		CMySize sizeBitmap = {0, 0};
		this->GetSize(sizeBitmap.iWidth, sizeBitmap.iHeight);
		sizeBitmap.iHeight *= s_fZoom;
		sizeBitmap.iWidth *= s_fZoom;
		this->ShowEx(x, y, NULL, sizeBitmap.iWidth, sizeBitmap.iHeight, dwShowWay);
	}
}
void CMyBitmap::ShowEx ( int x, int y, RECT *lpSrc, DWORD dwWidth, DWORD dwHeight, int alpha, DWORD dwShowWay )
{
	int nWidth = 0, nHeight = 0;
	if(!lpSrc && (nWidth == dwWidth) && (nHeight == dwHeight) && (s_fZoom == 1.0))
	{
		if (CMyBitmap::s_nShowMode != modeSprite)
			CMyBitmap::PrepareSprite();
		if (alpha != 0)
			Sprite_SetColor ( m_sprite, alpha, 255, 255, 255 );
		Sprite_SetCoor ( m_sprite, 0, x, y );
		Sprite_Draw ( m_sprite,dwShowWay );
		return;
	}
	if (CMyBitmap::s_nShowMode != modeSprite)
		CMyBitmap::PrepareSprite();
	if (alpha != 0)
		Sprite_SetColor ( m_sprite, alpha, 255, 255, 255 );
	Sprite_SetCoor ( m_sprite, lpSrc, x, y, dwWidth, dwHeight );
	Sprite_Draw ( m_sprite,dwShowWay );
}
void CMyBitmap::GetSize ( int& nWidth, int& nHeight)
{
	nWidth = m_sprite->lpTex->Info.Width;
	nHeight = m_sprite->lpTex->Info.Height;
}
int	CMyBitmap::GetWidth ( void )
{
	return m_sprite->lpTex->Info.Width;;
}
int	CMyBitmap::GetHeight ( void )
{
	return m_sprite->lpTex->Info.Height;
}
void CMyBitmap::SetColor ( BYTE a, BYTE r, BYTE g, BYTE b )
{
	Sprite_SetColor ( m_sprite, a, r, g, b );
}
BOOL CMyBitmap::IsbTransparentFormat()
{
	if(!m_sprite->lpTex)
		return false;

	if((m_sprite->lpTex->Info.Format == D3DFMT_A8R8G8B8) ||
	   (m_sprite->lpTex->Info.Format == D3DFMT_DXT3))
	   return true;

	return false;
}
BOOL CMyBitmap::GameCameraCreate()
{
	if(s_pCamera)
		CMyBitmap::GameCameraDestroy();
	s_pCamera = new C3Camera;
	if(!s_pCamera)
		return false;
	Camera_Clear ( s_pCamera );
	s_pCamera->lpFrom = new D3DXVECTOR3[1];
	s_pCamera->lpFrom[0].x = _SCR_WIDTH/2;
	s_pCamera->lpFrom[0].y = -1000;
	s_pCamera->lpFrom[0].z = _SCR_HEIGHT/2;

	s_pCamera->lpTo = new D3DXVECTOR3[1];
	s_pCamera->lpTo[0].x = _SCR_WIDTH/2;
	s_pCamera->lpTo[0].y = 0;
	s_pCamera->lpTo[0].z = _SCR_HEIGHT/2;

	s_pCamera->fNear = 1.0f;
	s_pCamera->fFar = 10000.0f;
	return true;
}
void CMyBitmap::GameCameraDestroy()
{
	if ( s_pCamera )
	{
		SafeDeleteEx ( s_pCamera->lpFrom );
		SafeDeleteEx ( s_pCamera->lpTo );
		SafeDelete   ( s_pCamera );
		s_pCamera  = NULL;
	}
}
void CMyBitmap::GameCameraBuild(CMySize sizeScr)
{
	if(s_pCamera)
	{
		Camera_BuildView ( s_pCamera, true );
		Camera_BuildOrtho ( s_pCamera, sizeScr.iWidth, sizeScr.iHeight, true );
	}
}
void CMyBitmap::GameCameraSet(float fX, float fZ)
{
	if(s_pCamera)
	{
		s_pCamera->lpFrom[0].x = fX;
		s_pCamera->lpFrom[0].z = fZ;
		s_pCamera->lpTo[0].x = fX;
		s_pCamera->lpTo[0].z = fZ;
	}
}
BOOL CMyBitmap::GameFontCreate()
{
	s_GameFont		=CMyBitmap::CreateFont("宋体", 12);
	s_dwFontSize	=12;
	return (s_GameFont != NULL);
}
void CMyBitmap::GameFontDestroy()
{
	CMyBitmap::DestroyFont(s_GameFont);
	s_GameFont = NULL;
	if(s_pOtherFontSet)
	{
		int nAmount = s_pOtherFontSet->size();
		for(int i = 0; i < nAmount; i ++)
		{
			C3Font* pfont = (*s_pOtherFontSet)[i];
			if(pfont)
				Font_Release(&pfont);
		}
		s_pOtherFontSet->clear();
	}
	SAFE_DELETE(s_pOtherFontSet);
}
C3Font* CMyBitmap::CreateFont ( const char* pszFontName, int nSize )
{
	C3Font *font = 0;
	Font_Create ( &font, ( char* )pszFontName, nSize );
	return font;
}
void CMyBitmap::DestroyFont ( C3Font *font )
{
	if (font)
		Font_Release(&font);
}
void CMyBitmap::GetFontSize(CMySize& infoSize)
{
	infoSize.iHeight = s_dwFontSize;
	infoSize.iWidth  = s_dwFontSize/2;
}
void CMyBitmap::ShowString ( int iPosX, int iPosY, DWORD color, const char* pszString, char* pszFont, int nFontSize, BOOL bAlpha)
{
	if (!pszString)
		return;
	::RepairString((char*)pszString);
	if (strlen(pszString) == 0)
		return;
	if (CMyBitmap::s_nShowMode != modeText)
	{
		Font_Prepare();
		CMyBitmap::s_nShowMode	=modeText;
	}
	C3Font *pMyFont = NULL;
	if (!pszFont)
	{
		pMyFont	=CMyBitmap::s_GameFont;
	}
	else
	{
		if(!s_pOtherFontSet)
		{
			s_pOtherFontSet = new (deque	<C3Font*>);
			MYASSERT(s_pOtherFontSet);
		}
		BOOL bFound = false;
		int nAmount = s_pOtherFontSet->size();
		for(int i = 0; i < nAmount; i ++)
		{
			C3Font* pFont = (*s_pOtherFontSet)[i];
			int nSize = nFontSize;
			if(nSize <= 16)
				nSize =  16;
			else if(nSize <= 32)
				nSize = 32;
			else
				nSize = 64;
			if(pFont && strcmp(pFont->szName, pszFont) == 0 && pFont->nSize == nSize)
			{
				bFound = true;
				pMyFont = pFont;
				break;
			}
		}
		if(!bFound)
		{
			pMyFont = CMyBitmap::CreateFont(pszFont, nFontSize);
			if(pMyFont)
				s_pOtherFontSet->push_back(pMyFont);
			else
				return;
		}
		pMyFont->nRealSize = nFontSize;
	}
	if(bAlpha == false)
		color |= 0xff000000;
	int step=iPosX;
	int temp = 0;
	char ss[2];
	for ( int n = 0; n < strlen ( pszString ); n++ )
	{
		ss[0] = pszString[n];
		ss[1] = pszString[n + 1];

		Font_Draw ( pMyFont, step, iPosY, color, ss );

		if ( ( BYTE )ss[0] > 0x80  && ( BYTE )ss[0] < 0xfe)
			step += pMyFont->nRealSize;
		else
			step += ( int )( ( float )pMyFont->nRealSize / 2.0f + 0.5f );

		if ( ( BYTE )pszString[n] > 0x80 && ( BYTE )ss[0] < 0xfe)
			n++;
		temp++;
	}
}
void CMyBitmap::PrepareLine ( void )
{
	SetRenderState ( D3DRS_ZENABLE, false );
	SetRenderState ( D3DRS_ZWRITEENABLE, false );
	SetRenderState ( D3DRS_SHADEMODE, D3DSHADE_GOURAUD );
	SetRenderState ( D3DRS_DITHERENABLE, false );
	SetRenderState ( D3DRS_CULLMODE, D3DCULL_NONE );
	SetRenderState ( D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_COLOR1 );
	SetRenderState ( D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_COLOR1 );
	SetRenderState ( D3DRS_ALPHABLENDENABLE, true );
	SetRenderState ( D3DRS_SRCBLEND, D3DBLEND_SRCALPHA );
	SetRenderState ( D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA );

	SetTextureStageState ( 0, D3DTSS_COLORARG1, D3DTA_TEXTURE );
	SetTextureStageState ( 0, D3DTSS_COLORARG2, D3DTA_DIFFUSE );
	SetTextureStageState ( 0, D3DTSS_COLOROP, D3DTOP_SELECTARG2 );
	SetTextureStageState ( 0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE );
	SetTextureStageState ( 0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE );
	SetTextureStageState ( 0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2 );
	g_D3DDevice->SetSamplerState ( 0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR );
	g_D3DDevice->SetSamplerState ( 0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR );
	g_D3DDevice->SetSamplerState ( 0, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR );

	SetTextureStageState ( 1, D3DTSS_COLORARG1, D3DTA_TEXTURE );
	SetTextureStageState ( 1, D3DTSS_COLORARG2, D3DTA_CURRENT );
	SetTextureStageState ( 1, D3DTSS_COLOROP, D3DTOP_DISABLE );
	SetTextureStageState ( 1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE );
	SetTextureStageState ( 1, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE );
	SetTextureStageState ( 1, D3DTSS_ALPHAOP, D3DTOP_DISABLE );
	g_D3DDevice->SetSamplerState ( 1, D3DSAMP_MINFILTER, D3DTEXF_NONE );
	g_D3DDevice->SetSamplerState ( 1, D3DSAMP_MAGFILTER, D3DTEXF_NONE );
	g_D3DDevice->SetSamplerState ( 1, D3DSAMP_MIPFILTER, D3DTEXF_NONE );

	CMyBitmap::s_nShowMode	=modeLine;
}
void CMyBitmap::ShowLine ( LineVertex *line, DWORD num )
{
	if (CMyBitmap::s_nShowMode != modeLine)
		CMyBitmap::PrepareLine();
	g_D3DDevice->SetFVF ( LINE_VERTEX );
	g_D3DDevice->DrawPrimitiveUP ( D3DPT_LINELIST,
							 num,
							 line,
							 sizeof ( LineVertex ) );
}
void CMyBitmap::ShowLine ( int nPosX1, int nPosY1, int nPosX2, int nPosY2, DWORD dwColor)
{
	static 	LineVertex s_Line[2];
	s_Line[0].x = nPosX1;
	s_Line[0].y = nPosY1;
	s_Line[0].z = 0;
	s_Line[0].rhw = 0;
	s_Line[0].color = dwColor | 0xff000000;
 	s_Line[1].x = nPosX2;
	s_Line[1].y = nPosY2;
	s_Line[1].z = 0;
	s_Line[1].rhw = 0;
	s_Line[1].color = dwColor | 0xff000000;
	ShowLine  ( s_Line, 1 );
}
void CMyBitmap::ShowRect ( int x1, int y1, int x2, int y2, DWORD color )
{
	static LineVertex s_line[8];
	s_line[0].x = x1;
	s_line[0].y = y1;
	s_line[0].z = 0;
	s_line[0].rhw = 0;
	s_line[0].color = color;
	s_line[1].x = x1;
	s_line[1].y = y2;
	s_line[1].z = 0;
	s_line[1].rhw = 0;
	s_line[1].color = color;
	s_line[2].x = x1;
	s_line[2].y = y2;
	s_line[2].z = 0;
	s_line[2].rhw = 0;
	s_line[2].color = color;
	s_line[3].x = x2;
	s_line[3].y = y2;
	s_line[3].z = 0;
	s_line[3].rhw = 0;
	s_line[3].color = color;
	s_line[4].x = x2;
	s_line[4].y = y2;
	s_line[4].z = 0;
	s_line[4].rhw = 0;
	s_line[4].color = color;
	s_line[5].x = x2;
	s_line[5].y = y1;
	s_line[5].z = 0;
	s_line[5].rhw = 0;
	s_line[5].color = color;
	s_line[6].x = x2;
	s_line[6].y = y1;
	s_line[6].z = 0;
	s_line[6].rhw = 0;
	s_line[6].color = color;
	s_line[7].x = x1;
	s_line[7].y = y1;
	s_line[7].z = 0;
	s_line[7].rhw = 0;
	s_line[7].color = color;
	ShowLine  ( s_line, 4 );
}
void CMyBitmap::ShowBlock( CMyPos posA, CMyPos posB, CMyPos posC, CMyPos posD, DWORD color )
{
	static LineVertex s_vec[4];
	s_vec[0].x = posA.x;
	s_vec[0].y = posA.y;
	s_vec[0].z = 0;
	s_vec[0].rhw = 0;
	s_vec[0].color = color;
	s_vec[1].x = posB.x;
	s_vec[1].y = posB.y;
	s_vec[1].z = 0;
	s_vec[1].rhw = 0;
	s_vec[1].color = color;
	s_vec[2].x = posC.x;
	s_vec[2].y = posC.y;
	s_vec[2].z = 0;
	s_vec[2].rhw = 0;
	s_vec[2].color = color;
	s_vec[3].x = posD.x;
	s_vec[3].y = posD.y;
	s_vec[3].z = 0;
	s_vec[3].rhw = 0;
	s_vec[3].color = color;
	if (CMyBitmap::s_nShowMode != modeLine)
		CMyBitmap::PrepareLine();
	g_D3DDevice->SetFVF ( LINE_VERTEX );
	g_D3DDevice->DrawPrimitiveUP ( D3DPT_TRIANGLESTRIP,
							 2,
							 s_vec,
							 sizeof ( LineVertex ) );
}
void CMyBitmap::ShowBlock ( int x1, int y1, int x2, int y2, DWORD color )
{
	static LineVertex s_vec[4];
	s_vec[0].x = x1;
	s_vec[0].y = y1;
	s_vec[0].z = 0;
	s_vec[0].rhw = 0;
	s_vec[0].color = color;
	s_vec[1].x = x1;
	s_vec[1].y = y2;
	s_vec[1].z = 0;
	s_vec[1].rhw = 0;
	s_vec[1].color = color;
	s_vec[2].x = x2;
	s_vec[2].y = y1;
	s_vec[2].z = 0;
	s_vec[2].rhw = 0;
	s_vec[2].color = color;
	s_vec[3].x = x2;
	s_vec[3].y = y2;
	s_vec[3].z = 0;
	s_vec[3].rhw = 0;
	s_vec[3].color = color;
	if (CMyBitmap::s_nShowMode != modeLine)
		CMyBitmap::PrepareLine();
	g_D3DDevice->SetFVF ( LINE_VERTEX );
	g_D3DDevice->DrawPrimitiveUP ( D3DPT_TRIANGLESTRIP,
							 2,
							 s_vec,
							 sizeof ( LineVertex ) );
}
BOOL CMyBitmap::Init3DEx ( HWND hWnd,
						  DWORD dwWidth,
						  DWORD dwHeight,
						  BOOL bWindowed,
						  DWORD dwBackCount )
{
	BOOL bSucInit =false;
	int rval = ::Init3DEx ( hWnd, dwWidth, dwHeight, bWindowed, dwBackCount );
	switch(rval)
	{
	case 0:
		{
			const OBJID idDxError0=500016;
			::ErrorMsg(g_objGameDataSet.GetStr(idDxError0));
			break;
		}
	case -1:
		{
			const OBJID idDxError1=500017;
			::ErrorMsg(g_objGameDataSet.GetStr(idDxError1));
			break;
		}
	case -2:
		{
			const OBJID idDxError2=500018;
			::ErrorMsg(g_objGameDataSet.GetStr(idDxError2));
			break;
		}
	case -3:
		{
			const OBJID idDxError3=500019;
			::ErrorMsg(g_objGameDataSet.GetStr(idDxError3));
			bSucInit = true;
			break;
		}
	case 1:
		{
			bSucInit = true;
			break;
		}
	default:
		{
			const OBJID idDxErrorDef=500020;
			::ErrorMsg(g_objGameDataSet.GetStr(idDxErrorDef));
			break;
		}
	}
	CMyBitmap::GameCameraCreate();
	CMySize sizeScr = {_SCR_WIDTH, _SCR_HEIGHT};
	CMyBitmap::GameCameraBuild(sizeScr);
	return bSucInit;
}
void CMyBitmap::Quit3D (void)
{
	CMyBitmap::GameCameraDestroy();
	CMyBitmap::GameFontDestroy();
	::Quit3D();
}
BOOL CMyBitmap::Begin3D ( void )
{
	return ::Begin3D ();
}
BOOL CMyBitmap::End3D ( void )
{
	return ::End3D ();
}
BOOL CMyBitmap::ClearBuffer ( BOOL bZBuffer, BOOL bTarget, D3DCOLOR color )
{
	return ::ClearBuffer ( bZBuffer, bTarget, color );
}
BOOL CMyBitmap::Flip ( void )
{
	return ::Flip ();
}
void CMyBitmap::PrepareSprite ( void )
{
	Sprite_Prepare ();
	CMyBitmap::s_nShowMode	=modeSprite;
}
BOOL CMyBitmap::IsTransparent(CMyPos posPoint)
{
	if(!m_pMask)
		return true;
	else
		return m_pMask->IsTransparent(posPoint);
}
void CMyBitmap::ScreenShot(const char* pszFileName)
{
	char szFileName[256] = "";
	if (!pszFileName)
	{
		sprintf(szFileName, "ScreenShot/%u.jpg", ::TimeGet());
	}
	else
		strcpy(szFileName, pszFileName);
	::CapScreen(szFileName);
}

C3DTexture::C3DTexture ()
{
	m_pTexture	=NULL;
}

C3DTexture::~C3DTexture ()
{
	this->Destroy ();
}
BOOL C3DTexture::Create(const char* pszFileName)
{
	if (!pszFileName)
		return false;
#ifdef _ANALYSIS_ON
	g_dw3DTextureLoadAmount++;
	DWORD dwTimeAnalysis = ::TimeGet();
#endif
	int nReturn = ::Texture_Load(&m_pTexture, (char*)pszFileName, 1);
#ifdef _ANALYSIS_ON
	DWORD dwTimePass = ::TimeGet() - dwTimeAnalysis;
	g_dw3DTextureLoadTime += dwTimePass;
	g_dw3DTextureLoadTimeFrame += dwTimePass;
	if(g_dw3DTextureLoadTimeMax < dwTimePass)
		g_dw3DTextureLoadTimeMax = dwTimePass;
#endif
	return (nReturn != -1);
}
void C3DTexture::Destroy(void)
{
	if (m_pTexture)
		::Texture_Unload(&m_pTexture);
}

C3DMotion::C3DMotion ()
{
	for ( int n = 0; n < MOTION_MAX; n++ )
		m_motion[n] = 0;
	m_dwMotionNum = 0;
}
C3DMotion::~C3DMotion ()
{
	Destroy ();
}
bool C3DMotion::Create ( char *filename )
{
#ifdef _ANALYSIS_ON
	g_dw3DMotionLoadAmount++;
	DWORD dwTimeAnalysis = ::TimeGet();
#endif
	m_dwMotionNum = 0;
	int nSize ;
	Common_BeforeUseDnp();
	FILE* fp = Common_OpenDnp ( filename, nSize );

	if ( fp )
	{
		ChunkHeader chunk;
		int nOffset = 16 ;

		while ( nOffset < nSize )
		{
			Common_GetChunk ( fp, &chunk );
			nOffset += sizeof(ChunkHeader) ;
			if ( chunk.byChunkID[0] == 'M' &&
				 chunk.byChunkID[1] == 'O' &&
				 chunk.byChunkID[2] == 'T' &&
				 chunk.byChunkID[3] == 'I' )
			{
				if ( !Motion_Load ( &m_motion[m_dwMotionNum], fp ) )
					break;
				m_dwMotionNum++;
			}
			else
			{
				fp = Common_MoveDnpFPtr(fp, chunk.dwChunkSize);
			}
			nOffset += chunk.dwChunkSize ;
		}
	}
	Common_AfterUseDnp();
#ifdef _ANALYSIS_ON
	DWORD dwTimePass = ::TimeGet() - dwTimeAnalysis;
	g_dw3DMotionLoadTime += dwTimePass;
	g_dw3DMotionLoadTimeFrame += dwTimePass;
	if(g_dw3DMotionLoadTimeMax < dwTimePass)
		g_dw3DMotionLoadTimeMax = dwTimePass;
#endif
	return (m_dwMotionNum>0);
}
bool C3DMotion::Destroy ( void )
{
	for ( int n = 0; n < m_dwMotionNum; n++ )
		Motion_Unload ( &m_motion[n] );
	m_dwMotionNum	=0;
	return true;
}
DWORD C3DMotion::GetFrameAmount()
{
	DWORD dwMax	=0;
	for ( int n = 0; n < m_dwMotionNum; n++ )
	{
		dwMax	=__max(dwMax, m_motion[n]->dwFrames);
	}
	return dwMax;
}

C3DObj::C3DObj ()
{
	for ( int n = 0; n < PHY_MAX; n++ )
		m_phy[n] = 0;
	m_dwPhyNum = 0;
}
C3DObj::~C3DObj ()
{
	Destroy ();
}
bool C3DObj::Create ( char *filename )
{
#ifdef _ANALYSIS_ON
	g_dw3DObjLoadAmount++;
	DWORD dwTimeAnalysis = ::TimeGet();
#endif
	if (!filename)
		return false;
	m_dwPhyNum = 0;
	for ( int n = 0; n < PHY_MAX; n++ )
		m_phy[n] = NULL;

	int nSize ;
	Common_BeforeUseDnp();
	FILE* fp = Common_OpenDnp ( filename, nSize );
	if ( fp )
	{
		ChunkHeader chunk;
		int nOffset = 16 ;

		while ( nOffset < nSize )
		{
			Common_GetChunk ( fp, &chunk );
			nOffset += sizeof (ChunkHeader);
			if ( chunk.byChunkID[0] == 'P' &&
				 chunk.byChunkID[1] == 'H' &&
				 chunk.byChunkID[2] == 'Y' &&
				 chunk.byChunkID[3] == ' ' )
			{
				if ( !Phy_Load ( &m_phy[m_dwPhyNum], fp ) )
					break;
				m_dwPhyNum++;
			}
			else
			{
				 fp = Common_MoveDnpFPtr( fp, chunk.dwChunkSize);
			}
			nOffset += chunk.dwChunkSize ;
		}
	}
	Common_AfterUseDnp();
#ifdef _ANALYSIS_ON
	DWORD dwTimePass = ::TimeGet() - dwTimeAnalysis;
	g_dw3DObjLoadTime += dwTimePass;
	g_dw3DObjLoadTimeFrame += dwTimePass;
	if(g_dw3DObjLoadTimeMax < dwTimePass)
		g_dw3DObjLoadTimeMax = dwTimePass;
#endif
	if (m_dwPhyNum > 0)
		return true;
	else
		return false;
}
void C3DObj::Destroy ()
{
	for ( int n = 0; n < m_dwPhyNum; n++ )
		Phy_Unload ( &m_phy[n] );
}
void C3DObj::Move ( float x, float y, float z )
{
	D3DXMATRIXA16 matrix;
	D3DXMatrixIdentity ( &matrix );
	Common_Translate ( &matrix, x, y, z );
	for ( int n = 0; n < m_dwPhyNum; n++ )
	{
		for ( int b = 0; b < m_phy[n]->lpMotion->dwBoneCount; b++ )
			Phy_Muliply ( m_phy[n], b, &matrix );
	}
}
void C3DObj::Rotate	( float x, float y, float z )
{
	D3DXMATRIXA16 matrix;
	D3DXMatrixIdentity ( &matrix );
	Common_Rotate ( &matrix, x, y, z );
	for ( int n = 0; n < m_dwPhyNum; n++ )
	{
		for ( int b = 0; b < m_phy[n]->lpMotion->dwBoneCount; b++ )
			Phy_Muliply ( m_phy[n], b, &matrix );
	}
}
void C3DObj::Scale	( float x, float y, float z )
{
	D3DXMATRIXA16 matrix;
	D3DXMatrixIdentity ( &matrix );
	Common_Scale ( &matrix, x, y, z );
	for ( int n = 0; n < m_dwPhyNum; n++ )
	{
		for ( int b = 0; b < m_phy[n]->lpMotion->dwBoneCount; b++ )
			Phy_Muliply ( m_phy[n], b, &matrix );
	}
}
void C3DObj::SetMotion ( C3DMotion* pMotion )
{
	for ( int n = 0; n < m_dwPhyNum; n++ )
	{
		if ( n < pMotion->m_dwMotionNum )
			m_phy[n]->lpMotion	=pMotion->m_motion[n];
		else
			m_phy[n]->lpMotion	=NULL;
	}
}
void C3DObj::SetARGB ( float alpha, float red, float green, float blue )
{
	for ( int n = 0; n < m_dwPhyNum; n++ )
		Phy_SetColor ( m_phy[n], alpha, red, green, blue );
}
int C3DObj::GetIndexByName ( char *lpName )
{
	for ( int n = 0; n < m_dwPhyNum; n++ )
	{
		if ( stricmp ( m_phy[n]->lpName, lpName ) == 0 )
			return n;
	}
	return -1;
}
void C3DObj::NextFrame ( int nStep )
{
	for ( int n = 0; n < m_dwPhyNum; n++ )
		Phy_NextFrame ( m_phy[n], nStep );
}
void C3DObj::SetFrame (DWORD dwFrame)
{
	for ( int n = 0; n < m_dwPhyNum; n++ )
		Phy_SetFrame ( m_phy[n], dwFrame );
}
void C3DObj::Draw ( int type, float lightx, float lighty, float lightz, float sa, float sr, float sg, float sb )
{
	if (CMyBitmap::s_nShowMode != modeMesh)
		C3DObj::Prepare();
	for ( int n = 0; n < m_dwPhyNum; n++ )
	{
		if ( stricmp( m_phy[n]->lpName, _V_ARMET	) == 0 ||
			stricmp ( m_phy[n]->lpName,	_V_MISC		) == 0 ||
			stricmp ( m_phy[n]->lpName, _V_L_WEAPON ) == 0 ||
			stricmp ( m_phy[n]->lpName, _V_R_WEAPON ) == 0 ||
			stricmp ( m_phy[n]->lpName, _V_L_SHIELD ) == 0 ||
			stricmp ( m_phy[n]->lpName, _V_R_SHIELD ) == 0 ||
			stricmp ( m_phy[n]->lpName, _V_L_SHOE	) == 0 ||
			stricmp ( m_phy[n]->lpName, _V_R_SHOE	) == 0 ||
			stricmp ( m_phy[n]->lpName, _V_PET	) == 0 ||
			stricmp ( m_phy[n]->lpName, _V_BACK	) == 0)
			continue;
		if ( !m_phy[n]->lpMotion )
			return;
		Phy_Calculate ( m_phy[n] );
		Phy_DrawNormal ( m_phy[n] );
	}
}

void C3DObj::DrawAlpha ( int type, float lightx, float lighty, float lightz, float sa, float sr, float sg, float sb, float height )
{
	if (CMyBitmap::s_nShowMode != modeMesh)
		C3DObj::Prepare();
	for ( int n = 0; n < m_dwPhyNum; n++ )
	{
		if ( stricmp( m_phy[n]->lpName,	_V_ARMET	) == 0 ||
			stricmp ( m_phy[n]->lpName,	_V_MISC		) == 0 ||
			stricmp ( m_phy[n]->lpName, _V_L_WEAPON ) == 0 ||
			stricmp ( m_phy[n]->lpName, _V_R_WEAPON ) == 0 ||
			stricmp ( m_phy[n]->lpName, _V_L_SHIELD ) == 0 ||
			stricmp ( m_phy[n]->lpName, _V_R_SHIELD ) == 0 ||
			stricmp ( m_phy[n]->lpName, _V_L_SHOE	) == 0 ||
			stricmp ( m_phy[n]->lpName, _V_R_SHOE	) == 0 ||
			stricmp ( m_phy[n]->lpName, _V_PET	) == 0 ||
			stricmp ( m_phy[n]->lpName, _V_BACK	) == 0)
			continue;
		Phy_DrawAlpha ( m_phy[n], true );
		switch ( type )
		{
		case 2:
			{
				if (!m_phy[n]->lpMotion)
					return;
				D3DXMATRIXA16 matrix;
				D3DXMatrixIdentity ( &matrix );
				Common_Rotate ( &matrix, D3DXToRadian ( -45 ), 0, 0 );
				D3DXVECTOR4	pos;
				pos.x = lightx;
				pos.y = lighty;
				pos.z = lightz;
				pos.w = 1;
				D3DXVec3TransformCoord ( ( D3DXVECTOR3* )&pos, ( D3DXVECTOR3* )&pos, &matrix );
				pos.x += m_x[n];
				pos.z += m_z[n];
				D3DXVECTOR3 point;
				point.x = m_x[n];
				point.y = m_y[n];
				point.z = m_z[n] - height;
				D3DXVECTOR3 normal;
				normal.x = 0;
				normal.y = 0;
				normal.z = -1;
				D3DXVec3TransformCoord ( &normal, &normal, &matrix );
				D3DXVec3Normalize ( &normal, &normal );
				Phy_SetColor ( m_phy[n], sa, sr, sg, sb );
				SetTextureStageState ( 0, D3DTSS_COLOROP, D3DTOP_SELECTARG2 );
				D3DXMatrixIdentity ( &matrix );
				Common_Shadow ( &matrix, &pos, &point, &normal );
				for ( int b = 0; b < m_phy[n]->lpMotion->dwBoneCount; b++ )
					Phy_Muliply ( m_phy[n], b, &matrix );
				Phy_Calculate ( m_phy[n] );
				Phy_DrawNormal ( m_phy[n] );
				Phy_DrawAlpha ( m_phy[n], true );
				SetTextureStageState ( 0, D3DTSS_COLOROP, D3DTOP_MODULATE );
			}
			break;
		};
		for ( n = 0; n < m_dwPhyNum; n++ )
		{
			Phy_SetColor ( m_phy[n], 1.0f, 1.0f, 1.0f, 1.0f );
			Phy_ClearMatrix ( m_phy[n] );
		}
	}
}
void C3DObj::ChangeTexture ( C3DTexture* pTexture, char *objname )
{
	if (!pTexture)
		return;
	if (!objname)
	{
		for (int i=0; i<m_dwPhyNum; i++)
			Phy_ChangeTexture (m_phy[i], pTexture->GetTexture()->nID );
	}
	else
	{
		int nIndex = GetIndexByName ( objname );
		if (nIndex < 0)
			nIndex = 0;
		Phy_ChangeTexture (m_phy[nIndex], pTexture->GetTexture()->nID );
	}
}
void C3DObj::Prepare ( void )
{
	Phy_Prepare ();
	CMyBitmap::s_nShowMode	=modeMesh;
}
void C3DObj::ClearMatrix ( void )
{
	for (int n = 0; n < m_dwPhyNum; n++)
	{
		Phy_ClearMatrix (m_phy[n]);
	}
}
