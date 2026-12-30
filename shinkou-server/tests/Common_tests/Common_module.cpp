#include "CppUnitTest.h"
#include "Common_tests.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

const char* TestFolder()
{
	static char	szFolder[MAX_PATH] = "";
	if(!szFolder[0])
	{
		char	szTemp[MAX_PATH] = "";
		::GetTempPathA(MAX_PATH, szTemp);
		sprintf(szFolder, "%sshinkou_common_tests\\", szTemp);
		::CreateDirectoryA(szFolder, NULL);
	}
	return szFolder;
}

std::string TestPath(const char* pszName)
{
	return std::string(TestFolder()) + pszName;
}

TEST_MODULE_INITIALIZE(CommonTestsStart)
{
	InitLog("Common_tests", TestPath("common_tests").c_str(), time(NULL));
}
