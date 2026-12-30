#include "CppUnitTest.h"
#include "Common_tests.h"
#include "basetype.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(BasetypeTests)
{
public:
	TEST_METHOD(StringFromTextAndDefault)
	{
		String	str((const char*)"abc");
		Assert::AreEqual("abc", (const char*)str);
		String	strEmpty;
		Assert::AreEqual("", (const char*)strEmpty);
	}

	TEST_METHOD(StringConcatenatesAndCompares)
	{
		String	a("ab");
		String	b("cd");
		Assert::AreEqual("abcd", (const char*)(a + b));
		a	+= 'x';
		Assert::AreEqual("abx", (const char*)a);
		Assert::IsTrue(String("a") < String("b"));
		Assert::IsTrue(String("a") == String("a"));
	}

	TEST_METHOD(FormatLongAndDword)
	{
		Assert::AreEqual("-2147483648", (const char*)String().FormatLong(-2147483647L - 1));
		Assert::AreEqual("4294967295", (const char*)String().FormatDword(0xFFFFFFFF));
		Assert::AreEqual(-12L, String("-12").ConvertLong());
	}

	TEST_METHOD(DumpOfEachIntegerType)
	{
		Assert::AreEqual("-5", (const char*)DumpString((char)-5));
		Assert::AreEqual("-300", (const char*)DumpString((short)-300));
		Assert::AreEqual("-70000", (const char*)DumpString((int)-70000));
		Assert::AreEqual("-70001", (const char*)DumpString((long)-70001));
		Assert::AreEqual("200", (const char*)DumpString((unsigned char)200));
		Assert::AreEqual("60000", (const char*)DumpString((unsigned short)60000));
		Assert::AreEqual("123", (const char*)DumpString((unsigned int)123));
		Assert::AreEqual("124", (const char*)DumpString((unsigned long)124));
	}

	TEST_METHOD(ConvertDwordKeepsTheBits)
	{
		Assert::AreEqual(0xFFFFFFFFUL, (unsigned long)String("4294967295").ConvertDword());
		Assert::AreEqual(-1L, String("4294967295").ConvertLong());
	}

	TEST_METHOD(DumpOfLargeUnsignedPrintsAsLong)
	{
		Assert::AreEqual("-1", (const char*)DumpString((unsigned long)0xFFFFFFFF));
	}

	TEST_METHOD(DumpOfTextAndString)
	{
		char		buf[]	= "text";
		char*		p		= buf;
		const char*	pc		= "const";
		Assert::AreEqual("text", (const char*)DumpString(p));
		Assert::AreEqual("const", (const char*)DumpString(pc));
		Assert::AreEqual("str", (const char*)DumpString(String("str")));
	}

	TEST_METHOD(DumpOfOtherTypeIsQuestionMark)
	{
		double	d	= 1.5;
		Assert::AreEqual("?", (const char*)DumpString(d));
	}

	TEST_METHOD(AutoLongStartsAtItsParameter)
	{
		auto_long_<7>	n;
		Assert::AreEqual(7L, (long)n);
		n	= 9;
		Assert::AreEqual(9L, (long)n);
	}
};
