#include "CppUnitTest.h"
#include "Common_tests.h"
#include "Containers_tests.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(AutoLinkTests)
{
public:
	TEST_METHOD(SlavesSeeTheOwner)
	{
		TestObj	obj(5);
		CAutoLink<TestObj>	a;
		a	= &obj;
		CAutoLink<TestObj>	b(a);
		CAutoLink<TestObj>	c(&obj);
		Assert::IsTrue((TestObj*)a == &obj);
		Assert::IsTrue((TestObj*)b == &obj);
		Assert::IsTrue((TestObj*)c == &obj);
		Assert::AreEqual((OBJID)5, a->GetID());
	}

	TEST_METHOD(MasterClearEmptiesEverySlave)
	{
		TestObj	obj(1);
		CAutoLink<TestObj>	a(&obj);
		CAutoLink<TestObj>	b(&obj);
		obj.m_link.Clear();
		Assert::IsNull((TestObj*)a);
		Assert::IsNull((TestObj*)b);
	}

	TEST_METHOD(SlaveClearLeavesTheOthers)
	{
		TestObj	obj(1);
		CAutoLink<TestObj>	a(&obj);
		CAutoLink<TestObj>	b(&obj);
		CAutoLink<TestObj>	c(&obj);
		b.Clear();
		Assert::IsNull((TestObj*)b);
		Assert::IsTrue((TestObj*)a == &obj);
		Assert::IsTrue((TestObj*)c == &obj);
		obj.m_link.Clear();
		Assert::IsNull((TestObj*)a);
		Assert::IsNull((TestObj*)c);
	}

	TEST_METHOD(SlaveGoingOutOfScopeUnlinksItself)
	{
		TestObj	obj(1);
		CAutoLink<TestObj>	a(&obj);
		{
			CAutoLink<TestObj>	b(&obj);
		}
		obj.m_link.Clear();
		Assert::IsNull((TestObj*)a);
	}

	TEST_METHOD(ReassignMovesToTheOtherOwner)
	{
		TestObj	one(1);
		TestObj	two(2);
		CAutoLink<TestObj>	a(&one);
		a	= &two;
		one.m_link.Clear();
		Assert::IsTrue((TestObj*)a == &two);
	}
};
