#include "CppUnitTest.h"
#include "Common_tests.h"
#include "RuntimeNumber.h"
#include <limits.h>
#include <errno.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(RuntimeNumberTests)
{
public:
	TEST_METHOD(ReadsSignedDecimals)
	{
		Assert::AreEqual(123L, RuntimeAtol("123"));
		Assert::AreEqual(-45L, RuntimeAtol("-45"));
		Assert::AreEqual(7L, RuntimeAtol("+7"));
		Assert::AreEqual(0L, RuntimeAtol("0"));
		Assert::AreEqual(42L, RuntimeAtol("0042"));
	}

	TEST_METHOD(SkipsOnlyTheCLocaleSpaces)
	{
		Assert::AreEqual(5L, RuntimeAtol(" \t\n\v\f\r5"));
		Assert::AreEqual(0L, RuntimeAtol("\xA1\xA1" "5"));
		Assert::AreEqual(0L, RuntimeAtol("\x08" "5"));
	}

	TEST_METHOD(StopsAtTheFirstNonDigit)
	{
		Assert::AreEqual(12L, RuntimeAtol("12ab"));
		Assert::AreEqual(3L, RuntimeAtol("3 4"));
		Assert::AreEqual(0L, RuntimeAtol(""));
		Assert::AreEqual(0L, RuntimeAtol("-"));
		Assert::AreEqual(0L, RuntimeAtol("--5"));
		Assert::AreEqual(0L, RuntimeAtol("+-5"));
		Assert::AreEqual(0L, RuntimeAtol("- 5"));
	}

	TEST_METHOD(WrapsPastTheRange)
	{
		Assert::AreEqual(-7L, RuntimeAtol("4294967289"));
		Assert::AreEqual(-1L, RuntimeAtol("4294967295"));
		Assert::AreEqual(LONG_MIN, RuntimeAtol("2147483648"));
		Assert::AreEqual(0L, RuntimeAtol("4294967296"));
		Assert::AreEqual(LONG_MAX, RuntimeAtol("-2147483649"));
		Assert::AreEqual(1215752191L, RuntimeAtol("99999999999"));
		Assert::AreEqual(0xFFFFFFF9UL, (unsigned long)RuntimeAtol("4294967289"));
	}

	TEST_METHOD(AtoiIsAtol)
	{
		Assert::AreEqual(-7, RuntimeAtoi("4294967289"));
		Assert::AreEqual(-12, RuntimeAtoi(" -12x"));
	}

	TEST_METHOD(TheNamesAreReplaced)
	{
		Assert::AreEqual(-7, atoi("4294967289"));
		Assert::AreEqual(-7L, atol("4294967289"));
	}

	TEST_METHOD(NullFaultsIntoCatch)
	{
		const char* volatile	pszNull = NULL;
		volatile long	nResult = 0;
		bool	bCaught = false;
		try
		{
			nResult = RuntimeAtol(pszNull);
		}
		catch(...)
		{
			bCaught = true;
		}
		Assert::IsTrue(bCaught);
	}

	TEST_METHOD(TheRuntimeSaturates)
	{
		Assert::AreEqual(LONG_MAX, strtol("4294967289", NULL, 10));
	}
};
