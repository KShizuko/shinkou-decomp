#include "CppUnitTest.h"
#include "AllHeads.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(ClockTests)
{
	static time_t	Ago(unsigned long nMs)		{ return (clock_t)((unsigned long)clock() - nMs); }
	static time_t	Ahead(unsigned long nMs)	{ return (clock_t)((unsigned long)clock() + nMs); }
public:
	TEST_METHOD(TimeGoneIsCountedAcrossTheWrap)
	{
		const unsigned long	aGone[] = { 0, 5000, 60000, 0x7FFFFFFF, 0x80000001 };
		for(int i = 0; i < 5; i++)
		{
			const unsigned long	nGone = ClockElapsed(Ago(aGone[i]));
			Assert::IsTrue(nGone >= aGone[i] && nGone < aGone[i] + 1000);
		}
		Assert::AreEqual(0ul, ClockElapsed(Ahead(60000)), L"a stamp a little ahead: no time gone, not 49 days");
	}
	TEST_METHOD(ATimeSetAheadComesOnce)
	{
		Assert::IsTrue(ClockReached(Ago(0)));
		Assert::IsTrue(ClockReached(Ago(5000)));
		Assert::IsFalse(ClockReached(Ahead(5000)));
		Assert::IsTrue(ClockReached(Ago(0x7FFFFFF0)));
		Assert::IsFalse(ClockReached(Ahead(0x7FFFFFF0)), L"over the turn into the negative");
	}
};
