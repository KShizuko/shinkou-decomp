#include "CppUnitTest.h"
#include "Common_tests.h"
#include "MyStack.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(MyStackTests)
{
public:
	TEST_METHOD(LastInFirstOut)
	{
		CMyStack<int>	stack;
		stack.push(1);
		stack.push(2);
		Assert::AreEqual(2, stack.size());
		Assert::AreEqual(2, stack.pop());
		Assert::AreEqual(1, stack.pop());
		Assert::AreEqual(0, stack.size());
		stack.push(3);
		stack.clear();
		Assert::AreEqual(0, stack.size());
	}
};
