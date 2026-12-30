#include "CppUnitTest.h"
#include "Common_tests.h"
#include "TimeOut.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(TimeOutTests)
{
public:
	TEST_METHOD(IntervalArithmetic)
	{
		CTimeOutMS	t(50);
		Assert::AreEqual(50, t.GetInterval());
		Assert::IsFalse(t.IsActive());
		Assert::AreEqual(0, t.GetRemain());
		t.IncInterval(30, 70);
		Assert::AreEqual(70, t.GetInterval());
		t.DecInterval(100);
		Assert::AreEqual(0, t.GetInterval());
		CTimeOut	s(3);
		s.SetInterval(9);
		Assert::AreEqual(9, s.GetInterval());
		Assert::AreEqual(0, s.GetRemain());
	}

	TEST_METHOD(MillisecondTimerFiresAndClears)
	{
		CTimeOutMS	t;
		while(clock() == 0)
			::Sleep(1);
		t.Startup(1000000);
		Assert::IsTrue(t.IsActive());
		Assert::IsFalse(t.IsTimeOut());
		Assert::IsFalse(t.ToNextTick(1000000));
		Assert::IsTrue(t.IsTimeOut(0));
		Assert::IsTrue(t.TimeOver(0));
		Assert::IsFalse(t.IsActive());
		Assert::IsFalse(t.TimeOver(0));
	}

	TEST_METHOD(MillisecondToNextTickAccumulates)
	{
		CTimeOutMS	t;
		while(clock() < 100)
			::Sleep(1);
		t.Startup(10);
		clock_t	tStart = clock();
		while(clock() < tStart + 25)
			::Sleep(1);
		Assert::IsTrue(t.ToNextTick(10));
	}
};
