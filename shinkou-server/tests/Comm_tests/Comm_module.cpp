#include "CppUnitTest.h"
#include <windows.h>
#include <stdio.h>
#include <time.h>
#include "logfile.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_MODULE_INITIALIZE(CommTestsStart)
{
	char	szTemp[MAX_PATH] = "";
	char	szLog[MAX_PATH] = "";
	::GetTempPathA(MAX_PATH, szTemp);
	sprintf(szLog, "%sshinkou_comm_tests", szTemp);
	::CreateDirectoryA(szLog, NULL);
	strcat(szLog, "\\comm_tests");
	InitLog("Comm_tests", szLog, time(NULL));
}
