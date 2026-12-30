#include "CppUnitTest.h"
#include "Common_tests.h"
#include "TickOver.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(TickOverTests)
{
public:
	TEST_METHOD(StartupAndNextPeriod)
	{
		CTickOver	tick;
		tick.Startup(100, 10);
		Assert::IsFalse(tick.IsTickOver(109));
		Assert::IsTrue(tick.IsTickOver(110));
		Assert::IsFalse(tick.ToNextTime(105));
		Assert::IsTrue(tick.ToNextTime(115));
		Assert::AreEqual(110, tick.GetBegin());
		Assert::AreEqual(120, tick.GetEnd());
		Assert::AreEqual(10, tick.GetDurable());
		Assert::AreEqual(5, tick.GetDurable(115));
	}
};
