#include "CppUnitTest.h"
#include "Common_tests.h"
#include "Array.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(ArrayTests)
{
public:
	TEST_METHOD(PushIndexDump)
	{
		Array<int>	set;
		set.Push(1);
		set.Push(2);
		set.Push(3);
		Assert::AreEqual(3, set.Size());
		Assert::AreEqual(2, set[1]);
		Assert::AreEqual("{ 1, 2, 3 }", (const char*)set.Dump());
		Array<int>	sized(2);
		Assert::AreEqual("{ 0, 0 }", (const char*)sized.Dump());
	}

	TEST_METHOD(IterateInOrder)
	{
		Array<int>	set;
		for(int i = 1; i <= 4; i++)
			set.Push(i * 10);
		int		nSum = 0, nCount = 0;
		for(Array<int>::Iterator iter = set.NewEnum(); iter.Next(); )
		{
			nSum	+= *(int*)iter;
			nCount++;
		}
		Assert::AreEqual(4, nCount);
		Assert::AreEqual(100, nSum);
	}

	TEST_METHOD(DeleteWhileIterating)
	{
		Array<int>	set;
		for(int i = 1; i <= 5; i++)
			set.Push(i);
		String	strSeen;
		for(Array<int>::Iterator iter = set.NewEnum(); iter.Next(); )
		{
			int	n = *(int*)iter;
			strSeen	+= DumpString(n);
			if(n % 2 == 0)
				Assert::IsTrue(set.DelObj(iter));
		}
		Assert::AreEqual("12345", (const char*)strSeen);
		Assert::AreEqual("{ 1, 3, 5 }", (const char*)set.Dump());
	}

	TEST_METHOD(AddWhileIteratingIsNotVisited)
	{
		Array<int>	set;
		set.Push(1);
		set.Push(2);
		int		nCount = 0;
		for(Array<int>::Iterator iter = set.NewEnum(); iter.Next(); )
		{
			nCount++;
			if(nCount == 1)
				set.Push(99);
		}
		Assert::AreEqual(2, nCount);
		Assert::AreEqual(3, set.Size());
	}

	TEST_METHOD(CopyIsDeep)
	{
		Array<int>	a;
		a.Push(1);
		Array<int>	b(a);
		b.Push(2);
		a	= a;
		Assert::AreEqual(1, a.Size());
		Assert::AreEqual(2, b.Size());
	}
};
