#include "CppUnitTest.h"
#include "Common_tests.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	struct Counted
	{
		static int	s_nReleased;
		void	Release()	{ s_nReleased++; }
	};
	int	Counted::s_nReleased = 0;

	struct FaultsWhenDeleted
	{
		int*	m_pNothing;
		FaultsWhenDeleted() : m_pNothing(NULL) {}
		~FaultsWhenDeleted() { *m_pNothing = 1; }
	};
}

TEST_CLASS(CommonTests)
{
public:
	TEST_METHOD(SafeCopyFitsAndTruncates)
	{
		char	buf[10];
		Assert::IsTrue(SafeCopy(buf, "abc", 10));
		Assert::AreEqual("abc", buf);
		Assert::IsFalse(SafeCopy(buf, "abcdef", 4));
		Assert::AreEqual("abc", buf);
		Assert::IsFalse(SafeCopy(buf, "abcd", 4));
		Assert::IsTrue(SafeCopy(buf, "abcdefgh"));
		Assert::AreEqual("abcdefgh", buf);
	}

	TEST_METHOD(SafeReleaseCallsAndClears)
	{
		Counted		obj;
		Counted*	p = &obj;
		Counted::s_nReleased = 0;
		SAFE_RELEASE(p);
		Assert::IsNull(p);
		Assert::AreEqual(1, Counted::s_nReleased);
		SAFE_RELEASE(p);
		Assert::AreEqual(1, Counted::s_nReleased);
	}

	TEST_METHOD(CommonHeaderGivesAtoi)
	{
		Assert::AreEqual(-7, atoi("4294967289"));
		Assert::AreEqual(-1L, atol("4294967295"));
	}

	TEST_METHOD(SafeDeleteCatchesAFaultingDestructor)
	{
		FaultsWhenDeleted*	p = new FaultsWhenDeleted;
		SAFE_DELETE(p);
		Assert::IsNull(p);
	}
};
