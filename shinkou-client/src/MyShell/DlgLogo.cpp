#include "stdafx.h"
#include "myshell.h"
#include "DlgLogo.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgLogo::CDlgLogo(CWnd* pParent )
	: CDialog(CDlgLogo::IDD, pParent)
{
}


void CDlgLogo::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlgLogo, CDialog)
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()

BOOL CDlgLogo::OnInitDialog()
{
	CDialog::OnInitDialog();

	char strName[32] ;
	sprintf ( strName, "Data/Main/Logo%d.bmp", TimeGet() % 5 + 1) ;
	HBITMAP hBmp ;
	hBmp =  (HBITMAP )::LoadImage ( AfxGetInstanceHandle(),
									strName,
									IMAGE_BITMAP,
									0,
									0,
									LR_LOADFROMFILE ) ;
	m_Hbr = CreatePatternBrush ( hBmp ) ;

	return TRUE;
}

void CDlgLogo::OnDestroy()
{
	CDialog::OnDestroy();

	if (m_Hbr)
		DeleteObject( m_Hbr ) ;
}

HBRUSH CDlgLogo::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;

	if ( nCtlColor == CTLCOLOR_DLG )
		return m_Hbr ;
	return NULL ;
}
