#include "CppUnitTest.h"
#include "Common_tests.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	std::string	DayFile(const std::string& strBase)
	{
		time_t	t = time(NULL);
		tm*		pTm = localtime(&t);
		char	szName[MAX_PATH];
		sprintf(szName, "%s %04d-%02d-%02d.LOG", strBase.c_str(), pTm->tm_year+1900, pTm->tm_mon+1, pTm->tm_mday);
		return szName;
	}

	std::string	ReadAll(const std::string& strPath)
	{
		std::string	str;
		FILE*	fp = fopen(strPath.c_str(), "rb");
		if(!fp)
			return str;
		char	buf[512];
		size_t	n;
		while((n = fread(buf, 1, sizeof(buf), fp)) > 0)
			str.append(buf, n);
		fclose(fp);
		return str;
	}
}

TEST_CLASS(LogFileTests)
{
public:
	TEST_METHOD(LogSaveWritesTheBannerOnce)
	{
		std::string	strBase = TestPath("logsave");
		std::string	strFile = DayFile(strBase);
		::DeleteFileA(strFile.c_str());
		log_Save(strBase.c_str(), "first\n");
		log_Save(strBase.c_str(), "second\n");
		std::string	str = ReadAll(strFile);
		::DeleteFileA(strFile.c_str());
		Assert::AreEqual((size_t)0, str.find("================"));
		Assert::AreNotEqual(std::string::npos, str.find("=== Common_tests\r\n"));
		Assert::AreNotEqual(std::string::npos, str.find("=== Server takes 0 days"));
		Assert::AreEqual(str.find("=== Start"), str.rfind("=== Start"));
		Assert::AreEqual(str.size() - strlen("first\r\nsecond\r\n"), str.find("first\r\nsecond\r\n"));
	}

	TEST_METHOD(LogMsgFormatsItsLine)
	{
		std::string	strFile = DayFile(TestPath("common_tests"));
		LOGMSG("value %d of %s", 12, "ab");
		std::string	str = ReadAll(strFile);
		size_t	nPos = str.rfind(" Message: value 12 of ab\r\n");
		Assert::AreNotEqual(std::string::npos, nPos);
		Assert::AreEqual(str.size(), nPos + strlen(" Message: value 12 of ab\r\n"));
		Assert::AreEqual(':', str[nPos - 3]);
	}

	TEST_METHOD(LogDumpIsSilentWithoutItsSwitch)
	{
		LOGDUMP("nothing %d", 1);
	}
};
