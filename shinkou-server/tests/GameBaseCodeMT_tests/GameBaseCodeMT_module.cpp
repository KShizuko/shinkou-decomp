#include "CppUnitTest.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "logfile.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

long	s_nDatabaseTimeSum;

TEST_MODULE_INITIALIZE(GameBaseCodeMTTestsStart)
{
	char	szTemp[MAX_PATH] = "";
	char	szFolder[MAX_PATH] = "";
	char	szLog[MAX_PATH] = "";
	::GetTempPathA(MAX_PATH, szTemp);
	sprintf(szFolder, "%sshinkou_gamebasecodemt_tests", szTemp);
	::CreateDirectoryA(szFolder, NULL);
	::SetCurrentDirectoryA(szFolder);
	sprintf(szLog, "%s\\gamebasecodemt_tests", szFolder);
	InitLog("GameBaseCodeMT_tests", szLog, time(NULL));
}
