#include "CppUnitTest.h"
#include "Common_tests.h"
#include "T_MyQueue.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(MyQueueTests)
{
public:
	TEST_METHOD(FirstInFirstOutAndZeroWhenEmpty)
	{
		CMyQueue<int>	queue;
		queue.push(1);
		queue.push(2);
		Assert::AreEqual(2, queue.size());
		Assert::AreEqual(1, queue.pop());
		Assert::AreEqual(2, queue.pop());
		Assert::AreEqual(0, queue.pop());
		queue.push(3);
		queue.clear();
		Assert::AreEqual(0, queue.size());
	}
};
