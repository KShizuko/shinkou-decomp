#include "CppUnitTest.h"
#include "Common_tests.h"
#include "Index.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(IndexTests)
{
public:
	TEST_METHOD(AddFindDelete)
	{
		Index<int, int>	idx;
		Assert::IsTrue(idx.Add(5, 50));
		Assert::IsTrue(idx.Add(1, 10));
		Assert::IsTrue(idx.IsIn(5));
		Assert::IsFalse(idx.IsIn(2));
		Assert::AreEqual(50, idx[5]);
		Assert::AreEqual(10, idx.At(1));
		idx.Add(5, 55);
		Assert::AreEqual(55, idx[5]);
		Assert::AreEqual((DWORD)2, idx.Size());
		idx.Del(5);
		Assert::IsFalse(idx.IsIn(5));
	}

	TEST_METHOD(IteratesInKeyOrder)
	{
		Index<int, int>	idx;
		idx.Add(3, 30);
		idx.Add(1, 10);
		idx.Add(2, 20);
		int		nPrev = 0;
		for(Index<int, int>::Iterator iter = idx.Begin(); iter != idx.End(); iter++)
		{
			Assert::IsTrue(idx.Key(iter) > nPrev);
			Assert::AreEqual(idx.Key(iter) * 10, idx.Data(iter));
			nPrev	= idx.Key(iter);
		}
		Assert::AreEqual("{ (1,10), (2,20), (3,30) }", (const char*)idx.Dump());
	}
};
