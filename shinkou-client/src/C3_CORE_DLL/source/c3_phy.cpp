#include "c3_phy.h"
#include "c3_main.h"
#include "c3_datafile.h"

C3_CORE_DLL_API
void Motion_Clear ( C3Motion *lpMotion )
{
	lpMotion->dwBoneCount = 0;
	lpMotion->dwFrames = 0;
	lpMotion->nFrame = 0;

	lpMotion->dwKeyFrames = 0;
	lpMotion->lpKeyFrame = 0;

	lpMotion->matrix = 0;
	lpMotion->nFrame = 0;
	lpMotion->dwMorphCount = 0;
	lpMotion->lpMorph = 0;
}

C3_CORE_DLL_API
BOOL Motion_LoadPack ( C3Motion **lpMotion, HANDLE f )
{
	*lpMotion = new C3Motion;
	Motion_Clear ( *lpMotion );
	DWORD bytes ;

	ReadFile ( f, &( *lpMotion )->dwBoneCount, sizeof ( DWORD ), &bytes, 0 ) ;

	ReadFile ( f, &( *lpMotion )->dwFrames, sizeof ( DWORD ), &bytes, 0 ) ;

	( *lpMotion )->matrix = new D3DXMATRIXA16[( *lpMotion )->dwBoneCount];
	for ( DWORD n = 0; n < ( *lpMotion )->dwBoneCount; n++ )
		D3DXMatrixIdentity ( &( *lpMotion )->matrix[n] );

	char kf[4];
	ReadFile ( f, kf, sizeof ( char ) * 4, &bytes, 0 ) ;
	if ( kf[0] == 'K' &&
		 kf[1] == 'K' &&
		 kf[2] == 'E' &&
		 kf[3] == 'Y' )
	{
		ReadFile ( f, &( *lpMotion )->dwKeyFrames, sizeof ( DWORD ), &bytes, 0 ) ;
		( *lpMotion )->lpKeyFrame = new C3KeyFrame[( *lpMotion )->dwKeyFrames];

		for ( DWORD kk = 0; kk < ( *lpMotion )->dwKeyFrames; kk++ )
		{
			ReadFile ( f,
					   &( *lpMotion )->lpKeyFrame[kk].pos,
					   sizeof ( DWORD ),
					   &bytes,
					   0 ) ;

			( *lpMotion )->lpKeyFrame[kk].matrix = new D3DXMATRIXA16[( *lpMotion )->dwBoneCount];
			ReadFile ( f,
					   ( *lpMotion )->lpKeyFrame[kk].matrix,
					   sizeof ( D3DXMATRIX ),	
					   &bytes,
					   0 ) ;
		}
	}
	else
	{
		SetFilePointer ( f, -4, 0, FILE_CURRENT ) ;
		( *lpMotion )->dwKeyFrames = ( *lpMotion )->dwFrames;
		( *lpMotion )->lpKeyFrame = new C3KeyFrame[( *lpMotion )->dwFrames];

		for ( DWORD kk = 0; kk < ( *lpMotion )->dwFrames; kk++ )
		{
			( *lpMotion )->lpKeyFrame[kk].pos = kk;
			( *lpMotion )->lpKeyFrame[kk].matrix = new D3DXMATRIXA16[( *lpMotion )->dwBoneCount];
		}
		for ( DWORD bb = 0; bb < ( *lpMotion )->dwBoneCount; bb++ )
		{
			for ( DWORD kk = 0; kk < ( *lpMotion )->dwFrames; kk++ )
			{
				ReadFile ( f,
						   ( *lpMotion )->lpKeyFrame[kk].matrix[bb],
						   sizeof ( D3DXMATRIX ),	
						   &bytes,
						   0 ) ;
			}
		}
	}

	ReadFile ( f, &( *lpMotion )->dwMorphCount, sizeof ( DWORD ), &bytes, 0 ) ;

	( *lpMotion )->lpMorph = new float[( *lpMotion )->dwMorphCount * ( *lpMotion )->dwFrames];
	ReadFile (	f,
				( *lpMotion )->lpMorph,
				sizeof ( float ) * ( *lpMotion )->dwMorphCount * ( *lpMotion )->dwFrames,
				&bytes,
				0 ) ;
	return true ;
}

C3_CORE_DLL_API
BOOL Motion_Load ( C3Motion **lpMotion, FILE *file )
{
	*lpMotion = new C3Motion;
	Motion_Clear ( *lpMotion );
	
	fread ( &( *lpMotion )->dwBoneCount, sizeof ( DWORD ), 1, file );
	
	fread ( &( *lpMotion )->dwFrames, sizeof ( DWORD ), 1, file );
	
	( *lpMotion )->matrix = new D3DXMATRIXA16[( *lpMotion )->dwBoneCount];
	for ( DWORD n = 0; n < ( *lpMotion )->dwBoneCount; n++ )
		D3DXMatrixIdentity ( &( *lpMotion )->matrix[n] );
	
	char kf[4];
	fread ( kf, sizeof ( char ), 4, file );
	if ( kf[0] == 'K' &&
		kf[1] == 'K' &&
		kf[2] == 'E' &&
		kf[3] == 'Y' )
	{
		fread ( &( *lpMotion )->dwKeyFrames, sizeof ( DWORD ), 1, file );
		( *lpMotion )->lpKeyFrame = new C3KeyFrame[( *lpMotion )->dwKeyFrames];
		
		for ( DWORD kk = 0; kk < ( *lpMotion )->dwKeyFrames; kk++ )
		{
			fread ( &( *lpMotion )->lpKeyFrame[kk].pos,
				sizeof ( DWORD ),
				1,
				file );
			
			( *lpMotion )->lpKeyFrame[kk].matrix = new D3DXMATRIXA16[( *lpMotion )->dwBoneCount];
			fread ( ( *lpMotion )->lpKeyFrame[kk].matrix,
				sizeof ( D3DXMATRIX ),
				( *lpMotion )->dwBoneCount,
				file );
		}
	}
	else
	{
		fseek ( file, -4, SEEK_CUR );

		( *lpMotion )->dwKeyFrames = ( *lpMotion )->dwFrames;
		( *lpMotion )->lpKeyFrame = new C3KeyFrame[( *lpMotion )->dwFrames];

		for ( DWORD kk = 0; kk < ( *lpMotion )->dwFrames; kk++ )
		{
			( *lpMotion )->lpKeyFrame[kk].pos = kk;
			( *lpMotion )->lpKeyFrame[kk].matrix = new D3DXMATRIXA16[( *lpMotion )->dwBoneCount];
		}
		for ( DWORD bb = 0; bb < ( *lpMotion )->dwBoneCount; bb++ )
		{
			for ( DWORD kk = 0; kk < ( *lpMotion )->dwFrames; kk++ )
			{
				fread ( ( *lpMotion )->lpKeyFrame[kk].matrix[bb],
					sizeof ( D3DXMATRIX ),
					1,
					file );
			}
		}
	}

	fread ( &( *lpMotion )->dwMorphCount, sizeof ( DWORD ), 1, file );
	
	( *lpMotion )->lpMorph = new float[( *lpMotion )->dwMorphCount * ( *lpMotion )->dwFrames];
	fread ( ( *lpMotion )->lpMorph,
			sizeof ( float ),
			( *lpMotion )->dwMorphCount * ( *lpMotion )->dwFrames,
			file );
	return true;
}

C3_CORE_DLL_API
BOOL Motion_Save ( char *lpName, C3Motion *lpMotion, BOOL bNew )
{
	FILE *file = fopen ( lpName, bNew ? "w+b" : "r+b" );
	if ( !file )
		return false;
	fseek ( file, 0, SEEK_END );

	ChunkHeader chunk;
	chunk.byChunkID[0] = 'M';
	chunk.byChunkID[1] = 'O';
	chunk.byChunkID[2] = 'T';
	chunk.byChunkID[3] = 'I';
	chunk.dwChunkSize = 0;
	fwrite ( &chunk, sizeof ( chunk ), 1, file );

	fwrite ( &lpMotion->dwBoneCount, sizeof ( DWORD ), 1, file );
	chunk.dwChunkSize += sizeof ( DWORD );

	fwrite ( &lpMotion->dwFrames, sizeof ( DWORD ), 1, file );
	chunk.dwChunkSize += sizeof ( DWORD );

	char kf[4];
	kf[0] = 'K';
	kf[1] = 'K';
	kf[2] = 'E';
	kf[3] = 'Y';

	fwrite ( kf, sizeof ( char ), 4, file );
	chunk.dwChunkSize += sizeof ( char ) * 4;

	fwrite ( &lpMotion->dwKeyFrames,
			 sizeof ( DWORD ),
			 1,
			 file );
	chunk.dwChunkSize += sizeof ( DWORD );

	for ( DWORD kk = 0; kk < lpMotion->dwKeyFrames; kk++ )
	{
		fwrite ( &lpMotion->lpKeyFrame[kk].pos,
				 sizeof ( DWORD ),
				 1,
				 file );
		chunk.dwChunkSize += sizeof ( DWORD );

		fwrite ( lpMotion->lpKeyFrame[kk].matrix,
				 sizeof ( D3DXMATRIXA16 ),
				 lpMotion->dwBoneCount,
				 file );
		chunk.dwChunkSize += sizeof ( D3DXMATRIX ) * lpMotion->dwBoneCount;
	}

	fwrite ( &lpMotion->dwMorphCount, sizeof ( DWORD ), 1, file );
	chunk.dwChunkSize += sizeof ( DWORD );

	fwrite ( lpMotion->lpMorph,
			 sizeof ( float ),
			 lpMotion->dwMorphCount * lpMotion->dwFrames,
			 file );
	chunk.dwChunkSize += sizeof ( float ) * lpMotion->dwMorphCount * lpMotion->dwFrames;

	fseek ( file, -( int )( chunk.dwChunkSize + sizeof ( chunk ) ), SEEK_CUR );
	fwrite ( &chunk, sizeof ( chunk ), 1, file );
	fseek ( file, 0, SEEK_END );

	fclose ( file );
	return true;
}

C3_CORE_DLL_API
void Motion_Unload ( C3Motion **lpMotion )
{
	for ( DWORD kk = 0; kk < ( *lpMotion )->dwKeyFrames; kk++ )
	{
		SafeDeleteEx ( ( *lpMotion )->lpKeyFrame[kk].matrix );
	}
	SafeDeleteEx ( ( *lpMotion )->lpKeyFrame );

	SafeDeleteEx ( ( *lpMotion )->matrix );
	SafeDeleteEx ( ( *lpMotion )->lpMorph );

	SafeDelete ( *lpMotion );
}

C3_CORE_DLL_API
void Motion_GetMatrix ( C3Motion *lpMotion, DWORD dwBone, D3DXMATRIXA16 
*lpMatrix )
{
	int sindex = -1;
	int eindex = -1;
	for ( int n = 0; n < ( int )lpMotion->dwKeyFrames; n++ )
	{
		if ( lpMotion->lpKeyFrame[n].pos <= ( DWORD )lpMotion->nFrame )
		{
			if ( sindex == -1 || n > sindex)
				sindex = n;
		}
		if ( lpMotion->lpKeyFrame[n].pos > ( DWORD )lpMotion->nFrame )
		{
			if ( eindex == -1 || n < eindex )
				eindex = n;
		}
	}
	if ( sindex == -1 && eindex > -1 )
	{
		*lpMatrix = lpMotion->lpKeyFrame[eindex].matrix[dwBone];
	}
	else
	if ( sindex > -1 && eindex == -1 )
	{
		*lpMatrix = lpMotion->lpKeyFrame[sindex].matrix[dwBone];
	}
	else
	if ( sindex > -1 && eindex > -1 )
	{
		*lpMatrix = lpMotion->lpKeyFrame[sindex].matrix[dwBone] + 
				   ( ( float )( lpMotion->nFrame - lpMotion->lpKeyFrame[sindex].pos ) / ( float )( lpMotion->lpKeyFrame[eindex].pos - lpMotion->lpKeyFrame[sindex].pos ) ) * 
				   ( lpMotion->lpKeyFrame[eindex].matrix[dwBone] - lpMotion->lpKeyFrame[sindex].matrix[dwBone] );
	}
}

C3_CORE_DLL_API
void Phy_Clear ( C3Phy *lpPhy )
{
	lpPhy->lpName = 0;

	lpPhy->dwBlendCount = 0;

	lpPhy->dwNVecCount = 0;
	lpPhy->dwAVecCount = 0;
	lpPhy->lpVB = 0;
	lpPhy->vb = 0;

	lpPhy->dwNTriCount = 0;
	lpPhy->dwATriCount = 0;
	lpPhy->lpIB = 0;
	lpPhy->ib = 0;

	lpPhy->lpTexName = 0;
	lpPhy->nTex = -1;

	lpPhy->bboxMin.x = lpPhy->bboxMin.y = lpPhy->bboxMin.z = 0;
	lpPhy->bboxMax.x = lpPhy->bboxMax.y = lpPhy->bboxMax.z = 0;

	lpPhy->lpMotion = 0;

	lpPhy->fA = lpPhy->fR = lpPhy->fG = lpPhy->fB = 1.0f;
	lpPhy->bDraw = true;
	lpPhy->dwTexRow = 1;
	lpPhy->uvstep.x = 0;
	lpPhy->uvstep.y = 0;

	D3DXMatrixIdentity ( &lpPhy->InitMatrix );
}

C3_CORE_DLL_API
BOOL Phy_Load ( C3Phy **lpPhy, FILE *file, BOOL bTex )
{
	*lpPhy = new C3Phy;
	Phy_Clear ( *lpPhy );

	DWORD temp;
	fread ( &temp, sizeof ( unsigned long ), 1, file );
	( *lpPhy )->lpName = new char[temp + 1];
	fread ( ( *lpPhy )->lpName, 1, temp, file );
	( *lpPhy )->lpName[temp] = '\0';

	fread ( &( *lpPhy )->dwBlendCount, sizeof ( DWORD ), 1, file );

	fread ( &( *lpPhy )->dwNVecCount, sizeof ( DWORD ), 1, file );
	fread ( &( *lpPhy )->dwAVecCount, sizeof ( DWORD ), 1, file );

	if ( FAILED ( g_D3DDevice->CreateVertexBuffer ( ( ( *lpPhy )->dwNVecCount + ( *lpPhy )->dwAVecCount ) * sizeof ( PhyOutVertex ),
													D3DUSAGE_WRITEONLY,
													0,
													D3DPOOL_MANAGED,
													&( *lpPhy )->vb, NULL ) ) )
		return false;

	( *lpPhy )->lpVB = new PhyVertex[( *lpPhy )->dwNVecCount + ( *lpPhy )->dwAVecCount];
	fread ( ( *lpPhy )->lpVB,
			sizeof ( PhyVertex ),
			( *lpPhy )->dwNVecCount + ( *lpPhy )->dwAVecCount,
			file );

	PhyOutVertex *vertex;
	if ( FAILED ( ( *lpPhy )->vb->Lock ( 0,
										 0,
										 ( void** )&vertex,
										 D3DLOCK_NOSYSLOCK ) ) )
		return false;

	for ( DWORD n = 0; n < ( *lpPhy )->dwNVecCount + ( *lpPhy )->dwAVecCount; n++ )
	{
		vertex[n].color = D3DCOLOR_XRGB ( 255, 255, 255 );
		vertex[n].u = ( *lpPhy )->lpVB[n].u;
		vertex[n].v = ( *lpPhy )->lpVB[n].v;
	}

	if ( FAILED ( ( *lpPhy )->vb->Unlock () ) )
		return false;

	fread ( &( *lpPhy )->dwNTriCount, sizeof ( DWORD ), 1, file );
	fread ( &( *lpPhy )->dwATriCount, sizeof ( DWORD ), 1, file );
	if ( FAILED ( g_D3DDevice->CreateIndexBuffer ( ( ( *lpPhy )->dwNTriCount + ( *lpPhy )->dwATriCount ) * sizeof ( WORD ) * 3,
												   D3DUSAGE_WRITEONLY,
												   D3DFMT_INDEX16,
												   D3DPOOL_MANAGED,
												   &( *lpPhy )->ib, NULL ) ) )
		return false;

	WORD *tri;
	if ( FAILED ( ( *lpPhy )->ib->Lock ( 0,
									0,
									( void** )&tri,
									D3DLOCK_NOSYSLOCK ) ) )
		return false;
	fread ( tri, sizeof ( WORD ), ( ( *lpPhy )->dwNTriCount + ( *lpPhy )->dwATriCount ) * 3, file );

	if ( FAILED ( ( *lpPhy )->ib->Unlock () ) )
		return false;

	fread ( &temp, sizeof ( DWORD ), 1, file );
	( *lpPhy )->lpTexName = new char[temp + 1];
	fread ( ( *lpPhy )->lpTexName, 1, temp, file );
	( *lpPhy )->lpTexName[temp] = '\0';
	if ( bTex )
	{
		C3Texture *tex;
		( *lpPhy )->nTex = Texture_Load ( &tex, ( *lpPhy )->lpTexName );
		if ( ( *lpPhy )->nTex == -1 )
			return false;
	}

	fread ( &( *lpPhy )->bboxMin, sizeof ( D3DXVECTOR3 ), 1, file );
	fread ( &( *lpPhy )->bboxMax, sizeof ( D3DXVECTOR3 ), 1, file );

	fread ( &( *lpPhy )->InitMatrix, sizeof ( D3DXMATRIXA16 ), 1, file );

	fread ( &( *lpPhy )->dwTexRow, sizeof ( DWORD ), 1, file );

	fread ( &( *lpPhy )->Key.dwAlphas, sizeof ( DWORD ), 1, file );
	( *lpPhy )->Key.lpAlphas = new C3Frame[( *lpPhy )->Key.dwAlphas];
	fread ( ( *lpPhy )->Key.lpAlphas, sizeof ( C3Frame ), ( *lpPhy )->Key.dwAlphas, file );

	fread ( &( *lpPhy )->Key.dwDraws, sizeof ( DWORD ), 1, file );
	( *lpPhy )->Key.lpDraws = new C3Frame[( *lpPhy )->Key.dwDraws];
	fread ( ( *lpPhy )->Key.lpDraws, sizeof ( C3Frame ), ( *lpPhy )->Key.dwDraws, file );

	fread ( &( *lpPhy )->Key.dwChangeTexs, sizeof ( DWORD ), 1, file );
	( *lpPhy )->Key.lpChangeTexs = new C3Frame[( *lpPhy )->Key.dwChangeTexs];
	fread ( ( *lpPhy )->Key.lpChangeTexs, sizeof ( C3Frame ), ( *lpPhy )->Key.dwChangeTexs, file );

	char flag[4];
	fread ( flag, sizeof ( char ), 4, file );

	if ( flag[0] == 'S' &&
		 flag[1] == 'T' &&
		 flag[2] == 'E' &&
		 flag[3] == 'P' )
	{
		fread ( &( *lpPhy )->uvstep.x, sizeof ( float ), 1, file );
		fread ( &( *lpPhy )->uvstep.y, sizeof ( float ), 1, file );
	}
	else
		fseek ( file, -4, SEEK_CUR ) ;

	Phy_SetColor ( *lpPhy, 1, 1, 1, 1 );
	return true;
}

C3_CORE_DLL_API
BOOL Phy_LoadPack ( C3Phy **lpPhy, HANDLE f, BOOL bTex )
{
	*lpPhy = new C3Phy;
	Phy_Clear ( *lpPhy );
	DWORD bytes ;

	DWORD temp;
	ReadFile ( f, &temp, sizeof ( unsigned long ), &bytes, 0 ) ;
	( *lpPhy )->lpName = new char[temp + 1];
	ReadFile ( f, ( *lpPhy )->lpName, temp, &bytes, 0 ) ;
	( *lpPhy )->lpName[temp] = '\0';

	ReadFile ( f, &( *lpPhy )->dwBlendCount, sizeof ( DWORD ), &bytes, 0 ) ;

	ReadFile ( f, &( *lpPhy )->dwNVecCount , sizeof ( DWORD ), &bytes, 0 ) ;
	ReadFile ( f, &( *lpPhy )->dwAVecCount , sizeof ( DWORD ), &bytes, 0 ) ;

	if ( FAILED ( g_D3DDevice->CreateVertexBuffer ( ( ( *lpPhy )->dwNVecCount + ( *lpPhy )->dwAVecCount ) * sizeof ( PhyOutVertex ),
													D3DUSAGE_WRITEONLY,
													0,
													D3DPOOL_MANAGED,
													&( *lpPhy )->vb, NULL ) ) )
		return false;

	( *lpPhy )->lpVB = new PhyVertex[( *lpPhy )->dwNVecCount + ( *lpPhy )->dwAVecCount];
	ReadFile (	f,
				( *lpPhy )->lpVB,
				sizeof ( PhyVertex ) * ( ( *lpPhy )->dwNVecCount + ( *lpPhy )->dwAVecCount ),
				&bytes,
				0 ) ;

	PhyOutVertex *vertex;
	if ( FAILED ( ( *lpPhy )->vb->Lock ( 0,
										 0,
										 ( void** )&vertex,
										 D3DLOCK_NOSYSLOCK ) ) )
		return false;

	for ( DWORD n = 0; n < ( *lpPhy )->dwNVecCount + ( *lpPhy )->dwAVecCount; n++ )
	{
		vertex[n].color = D3DCOLOR_XRGB ( 255, 255, 255 );
		vertex[n].u = ( *lpPhy )->lpVB[n].u;
		vertex[n].v = ( *lpPhy )->lpVB[n].v;
	}

	if ( FAILED ( ( *lpPhy )->vb->Unlock () ) )
		return false;

	ReadFile ( f, &( *lpPhy )->dwNTriCount, sizeof ( DWORD ), &bytes, 0 ) ;
	ReadFile ( f, &( *lpPhy )->dwATriCount, sizeof ( DWORD ), &bytes, 0 ) ;

	if ( FAILED ( g_D3DDevice->CreateIndexBuffer ( ( ( *lpPhy )->dwNTriCount + ( *lpPhy )->dwATriCount ) * sizeof ( WORD ) * 3,
												   D3DUSAGE_WRITEONLY,
												   D3DFMT_INDEX16,
												   D3DPOOL_MANAGED,
												   &( *lpPhy )->ib, NULL ) ) )
		return false;

	WORD *tri;
	if ( FAILED ( ( *lpPhy )->ib->Lock ( 0,
										 0,
										 ( void** )&tri,
										 D3DLOCK_NOSYSLOCK ) ) )
		return false;

	ReadFile (	f,
				tri,
				sizeof ( WORD ) * ( ( ( *lpPhy )->dwNTriCount + ( *lpPhy )->dwATriCount ) * 3 ),
				&bytes,
				0 ) ;
	
	if ( FAILED ( ( *lpPhy )->ib->Unlock () ) )
		return false;

	ReadFile ( f, &temp, sizeof (DWORD ), &bytes, 0 ) ;
	( *lpPhy )->lpTexName = new char[temp + 1];
	ReadFile ( f, ( *lpPhy )->lpTexName, temp, &bytes, 0 ) ;
	( *lpPhy )->lpTexName[temp] = '\0';

	if ( bTex)
	{
		C3Texture *tex;
		( *lpPhy )->nTex = Texture_Load ( &tex, ( *lpPhy )->lpTexName );
		if ( ( *lpPhy )->nTex == -1 )
			return false;
	}

	ReadFile ( f, &( *lpPhy )->bboxMin, sizeof ( D3DXVECTOR3 ), &bytes, 0 ) ;
	ReadFile ( f, &( *lpPhy )->bboxMax, sizeof ( D3DXVECTOR3 ), &bytes, 0 ) ;
	ReadFile ( f, &( *lpPhy )->InitMatrix, sizeof ( D3DXMATRIXA16), &bytes, 0 ) ;
	
	ReadFile ( f, &( *lpPhy )->dwTexRow, sizeof ( DWORD ), &bytes, 0 ) ;
	ReadFile ( f, &( *lpPhy )->Key.dwAlphas, sizeof ( DWORD ), &bytes, 0 );
	( *lpPhy )->Key.lpAlphas = new C3Frame[( *lpPhy )->Key.dwAlphas];
	ReadFile ( f,
			   ( *lpPhy )->Key.lpAlphas, 
			   sizeof ( C3Frame ) * ( *lpPhy )->Key.dwAlphas,
			   &bytes, 
			   0 );
	ReadFile ( f, &( *lpPhy )->Key.dwDraws, sizeof ( DWORD ), &bytes, 0 );
	( *lpPhy )->Key.lpDraws = new C3Frame[( *lpPhy )->Key.dwDraws];
	ReadFile ( f,
			   ( *lpPhy )->Key.lpDraws,
			   sizeof ( C3Frame ) * ( *lpPhy )->Key.dwDraws,
			   &bytes,
			   0 );
	ReadFile ( f, &( *lpPhy )->Key.dwChangeTexs, sizeof ( DWORD ), &bytes, 0 );
	( *lpPhy )->Key.lpChangeTexs = new C3Frame[( *lpPhy )->Key.dwChangeTexs];
	ReadFile ( f,
			   ( *lpPhy )->Key.lpChangeTexs,
			   sizeof ( C3Frame ) * ( *lpPhy )->Key.dwChangeTexs,
			   &bytes,
			   0 );
	
	char flag[4];
	ReadFile ( f, flag, sizeof ( char ) * 4, &bytes, 0 );
	if ( flag[0] == 'S' &&
		 flag[1] == 'T' &&
		 flag[2] == 'E' &&
		 flag[3] == 'P' )
	{
		ReadFile ( f, &( *lpPhy )->uvstep.x, sizeof ( float ), &bytes, 0 );
		ReadFile ( f, &( *lpPhy )->uvstep.y, sizeof ( float ), &bytes, 0 );
	}
	else
		SetFilePointer ( f, -4, 0, FILE_CURRENT ) ;
	Phy_SetColor ( *lpPhy, 1, 1, 1, 1 ) ;
	return true ;
}

C3_CORE_DLL_API
BOOL Phy_Save ( char *lpName, C3Phy *lpPhy, BOOL bNew )
{
	FILE *file = fopen ( lpName, bNew ? "w+b" : "r+b" );
	if ( !file )
		return false;
	fseek ( file, 0, SEEK_END );

	ChunkHeader chunk;
	chunk.byChunkID[0] = 'P';
	chunk.byChunkID[1] = 'H';
	chunk.byChunkID[2] = 'Y';
	chunk.byChunkID[3] = ' ';
	chunk.dwChunkSize = 0;
	fwrite ( &chunk, sizeof ( chunk ), 1, file );

	DWORD length = strlen ( lpPhy->lpName );
	fwrite ( &length, sizeof ( DWORD ), 1, file );
	chunk.dwChunkSize += sizeof ( DWORD );

	fwrite ( lpPhy->lpName, sizeof ( char ), length, file );
	chunk.dwChunkSize += sizeof ( char ) * length;

	fwrite ( &lpPhy->dwBlendCount, sizeof ( DWORD ), 1, file );
	chunk.dwChunkSize += sizeof ( DWORD );

	fwrite ( &lpPhy->dwNVecCount, sizeof ( DWORD ), 1, file );
	chunk.dwChunkSize += sizeof ( DWORD );
	fwrite ( &lpPhy->dwAVecCount, sizeof ( DWORD ), 1, file );
	chunk.dwChunkSize += sizeof ( DWORD );

	fwrite ( lpPhy->lpVB,
			 sizeof ( PhyVertex ),
			 lpPhy->dwNVecCount + lpPhy->dwAVecCount,
			 file );
	chunk.dwChunkSize += sizeof ( PhyVertex ) * ( lpPhy->dwNVecCount + 
lpPhy->dwAVecCount );

	fwrite ( &lpPhy->dwNTriCount, sizeof ( DWORD ), 1, file );
	chunk.dwChunkSize += sizeof ( DWORD );
	fwrite ( &lpPhy->dwATriCount, sizeof ( DWORD ), 1, file );
	chunk.dwChunkSize += sizeof ( DWORD );
	if ( lpPhy->lpIB )
		fwrite ( lpPhy->lpIB, sizeof ( WORD ), ( lpPhy->dwNTriCount + 
lpPhy->dwATriCount ) * 3, file );
	else
	if ( lpPhy->ib )
	{
		WORD *tri;
		if ( FAILED ( lpPhy->ib->Lock ( 0,
										0,
										( void** )&tri,
										D3DLOCK_NOSYSLOCK ) ) )
			return false;
		fwrite ( tri, sizeof ( WORD ), ( lpPhy->dwNTriCount + lpPhy->dwATriCount ) 
* 3, file );
		if ( FAILED ( lpPhy->ib->Unlock () ) )
			return false;
	}
	chunk.dwChunkSize += sizeof ( WORD ) * ( lpPhy->dwNTriCount + 
lpPhy->dwATriCount ) * 3;

	length = strlen ( lpPhy->lpTexName );
	fwrite ( &length, sizeof ( DWORD ), 1, file );
	chunk.dwChunkSize += sizeof ( DWORD );

	fwrite ( lpPhy->lpTexName, sizeof ( char ), length, file );
	chunk.dwChunkSize += sizeof ( char ) * length;

	fwrite ( &lpPhy->bboxMin, sizeof ( D3DXVECTOR3 ), 1, file );
	chunk.dwChunkSize += sizeof ( D3DXVECTOR3 );

	fwrite ( &lpPhy->bboxMax, sizeof ( D3DXVECTOR3 ), 1, file );
	chunk.dwChunkSize += sizeof ( D3DXVECTOR3 );

	fwrite ( &lpPhy->InitMatrix, sizeof ( D3DXMATRIXA16 ), 1, file );
	chunk.dwChunkSize += sizeof ( D3DXMATRIXA16 );

	fwrite ( &lpPhy->dwTexRow, sizeof ( DWORD ), 1, file );
	chunk.dwChunkSize += sizeof ( DWORD );

	fwrite ( &lpPhy->Key.dwAlphas, sizeof ( DWORD ), 1, file );
	chunk.dwChunkSize += sizeof ( DWORD );

	fwrite ( lpPhy->Key.lpAlphas, sizeof ( C3Frame ), lpPhy->Key.dwAlphas, file 
);
	chunk.dwChunkSize += sizeof ( C3Frame ) * lpPhy->Key.dwAlphas;

	fwrite ( &lpPhy->Key.dwDraws, sizeof ( DWORD ), 1, file );
	chunk.dwChunkSize += sizeof ( DWORD );

	fwrite ( lpPhy->Key.lpDraws, sizeof ( C3Frame ), lpPhy->Key.dwDraws, file 
);
	chunk.dwChunkSize += sizeof ( C3Frame ) * lpPhy->Key.dwDraws;

	fwrite ( &lpPhy->Key.dwChangeTexs, sizeof ( DWORD ), 1, file );
	chunk.dwChunkSize += sizeof ( DWORD );

	fwrite ( lpPhy->Key.lpChangeTexs, sizeof ( C3Frame ), 
lpPhy->Key.dwChangeTexs, file );
	chunk.dwChunkSize += sizeof ( C3Frame ) * lpPhy->Key.dwChangeTexs;


	char flag[4];
	flag[0] = 'S';
	flag[1] = 'T';
	flag[2] = 'E';
	flag[3] = 'P';

	fwrite ( flag, sizeof ( char ), 4, file );
	chunk.dwChunkSize += sizeof ( char ) * 4;

	fwrite ( &lpPhy->uvstep.x, sizeof ( float ), 1, file );
	chunk.dwChunkSize += sizeof ( float );

	fwrite ( &lpPhy->uvstep.y, sizeof ( float ), 1, file );
	chunk.dwChunkSize += sizeof ( float );

	fseek ( file, -( int )( chunk.dwChunkSize + sizeof ( chunk ) ), SEEK_CUR );
	fwrite ( &chunk, sizeof ( chunk ), 1, file );
	fseek ( file, 0, SEEK_END );

	fclose ( file );
	return true;
}
C3_CORE_DLL_API
void Phy_Unload ( C3Phy **lpPhy )
{
	SafeDeleteEx ( ( *lpPhy )->lpName );
	SafeDeleteEx ( ( *lpPhy )->lpVB );
	SafeRelease ( ( *lpPhy )->vb );
	SafeDeleteEx ( ( *lpPhy )->lpIB );
	SafeRelease ( ( *lpPhy )->ib );
	SafeDeleteEx ( ( *lpPhy )->lpTexName );


	SafeDeleteEx ( ( *lpPhy )->Key.lpAlphas );
	SafeDeleteEx ( ( *lpPhy )->Key.lpDraws );
	SafeDeleteEx ( ( *lpPhy )->Key.lpChangeTexs );

	SafeDelete ( *lpPhy );
}
C3_CORE_DLL_API
void Phy_Prepare ( void )
{
	SetRenderState ( D3DRS_ZENABLE, true );
	SetRenderState ( D3DRS_ZWRITEENABLE, true );
	SetRenderState ( D3DRS_SHADEMODE, D3DSHADE_GOURAUD );
	SetRenderState ( D3DRS_DITHERENABLE, true );
	SetRenderState ( D3DRS_CULLMODE, D3DCULL_CW );
	SetRenderState ( D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_COLOR2 );
	SetRenderState ( D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_COLOR2 );

	SetTextureStageState ( 0, D3DTSS_COLORARG1, D3DTA_TEXTURE );
	SetTextureStageState ( 0, D3DTSS_COLORARG2, D3DTA_DIFFUSE );
	SetTextureStageState ( 0, D3DTSS_COLOROP, D3DTOP_MODULATE );

	SetTextureStageState ( 0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE );
	SetTextureStageState ( 0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE );
	SetTextureStageState ( 0, D3DTSS_ALPHAOP, D3DTOP_MODULATE );

	g_D3DDevice->SetSamplerState ( 0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR );
	g_D3DDevice->SetSamplerState ( 0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR );
	g_D3DDevice->SetSamplerState ( 0, D3DSAMP_MIPFILTER, D3DTEXF_NONE );

	SetTextureStageState ( 1, D3DTSS_COLORARG1, D3DTA_TEXTURE );
	SetTextureStageState ( 1, D3DTSS_COLORARG2, D3DTA_CURRENT );
	SetTextureStageState ( 1, D3DTSS_COLOROP, D3DTOP_DISABLE );

	SetTextureStageState ( 1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE );
	SetTextureStageState ( 1, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE );
	SetTextureStageState ( 1, D3DTSS_ALPHAOP, D3DTOP_DISABLE );

	g_D3DDevice->SetSamplerState ( 1, D3DSAMP_MINFILTER, D3DTEXF_NONE );
	g_D3DDevice->SetSamplerState ( 1, D3DSAMP_MAGFILTER, D3DTEXF_NONE );
	g_D3DDevice->SetSamplerState ( 1, D3DSAMP_MIPFILTER, D3DTEXF_NONE );
}
C3_CORE_DLL_API
BOOL Phy_Calculate ( C3Phy *lpPhy )
{
	float alpha;
	if ( Key_ProcessAlpha ( &lpPhy->Key, lpPhy->lpMotion->nFrame, 
lpPhy->lpMotion->dwFrames, &alpha ) )
		lpPhy->fA = alpha;

	BOOL draw;
	if ( Key_ProcessDraw ( &lpPhy->Key, lpPhy->lpMotion->nFrame, &draw ) )
		lpPhy->bDraw = draw;

	int tex = -1;
	Key_ProcessChangeTex ( &lpPhy->Key, lpPhy->lpMotion->nFrame, &tex );

	if ( !lpPhy->bDraw )
		return true;


	PhyOutVertex *vertex;
	if ( FAILED ( lpPhy->vb->Lock ( 0,
									0,
									( void** )&vertex,
									D3DLOCK_NOSYSLOCK ) ) )
		return false;

	D3DXMATRIX *bone = new D3DXMATRIX[lpPhy->lpMotion->dwBoneCount];
	for ( DWORD b = 0; b < lpPhy->lpMotion->dwBoneCount; b++ )
	{
		D3DXMATRIXA16 mm;
		Motion_GetMatrix ( lpPhy->lpMotion, b, &mm );
		D3DXMatrixMultiply ( &bone[b],
							 &lpPhy->InitMatrix, 
							 &mm );

		D3DXMatrixMultiply ( &bone[b],
							 &bone[b],
							 &lpPhy->lpMotion->matrix[b] );
	}

	for ( DWORD v = 0; v < lpPhy->dwNVecCount + lpPhy->dwAVecCount; v++ )
	{
		D3DXVECTOR3 mix = lpPhy->lpVB[v].pos[0];

		D3DXVECTOR3 vec;

		vertex[v].x = 0;
		vertex[v].y = 0;
		vertex[v].z = 0;

		for ( int l = 0; l < 2; l++ )
		{
			DWORD index = lpPhy->lpVB[v].index[l];
			float weight = lpPhy->lpVB[v].weight[l];

			if ( lpPhy->lpVB[v].weight[l] > 0 )
			{
				D3DXVec3TransformCoord ( &vec,
										 &mix,
										 &bone[index] );

				D3DXVec3Add ( ( D3DXVECTOR3* )&vertex[v],
							  ( D3DXVECTOR3* )&vertex[v],
							  &vec );
				break;
			}
		}

		vertex[v].x = vertex[v].x + lpPhy->uvstep.x;
		vertex[v].y = vertex[v].y + lpPhy->uvstep.y;

		if ( tex > -1 )
		{
			float segsize = 1.0f / lpPhy->dwTexRow;
			vertex[v].u = lpPhy->lpVB[v].u + tex % lpPhy->dwTexRow * segsize;
			vertex[v].v = lpPhy->lpVB[v].v + tex / lpPhy->dwTexRow * segsize;
		}
	}
	if ( FAILED ( lpPhy->vb->Unlock () ) )
		return false;

	delete [] bone;

	return true;
}
C3_CORE_DLL_API
BOOL Phy_DrawNormal ( C3Phy *lpPhy )
{
	if ( !lpPhy->bDraw )
		return true;

	if ( lpPhy->dwNTriCount > 0 && lpPhy->fA == 1.0f )
	{
		SetRenderState ( D3DRS_ALPHABLENDENABLE, false );
		SetRenderState ( D3DRS_ALPHATESTENABLE, false );
		SetRenderState ( D3DRS_ZWRITEENABLE, true );

		D3DMATERIAL9 material;
		ZeroMemory ( &material, sizeof ( material ) );

		material.Diffuse.a = lpPhy->fA;
		material.Diffuse.r = lpPhy->fR;
		material.Diffuse.g = lpPhy->fG;
		material.Diffuse.b = lpPhy->fB;

		material.Ambient.a = lpPhy->fA;
		material.Ambient.r = lpPhy->fR;
		material.Ambient.g = lpPhy->fG;
		material.Ambient.b = lpPhy->fB;

		if ( FAILED ( g_D3DDevice->SetMaterial ( &material ) ) )
			return false;

		if ( lpPhy->nTex == -1 )
		{
			if ( FAILED ( g_D3DDevice->SetTexture ( 0, 0 ) ) )
				return false;
		}
		else
		{
			if ( !g_lpTex[lpPhy->nTex] )
				return false;

			if ( FAILED ( g_D3DDevice->SetTexture ( 0, g_lpTex[lpPhy->nTex]->lpTex ) ) )
				return false;
		}

		D3DXMATRIXA16 matrix;
		D3DXMatrixIdentity ( &matrix );
		g_D3DDevice->SetTransform ( D3DTS_WORLD, &matrix );
		if ( FAILED ( g_D3DDevice->SetFVF ( PHY_OUT_VERTEX ) ) )
			return false;

		if ( FAILED ( g_D3DDevice->SetStreamSource ( 0, lpPhy->vb, 0, sizeof ( PhyOutVertex ) ) ) )
			return false;
		if ( FAILED ( g_D3DDevice->SetIndices ( lpPhy->ib ) ) )
			return false;

		if ( FAILED ( g_D3DDevice->DrawIndexedPrimitive ( D3DPT_TRIANGLELIST, 0,
														  0,
														  lpPhy->dwNVecCount,
														  0,
														  lpPhy->dwNTriCount ) ) )
			return false;
	}
	return true;
}
C3_CORE_DLL_API
BOOL Phy_DrawAlpha ( C3Phy *lpPhy, BOOL bZ )
{
	if ( !lpPhy->bDraw )
		return true;

	if ( ( lpPhy->dwNTriCount > 0 && lpPhy->fA != 1.0f ) ||
		 ( lpPhy->dwATriCount > 0 ) )
	{
		SetRenderState ( D3DRS_ZWRITEENABLE, bZ );

		SetRenderState ( D3DRS_ALPHABLENDENABLE, true );
		SetRenderState ( D3DRS_SRCBLEND, D3DBLEND_SRCALPHA );
		SetRenderState ( D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA );

		SetRenderState ( D3DRS_ALPHATESTENABLE, true );
		SetRenderState ( D3DRS_ALPHAREF, 0x08 );
		SetRenderState ( D3DRS_ALPHAFUNC, D3DCMP_GREATEREQUAL );

		D3DMATERIAL9 material;
		ZeroMemory ( &material, sizeof ( material ) );

		material.Diffuse.a = lpPhy->fA;
		material.Diffuse.r = lpPhy->fR;
		material.Diffuse.g = lpPhy->fG;
		material.Diffuse.b = lpPhy->fB;

		material.Ambient.a = lpPhy->fA;
		material.Ambient.r = lpPhy->fR;
		material.Ambient.g = lpPhy->fG;
		material.Ambient.b = lpPhy->fB;

		if ( FAILED ( g_D3DDevice->SetMaterial ( &material ) ) )
			return false;

		if ( lpPhy->nTex == -1 )
		{
			if ( FAILED ( g_D3DDevice->SetTexture ( 0, 0 ) ) )
				return false;
		}
		else
		{
			if ( !g_lpTex[lpPhy->nTex])
				return false;

			if ( FAILED ( g_D3DDevice->SetTexture ( 0, g_lpTex[lpPhy->nTex]->lpTex ) 
) )
				return false;
		}

		D3DXMATRIXA16 matrix;
		D3DXMatrixIdentity ( &matrix );
		g_D3DDevice->SetTransform ( D3DTS_WORLD, &matrix );
		if ( FAILED ( g_D3DDevice->SetFVF ( PHY_OUT_VERTEX ) ) )
			return false;

		if ( FAILED ( g_D3DDevice->SetStreamSource ( 0, lpPhy->vb, 0, sizeof ( PhyOutVertex ) ) ) )
			return false;
		if ( FAILED ( g_D3DDevice->SetIndices ( lpPhy->ib ) ) )
			return false;
	}
	if ( lpPhy->dwNTriCount > 0 && lpPhy->fA != 1.0f )
	{
		if ( FAILED ( g_D3DDevice->DrawIndexedPrimitive ( D3DPT_TRIANGLELIST, 0,
														  0,
														  lpPhy->dwNVecCount,
														  0,
														  lpPhy->dwNTriCount ) ) )
			return false;
	}
	if ( lpPhy->dwATriCount > 0 )
	{
		if ( FAILED ( g_D3DDevice->DrawIndexedPrimitive ( D3DPT_TRIANGLELIST, 0,
														  lpPhy->dwNVecCount,
														  lpPhy->dwAVecCount,
														  lpPhy->dwNTriCount * 3,
														  lpPhy->dwATriCount ) ) )
			return false;
	}
	return true;
}
C3_CORE_DLL_API
void Phy_NextFrame ( C3Phy *lpPhy, int nStep )
{
	lpPhy->lpMotion->nFrame = ( lpPhy->lpMotion->nFrame + nStep ) % 
lpPhy->lpMotion->dwFrames;
}

C3_CORE_DLL_API
void Phy_SetFrame ( C3Phy *lpPhy, DWORD dwFrame )
{
	if ( !lpPhy || !lpPhy->lpMotion )
		return;
	if(lpPhy->lpMotion->dwFrames == 0)
		lpPhy->lpMotion->nFrame = 0;
	else
		lpPhy->lpMotion->nFrame = dwFrame % lpPhy->lpMotion->dwFrames;
}

C3_CORE_DLL_API
void Phy_Muliply ( C3Phy *lpPhy, int nBoneIndex, D3DXMATRIXA16 *matrix )
{
	int start, end;
	if ( nBoneIndex == -1 )
	{
		start = 0;
		if ( lpPhy && lpPhy->lpMotion )
			end = lpPhy->lpMotion->dwBoneCount;
		else
			end = 0;
	}
	else
	{
		start = nBoneIndex;
		end = start + 1;
	}
	for ( int n = start; n < end; n++ )
	{
		D3DXMatrixMultiply ( &lpPhy->lpMotion->matrix[n],
							 &lpPhy->lpMotion->matrix[n],
							 matrix );
	}
}
C3_CORE_DLL_API
void Phy_SetColor ( C3Phy *lpPhy,
					float alpha,
					float red,
					float green,
					float blue )
{
	lpPhy->fA = alpha;
	lpPhy->fR = red;
	lpPhy->fG = green;
	lpPhy->fB = blue;
}

C3_CORE_DLL_API
void Phy_ClearMatrix ( C3Phy *lpPhy )
{
	if ( !lpPhy || !lpPhy->lpMotion )
		return;
	for ( DWORD n = 0; n < lpPhy->lpMotion->dwBoneCount; n ++ )
		D3DXMatrixIdentity ( &lpPhy->lpMotion->matrix[n] );
}

C3_CORE_DLL_API
void Phy_ChangeTexture ( C3Phy *lpPhy, int nTexID )
{
	lpPhy->nTex = nTexID;
}
