#include "CppUnitTest.h"
#include "Common_tests.h"
#include "RuntimeStart.h"
#include "RuntimeClock.h"
#include <math.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	__declspec(noinline) double	X87Sin(double d)	{ double r; __asm { fld d } __asm { fsin } __asm { fstp r } return r; }
	__declspec(noinline) double	LibSin(double d)	{ return sin(d); }

	bool	FcloseNullIsCaught()
	{
		FILE* volatile	pNull = NULL;
		try
		{
			fclose(pNull);
		}
		catch(...)
		{
			return true;
		}
		return false;
	}

	struct SeenAtStaticConstruction
	{
		SeenAtStaticConstruction()
		{
			m_pHandler	= _get_invalid_parameter_handler();
			m_nCount	= _get_printf_count_output();
			m_nStart	= RuntimeClockStart();
		}
		_invalid_parameter_handler	m_pHandler;
		int							m_nCount;
		unsigned __int64			m_nStart;
	};
	SeenAtStaticConstruction	s_objSeen;
}

TEST_CLASS(RuntimeStartTests)
{
public:
	TEST_METHOD(StartRunsBeforeTheProgramsStatics)
	{
		Assert::IsTrue(s_objSeen.m_pHandler == &RuntimeInvalidParameter, L"handler at static construction");
		Assert::AreEqual(1, s_objSeen.m_nCount, L"%n at static construction");
		Assert::IsTrue(s_objSeen.m_nStart != 0, L"clock start at static construction");
	}

	TEST_METHOD(BadArgumentFaultsIntoCatch)
	{
		_invalid_parameter_handler	pFramework = _set_invalid_parameter_handler(&RuntimeInvalidParameter);
		Assert::IsTrue(FcloseNullIsCaught());
		Assert::IsTrue(FcloseNullIsCaught());

		bool	bCaught = false;
		try
		{
			char	buf[8];
			const char* volatile	pszNull = NULL;
			sprintf(buf, pszNull);
		}
		catch(...)
		{
			bCaught = true;
		}
		Assert::IsTrue(bCaught);

		std::string	strPath = TestPath("after_fault.txt");
		FILE*	fp = fopen(strPath.c_str(), "w");
		Assert::IsNotNull(fp);
		Assert::AreEqual(0, fclose(fp));
		::DeleteFileA(strPath.c_str());
		_set_invalid_parameter_handler(pFramework);
	}

	TEST_METHOD(PercentNStoresTheCount)
	{
		char	buf[32];
		int		n = -1;
		sprintf(buf, "abc%ndef", &n);
		Assert::AreEqual(3, n);
		Assert::AreEqual("abcdef", buf);
	}

	TEST_METHOD(SinOnTheX87Path)
	{
		int		nDiffer = 0;
		for(int i = 1; i <= 200000; i++)
		{
			volatile double	d = i * 0.000731;
			volatile double	a = LibSin(d);
			volatile double	b = X87Sin(d);
			if(a != b)
				nDiffer++;
		}
		Assert::AreEqual(0, nDiffer);
	}
};
