#include "CppUnitTest.h"
#include <windows.h>
#include <stdio.h>
#include <time.h>
#include "logfile.h"
#include "protocol.h"
#include "common.h"
#include "array.h"
#include "mystack.h"
#include "I_Shell.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

Array<CMyStack<const char*> >	g_setDeadLoop;
struct STAT_STRUCT	g_stat = {0};
long	s_nDatabaseTimeSum;

TEST_MODULE_INITIALIZE(MapGroupKernelTestsStart)
{
	char	szTemp[MAX_PATH] = "";
	char	szLog[MAX_PATH] = "";
	::GetTempPathA(MAX_PATH, szTemp);
	sprintf(szLog, "%sshinkou_MapGroupKernel_tests", szTemp);
	::CreateDirectoryA(szLog, NULL);
	strcat(szLog, "\\MapGroupKernel_tests");
	InitLog("MapGroupKernel_tests", szLog, time(NULL));
}
