#include "CppUnitTest.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include "shinkou_runtime.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	template <class F> DWORD CodeOf(F f)
	{
		DWORD code = 0;
		__try { f(); }
		__except (code = GetExceptionCode(), EXCEPTION_EXECUTE_HANDLER) {}
		return code;
	}
	void CloseNull() { FILE* volatile fp = NULL; fclose(fp); }
	void ReadNull() { char buf[4]; FILE* volatile fp = NULL; fread(buf, 1, sizeof(buf), fp); }
	void AtoiNull() { const char* volatile psz = NULL; atoi(psz); }
	void OpenBadMode() { FILE* fp = fopen("no such file", "rb++"); if (fp) fclose(fp); }
}

TEST_CLASS(ShinkouRuntimeTests)
{
public:
	TEST_METHOD(GuardCatchesFcloseNullAndSkipsTheRest)
	{
		ShinkouRuntimeInit();
		bool bRest = false, bCaught = false;
		try
		{
			CloseNull();
			bRest = true;
		}
		catch (...)
		{
			bCaught = true;
		}
		Assert::IsTrue(bCaught, L"the guard did not see the fault");
		Assert::IsFalse(bRest, L"the statements after the call ran");
	}

	TEST_METHOD(TheFaultIsAnAccessViolation)
	{
		ShinkouRuntimeInit();
		Assert::AreEqual((DWORD)EXCEPTION_ACCESS_VIOLATION, CodeOf(CloseNull), L"fclose(NULL)");
		Assert::AreEqual((DWORD)EXCEPTION_ACCESS_VIOLATION, CodeOf(ReadNull), L"fread(.., NULL)");
		Assert::AreEqual((DWORD)EXCEPTION_ACCESS_VIOLATION, CodeOf(AtoiNull), L"atoi(NULL)");
	}

	TEST_METHOD(ABadModeStringFaultsToo)
	{
		ShinkouRuntimeInit();
		Assert::AreEqual((DWORD)EXCEPTION_ACCESS_VIOLATION, CodeOf(OpenBadMode));
	}

	TEST_METHOD(InitTwiceIsOnce)
	{
		ShinkouRuntimeInit();
		ShinkouRuntimeInit();
		Assert::AreEqual((DWORD)EXCEPTION_ACCESS_VIOLATION, CodeOf(CloseNull));
	}

	TEST_METHOD(AtoiWrapsAround)
	{
		Assert::AreEqual(42, ShinkouAtoi("42"));
		Assert::AreEqual(-7, ShinkouAtoi(" -7x"));
		Assert::AreEqual(0, ShinkouAtoi(""));
		Assert::AreEqual(0, ShinkouAtoi("abc"));
		Assert::AreEqual(3, ShinkouAtoi("+3"));
		Assert::AreEqual((int)0x80000000, ShinkouAtoi("2147483648"));
		Assert::AreEqual(1215752191, ShinkouAtoi("99999999999"));
		Assert::AreEqual(-1215752191, ShinkouAtoi("-99999999999"));
		Assert::AreEqual(0, ShinkouAtoi("0x10"));
		Assert::AreEqual(1, ShinkouAtoi("1e3"));
		Assert::AreEqual(12, ShinkouAtoi("\t12"));
		Assert::AreEqual(1, ShinkouAtoi("4294967297"));
		Assert::AreEqual(0, ShinkouAtoi("\xD6\xD0" "5"));
	}

	TEST_METHOD(AtoiInRange)
	{
		const char* a[] = { "0", "7", "-1", "2147483647", "-2147483648", "  99", "12,345", "00012" };
		for (int i = 0; i < 8; i++)
			Assert::AreEqual(atoi(a[i]), ShinkouAtoi(a[i]));
	}

	TEST_METHOD(FtolKeepsTheLowBits)
	{
		volatile double z = 0.0;
		Assert::AreEqual(0, ShinkouFtol(z / z), L"NaN");
		Assert::AreEqual(0, ShinkouFtol(1.0 / z), L"+inf");
		Assert::AreEqual(0, ShinkouFtol(-1.0 / z), L"-inf");
		Assert::AreEqual((int)0xB2D05E00, ShinkouFtol(3000000000.0));
		Assert::AreEqual((int)0x4D2FA200, ShinkouFtol(-3e9));
		Assert::AreEqual(0, ShinkouFtol(1e19));
		Assert::AreEqual(0, ShinkouFtol(4294967296.0));
		Assert::AreEqual(2, ShinkouFtol(2.999999));
		Assert::AreEqual(-2, ShinkouFtol(-2.5));
		Assert::AreEqual(0, ShinkouFtol(-0.9));
		Assert::AreEqual(2147483647, ShinkouFtol(2147483647.9));
		Assert::AreEqual((int)0x80000000, ShinkouFtol(-2147483648.0));
		volatile double dbDicNow = 0.0, dbDicAll = 0.0; int nHeightDef = 37;
		Assert::AreEqual(0, ShinkouFtol(nHeightDef * dbDicNow / dbDicAll));
	}

	TEST_METHOD(FtolAgreesWithTheCastInRange)
	{
		for (int i = -2000; i <= 2000; i++)
		{
			volatile double v = i * 1048576.37 + i / 7.0;
			Assert::AreEqual((int)v, ShinkouFtol(v));
		}
	}

	TEST_METHOD(AGoodCallIsUntouched)
	{
		ShinkouRuntimeInit();
		Assert::AreEqual(42, atoi("42"));
	}
};
