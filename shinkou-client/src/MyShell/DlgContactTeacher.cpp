#include "stdafx.h"
#include "MyShell.h"
#include "DlgContactTeacher.h"

#include "Hero.h"
#include "3DRoleData.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifdef _SOUND_DISABLE
	#define DXPlaySound
#endif

CDlgContactTeacher::CDlgContactTeacher(CWnd* pParent )
	: CDialog(CDlgContactTeacher::IDD, pParent)
{
	m_Pnt = CPoint ( 0, 0 ) ;
	m_nCurHead = 0 ;
}


void CDlgContactTeacher::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_TEACHER, m_BtnTeacher);
	DDX_Control(pDX, IDC_BTN_REMOVECON, m_BtnRemoveCon);
	DDX_Control(pDX, IDC_STA_WORK, m_StaWork);
	DDX_Control(pDX, IDC_STA_STIRPS, m_StaStirps);
	DDX_Control(pDX, IDC_STA_MERLEV, m_StaMerLev);
	DDX_Control(pDX, IDC_STA_MEREXP, m_StaMerExp);
	DDX_Control(pDX, IDC_STA_LEV, m_StaLev);
	DDX_Control(pDX, IDC_STA_KNIGHT, m_StaKnight);
	DDX_Control(pDX, IDC_STA_FERE, m_StaFere);
	DDX_Control(pDX, IDC_STA_DUKE, m_StaDuke);
	DDX_Control(pDX, IDC_IMG_HEAD, m_ImgHead);
	DDX_Control(pDX, IDC_TEACHER_IMG_TEACHER, m_ImgTeacher);
	DDX_Control(pDX, IDC_TEACHER_IMG_SELF, m_ImgSelf);
	DDX_Control(pDX, IDC_TEACHER_IMG_FELLOW, m_ImgFellow);
	DDX_Control(pDX, IDC_TEACHER_IMG_STUDENT1, m_ImgStudent1);
	DDX_Control(pDX, IDC_TEACHER_IMG_STUDENT2, m_ImgStudent2);
	DDX_Control(pDX, IDC_TEACHER_IMG_STUDENT3, m_ImgStudent3);
	DDX_Control(pDX, IDC_TEACHER_IMG_STUDENT4, m_ImgStudent4);
}

BEGIN_MESSAGE_MAP(CDlgContactTeacher, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_BTN_REMOVECON, OnBtnRemoveCon)
	ON_BN_CLICKED(IDC_BTN_TEACHER, OnBtnTeacher)
	ON_BN_CLICKED(IDC_TEACHER_IMG_TEACHER, OnImgTeacher)
	ON_BN_CLICKED(IDC_TEACHER_IMG_SELF, OnImgSelf)
	ON_BN_CLICKED(IDC_TEACHER_IMG_FELLOW, OnImgFellow)
	ON_BN_CLICKED(IDC_TEACHER_IMG_STUDENT1, OnImgStudent1)
	ON_BN_CLICKED(IDC_TEACHER_IMG_STUDENT2, OnImgStudent2)
	ON_BN_CLICKED(IDC_TEACHER_IMG_STUDENT3, OnImgStudent3)
	ON_BN_CLICKED(IDC_TEACHER_IMG_STUDENT4, OnImgStudent4)
END_MESSAGE_MAP()

LRESULT CDlgContactTeacher::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 )
			return true ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgContactTeacher::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;

	return g_StockBrush ;
}

BOOL CDlgContactTeacher::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect ;
	CDlgContactTeacher::GetWindowRect ( rect ) ;

	m_BtnTeacher.Init ( rect.left, rect.top, "Button826" ) ;
	m_BtnRemoveCon.Init ( rect.left, rect.top, "Button827" ) ;

	m_StaWork.Init ( rect.left, rect.top ) ;
	m_StaStirps.Init ( rect.left, rect.top ) ;
	m_StaMerLev.Init ( rect.left, rect.top ) ;
	m_StaMerExp.Init ( rect.left, rect.top ) ;
	m_StaLev.Init ( rect.left, rect.top ) ;
	m_StaKnight.Init ( rect.left, rect.top ) ;
	m_StaFere.Init ( rect.left, rect.top ) ;
	m_StaDuke.Init ( rect.left, rect.top ) ;

	m_ImgHead.Init ( rect.left, rect.top, NULL, FACE_IMAGE ) ;
	m_ImgTeacher.Init ( rect.left, rect.top, NULL, FACE_IMAGE ) ;
	m_ImgSelf.Init ( rect.left, rect.top, NULL, FACE_IMAGE ) ;
	m_ImgFellow.Init ( rect.left, rect.top, NULL, FACE_IMAGE ) ;
	m_ImgStudent1.Init ( rect.left, rect.top, NULL, FACE_IMAGE ) ;
	m_ImgStudent2.Init ( rect.left, rect.top, NULL, FACE_IMAGE ) ;
	m_ImgStudent3.Init ( rect.left, rect.top, NULL, FACE_IMAGE ) ;
	m_ImgStudent4.Init ( rect.left, rect.top, NULL, FACE_IMAGE ) ;

	return TRUE;
}

void CDlgContactTeacher::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgContactTeacher::Show(int x, int y)
{
	CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
												  "Dialog8",
												  EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return ;
	ShowAni->Show ( 7, m_Pnt.x + x, m_Pnt.y + y - 22 ) ;

	m_BtnTeacher.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnRemoveCon.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaWork.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaStirps.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaMerLev.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaMerExp.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaLev.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaKnight.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaFere.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaDuke.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_ImgHead.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_ImgTeacher.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_ImgSelf.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_ImgFellow.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_ImgStudent1.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_ImgStudent2.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_ImgStudent3.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_ImgStudent4.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;

	switch ( m_nCurHead )
	{
	case 1:
		m_ImgTeacher.ShowFocus () ;
		break ;
	case 2:
		m_ImgSelf.ShowFocus () ;
		break ;
	case 3:
		m_ImgFellow.ShowFocus () ;
		break ;
	case 4:
		m_ImgStudent1.ShowFocus () ;
		break ;
	case 5:
		m_ImgStudent2.ShowFocus () ;
		break ;
	case 6:
		m_ImgStudent3.ShowFocus () ;
		break ;
	case 7:
		m_ImgStudent4.ShowFocus () ;
		break ;
	}
}

void CDlgContactTeacher::OnBtnRemoveCon()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	StudentInfo info ;
	switch ( m_nCurHead )
	{
	case 1:
		g_objHero.AgreeTeacherApply () ;
		break ;
	case 4:
		g_objHero.GetStudentInfo3 ( info ) ;
		g_objHero.DismissStudent ( info.idStudent ) ;
		break ;
	case 5:
		g_objHero.GetStudentInfo4 ( info ) ;
		g_objHero.DismissStudent ( info.idStudent ) ;
		break ;
	}
}

void CDlgContactTeacher::OnBtnTeacher()
{
	DXPlaySound ( "Sound/confirm.wav" ) ;
	CDlgContactTeacher::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MSG_138 ) ;
}

void CDlgContactTeacher::FlashHeads()
{
	m_nCurHead = 0 ;
	StudentInfo info ;
	g_objHero.GetStudentInfo1 ( info ) ;
	m_ImgTeacher.InsertImage ( NULL, info.dwBody, info.dwFace, true, 0 ) ;
	m_ImgSelf.InsertImage ( NULL, g_objHero.GetFace (), g_objHero.GetLook (), true, 0 ) ;
	g_objHero.GetStudentInfo2 ( info ) ;
	m_ImgFellow.InsertImage ( NULL, info.dwBody, info.dwFace, true, 0 ) ;
	g_objHero.GetStudentInfo3 ( info ) ;
	m_ImgStudent1.InsertImage ( NULL, info.dwBody, info.dwFace, true, 0 ) ;
	g_objHero.GetStudentInfo4 ( info ) ;
	m_ImgStudent2.InsertImage ( NULL, info.dwBody, info.dwFace, true, 0 ) ;
	g_objHero.GetStudentInfo5 ( info ) ;
	m_ImgStudent3.InsertImage ( NULL, info.dwBody, info.dwFace, true, 0 ) ;
	g_objHero.GetStudentInfo6 ( info ) ;
	m_ImgStudent4.InsertImage ( NULL, info.dwBody, info.dwFace, true, 0 ) ;
}

void CDlgContactTeacher::FlashPerson()
{
	StudentInfo info ;
	memset ( &info, 0, sizeof ( info ) ) ;
	switch ( m_nCurHead )
	{
	case 1:
		g_objHero.GetStudentInfo1 ( info ) ;
		break ;
	case 3:
		g_objHero.GetStudentInfo2 ( info ) ;
		break ;
	case 4:
		g_objHero.GetStudentInfo3 ( info ) ;
		break ;
	case 5:
		g_objHero.GetStudentInfo4 ( info ) ;
		break ;
	case 6:
		g_objHero.GetStudentInfo5 ( info ) ;
		break ;
	case 7:
		g_objHero.GetStudentInfo6 ( info ) ;
		break ;
	}

	m_ImgHead.InsertImage ( NULL, info.dwBody, info.dwFace, true, 0 ) ;

	char strText[32] ;
	strncpy ( strText, g_objGameDataSet.GetStr ( ( info.dwFace % 1000 + 1 ) / 2 + 10519 ), sizeof ( strText ) - 1 ) ;
	strText[sizeof ( strText ) - 1] = 0 ;
	m_StaStirps.SetWindowText ( strText ) ;
	_itoa ( info.ucMercenaryLevel, strText, 10 ) ;
	m_StaMerLev.SetWindowText ( strText ) ;
	_itoa ( info.usMercenaryExp, strText, 10 ) ;
	m_StaMerExp.SetWindowText ( strText ) ;
	_itoa ( info.dwLevel, strText, 10 ) ;
	m_StaLev.SetWindowText ( strText ) ;
	m_StaKnight.SetWindowText ( info.szSyndicate ) ;
	m_StaFere.SetWindowText ( info.szMate ) ;
	m_StaDuke.SetWindowText ( g_obj3DRoleData.GetNobilityTitle ( info.ucNobility ) ) ;
}

void CDlgContactTeacher::OnImgTeacher()
{
	if ( m_ImgTeacher.GetImageLoadState () )
	{
		m_nCurHead = 1 ;
		StudentInfo info ;
		g_objHero.GetStudentInfo1 ( info ) ;
		g_objHero.QueryStudentInfo ( info.idStudent ) ;
	}
}

void CDlgContactTeacher::OnImgSelf()
{
	if ( m_ImgSelf.GetImageLoadState () )
	{
		m_nCurHead = 2 ;
		CDlgContactTeacher::FlashPerson () ;
	}
}

void CDlgContactTeacher::OnImgFellow()
{
	if ( m_ImgFellow.GetImageLoadState () )
	{
		m_nCurHead = 3 ;
		StudentInfo info ;
		g_objHero.GetStudentInfo2 ( info ) ;
		g_objHero.QueryStudentInfo ( info.idStudent ) ;
	}
}

void CDlgContactTeacher::OnImgStudent1()
{
	if ( m_ImgStudent1.GetImageLoadState () )
	{
		m_nCurHead = 4 ;
		StudentInfo info ;
		g_objHero.GetStudentInfo3 ( info ) ;
		g_objHero.QueryStudentInfo ( info.idStudent ) ;
	}
}

void CDlgContactTeacher::OnImgStudent2()
{
	if ( m_ImgStudent2.GetImageLoadState () )
	{
		m_nCurHead = 5 ;
		StudentInfo info ;
		g_objHero.GetStudentInfo4 ( info ) ;
		g_objHero.QueryStudentInfo ( info.idStudent ) ;
	}
}

void CDlgContactTeacher::OnImgStudent3()
{
	if ( m_ImgStudent3.GetImageLoadState () )
	{
		m_nCurHead = 6 ;
		StudentInfo info ;
		g_objHero.GetStudentInfo5 ( info ) ;
		g_objHero.QueryStudentInfo ( info.idStudent ) ;
	}
}

void CDlgContactTeacher::OnImgStudent4()
{
	if ( m_ImgStudent4.GetImageLoadState () )
	{
		m_nCurHead = 7 ;
		StudentInfo info ;
		g_objHero.GetStudentInfo6 ( info ) ;
		g_objHero.QueryStudentInfo ( info.idStudent ) ;
	}
}
