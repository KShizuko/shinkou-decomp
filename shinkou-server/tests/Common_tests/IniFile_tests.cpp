#include "CppUnitTest.h"
#include "Common_tests.h"
#include "IniFile.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	std::string	WriteIni(const char* pszName, const char* pszText)
	{
		std::string	strPath = TestPath(pszName);
		FILE*	fp = fopen(strPath.c_str(), "wb");
		fputs(pszText, fp);
		fclose(fp);
		return strPath;
	}

	const char*	INI_TEXT =
		"; a comment\r\n"
		"[System]   trailing words after the bracket\r\n"
		"NAME = Hello World \t\r\n"
		"PORT\t=\t5816\r\n"
		";KEY=hidden\r\n"
		"PORTX=9\r\n"
		"\r\n"
		"[Other]\r\n"
		"port=1";
}

TEST_CLASS(IniFileTests)
{
public:
	TEST_METHOD(ReadsStringsAndInts)
	{
		std::string	strPath = WriteIni("read.ini", INI_TEXT);
		CIniFile	ini(strPath.c_str(), "system");
		char		buf[64];
		Assert::IsTrue(ini.GetString(buf, "NAME", sizeof(buf)));
		Assert::AreEqual("Hello World", buf);
		Assert::AreEqual(5816, ini.GetInt("PORT"));
		Assert::AreEqual(0, ini.GetInt("KEY"));
		Assert::AreEqual(9, ini.GetInt("PORTX"));
		Assert::IsFalse(ini.GetString(buf, "MISSING", sizeof(buf)));
		Assert::AreEqual("", buf);
		ini.SetSection("Other");
		Assert::AreEqual(1, ini.GetInt("PORT"));
		::DeleteFileA(strPath.c_str());
	}

	TEST_METHOD(KeysOfAnotherSectionAreNotSeen)
	{
		std::string	strPath = WriteIni("sect.ini", INI_TEXT);
		CIniFile	ini(strPath.c_str(), "Other");
		char		buf[64];
		Assert::IsFalse(ini.GetString(buf, "NAME", sizeof(buf)));
		ini.SetSection("Nowhere");
		Assert::IsFalse(ini.GetString(buf, "PORT", sizeof(buf)));
		::DeleteFileA(strPath.c_str());
	}

	TEST_METHOD(ValueIsCutToTheBuffer)
	{
		std::string	strPath = WriteIni("cut.ini", INI_TEXT);
		CIniFile	ini(strPath.c_str(), "System");
		char		buf[7];
		Assert::IsTrue(ini.GetString(buf, "NAME", sizeof(buf)));
		Assert::AreEqual("Hello", buf);
		::DeleteFileA(strPath.c_str());
	}

	TEST_METHOD(GetIntWraps)
	{
		std::string	strPath = WriteIni("wrap.ini", "[S]\r\nCOLOR=4294967295\r\nBIG=4294967289\r\n");
		CIniFile	ini(strPath.c_str(), "S");
		Assert::AreEqual(-1, ini.GetInt("COLOR"));
		Assert::AreEqual(-7, ini.GetInt("BIG"));
		::DeleteFileA(strPath.c_str());
	}

	TEST_METHOD(MissingFileReadsNothing)
	{
		CIniFile	ini(TestPath("no such file.ini").c_str(), "System");
		char		buf[8];
		Assert::IsFalse(ini.GetString(buf, "NAME", sizeof(buf)));
		Assert::AreEqual(0, ini.GetInt("PORT"));
	}
};
