#include "CppUnitTest.h"
#include "Common_tests.h"
#include <limits.h>
#include <vector>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	time_t	LocalTime(int nYear, int nMon, int nDay, int nHour, int nMin, int nSec)
	{
		tm	t;
		memset(&t, 0, sizeof(t));
		t.tm_year	= nYear - 1900;
		t.tm_mon	= nMon - 1;
		t.tm_mday	= nDay;
		t.tm_hour	= nHour;
		t.tm_min	= nMin;
		t.tm_sec	= nSec;
		t.tm_isdst	= -1;
		return mktime(&t);
	}

	std::string	ReadFile(const std::string& strPath)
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

TEST_CLASS(BaseFuncTests)
{
public:
	TEST_METHOD(DumpBufferGroupsBytes)
	{
		const char	buf[] = { 0x01, 0x02, 0x03, 0x04, (char)0xAB, 0x00 };
		Assert::AreEqual("01020304-ab00", (const char*)DumpBuffer(buf, 6));
		char	big[17];
		memset(big, 0x11, sizeof(big));
		Assert::AreEqual("11111111-11111111-11111111-11111111 11", (const char*)DumpBuffer(big, 17));
	}

	TEST_METHOD(DateTimeFormats)
	{
		time_t	t = LocalTime(2005, 3, 7, 8, 9, 10);
		char	buf20[20];
		DateTime(buf20, t);
		Assert::AreEqual("2005-03-07 08:09:10", buf20);
		char	buf15[15];
		DateTimeStamp(buf15, t);
		Assert::AreEqual("20050307080910", buf15);
		char	buf[64];
		Assert::IsTrue(FormatDateTime(buf, "%d/%d/%d %d:%d:%d", t));
		Assert::AreEqual("2005/3/7 8:9:10", buf);
		Assert::AreEqual(20050307, DateStamp(t));
	}

	TEST_METHOD(DateStampPassCrossesMonthsAndYears)
	{
		Assert::AreEqual(20050301, DateStampPass(20050228, 1));
		Assert::AreEqual(20060101, DateStampPass(20051231, 1));
		Assert::AreEqual(20040229, DateStampPass(20040228, 1));
		Assert::AreEqual(20050131, DateStampPass(20050201, -1));
	}

	TEST_METHOD(IsActiveTimeByDayWeekAndTime)
	{
		time_t	t = LocalTime(2005, 3, 7, 8, 9, 10);
		Assert::IsTrue(IsActiveTime(t, 80910));
		Assert::IsFalse(IsActiveTime(t, 80911));
		Assert::IsTrue(IsActiveTime(t, 1080910));
		Assert::IsFalse(IsActiveTime(t, 2080910));
		Assert::IsTrue(IsActiveTime(t, 700080910));
		Assert::IsFalse(IsActiveTime(t, 800080910));
	}

	TEST_METHOD(IsTimeRangeByDayAndWrap)
	{
		time_t	t = LocalTime(2005, 3, 7, 8, 9, 10);
		Assert::IsTrue(IsTimeRange(1080000, 1090000, t));
		Assert::IsFalse(IsTimeRange(1090000, 1100000, t));
		Assert::IsTrue(IsTimeRange(6000000, 2000000, t));
		Assert::IsTrue(IsTimeRange(700000000, 800000000, t));
		Assert::IsFalse(IsTimeRange(800000000, 900000000, t));
	}

	TEST_METHOD(StrStrChSkipsGbkTrailBytes)
	{
		const char*	psz = "\xB0" "A" "xA";
		const char*	pFound = StrStrCh(psz, "A");
		Assert::IsNotNull(pFound);
		Assert::AreEqual((int)3, (int)(pFound - psz));
		Assert::IsNull(StrStrCh("abc", "abcd"));
		Assert::IsNull(StrStrCh("abc", ""));
		Assert::AreEqual("cd", StrStrCh("abcd", "cd"));
	}

	TEST_METHOD(Double2IntRoundsHalfUp)
	{
		Assert::AreEqual(2, Double2Int(1.5));
		Assert::AreEqual(1, Double2Int(1.49));
		Assert::AreEqual(2, Double2Int(2.0));
		Assert::AreEqual(0, Double2Int(-0.4));
	}

	TEST_METHOD(AddToTopCapsAndCatchesOverflow)
	{
		Assert::AreEqual(15, AddToTop(10, 5, 100));
		Assert::AreEqual(100, AddToTop(90, 50, 100));
		volatile int	nBig = INT_MAX - 1;
		Assert::AreEqual(INT_MAX, AddToTop(nBig, 5, INT_MAX));
	}

	TEST_METHOD(BitsAndRanges)
	{
		Assert::AreEqual(0x2001u, ExchangeShortBits(0x0012, 4) & 0xFFFF);
		Assert::AreEqual(0x8000000Fu, ExchangeLongBits(0xF8, 4));
		Assert::AreEqual(5, CutRange(9, 0, 5));
		Assert::AreEqual(0, CutRange(-3, 0, 5));
		Assert::AreEqual(3, CutOverflow(3, 4));
		Assert::AreEqual(4, CutTrail(3, 4));
		Assert::AreEqual(23, pos2index(3, 2, 10, 10));
	}

	TEST_METHOD(DDALineExSteps)
	{
		std::vector<POINT>	set;
		DDALineEx(0, 0, 4, 2, set);
		Assert::AreEqual((size_t)4, set.size());
		const int	expected[4][2] = { {1,1}, {2,1}, {3,2}, {4,2} };
		for(int i = 0; i < 4; i++)
		{
			Assert::AreEqual((long)expected[i][0], set[i].x);
			Assert::AreEqual((long)expected[i][1], set[i].y);
		}
		DDALineEx(0, 0, -1, -3, set);
		Assert::AreEqual((size_t)3, set.size());
		Assert::AreEqual(-3L, set[2].y);
		Assert::AreEqual(-1L, set[2].x);
		DDALineEx(2, 2, 2, 2, set);
		Assert::AreEqual((size_t)0, set.size());
	}

	TEST_METHOD(StringCheckGbkAndControl)
	{
		char	szGood[]	= "ab\xC4\xA7";
		char	szCut[]		= "ab\xC4";
		char	sz80[]		= "a\x80";
		char	szTab[]		= "a\tb";
		char	szNewLine[]	= "a\r\nb";
		Assert::IsTrue(StringCheck(szGood) != FALSE);
		Assert::IsFalse(StringCheck(szCut) != FALSE);
		Assert::IsFalse(StringCheck(sz80) != FALSE);
		Assert::IsFalse(StringCheck(szTab) != FALSE);
		Assert::IsFalse(StringCheck(szNewLine) != FALSE);
		Assert::IsTrue(StringCheck(szNewLine, true) != FALSE);
	}

	TEST_METHOD(NameStrCheckRefusesTheReservedWords)
	{
		char	szOk[]		= "Hero";
		char	szGm[]		= "xGMx";
		char	szSpace[]	= "a b";
		Assert::IsTrue(NameStrCheck(szOk) != FALSE);
		Assert::IsFalse(NameStrCheck(szGm) != FALSE);
		Assert::IsFalse(NameStrCheck(szSpace) != FALSE);
		char	szPrivate[]	= "x\xA3\xA0";
		char	szAdmin[]	= "\xB9\xDC\xC0\xED";
		char	szNone[]	= "\xCE\xDE";
		Assert::IsFalse(NameStrCheck(szPrivate) != FALSE);
		Assert::IsFalse(NameStrCheck(szAdmin) != FALSE);
		Assert::IsFalse(NameStrCheck(szNone) != FALSE);
	}

	TEST_METHOD(TalkStrCheckAndDisabledWords)
	{
		char	szOk[]		= "hello\r\n";
		char	szQuote[]	= "it's";
		char	szWord[]	= "\xB7\xA8\xC2\xD6";
		Assert::IsTrue(TalkStrCheck(szOk, true) != FALSE);
		Assert::IsFalse(TalkStrCheck(szQuote) != FALSE);
		Assert::IsFalse(TalkStrCheck(szWord) != FALSE);
	}

	TEST_METHOD(RandGetSequenceFromItsSeed)
	{
		unsigned __int64	nSeed = 3721;
		for(int i = 0; i < 5; i++)
		{
			nSeed	= (nSeed * 134775813 + 1) % 0xffffffff;
			int	nExpected = (int)(unsigned long)(long)(1000 * ((double)(__int64)nSeed / (double)0xffffffff));
			if(i == 0)
				Assert::AreEqual(764, nExpected);
			Assert::AreEqual(nExpected, RandGet(1000, false));
		}
	}

	TEST_METHOD(MsgLogSaveReadsItsArguments)
	{
		std::string	strBase = TestPath("msglog");
		time_t	t = time(NULL);
		tm*		pTm = localtime(&t);
		char	szName[MAX_PATH];
		sprintf(szName, "%s %d-%d.log", strBase.c_str(), (pTm->tm_mon+1)%12, pTm->tm_mday);
		::DeleteFileA(szName);
		MsgLogSave(strBase.c_str(), "%d-%s-%u", -5, "abc", 7u);
		std::string	str = ReadFile(szName);
		::DeleteFileA(szName);
		Assert::AreEqual(std::string("-5-abc-7\r\n"), str);
	}
};
