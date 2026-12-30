#include "CppUnitTest.h"
#include "Common_tests.h"
#include "MyHeap.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	class CountedHeap : public CMyHeap
	{
	public:
		CountedHeap() : CMyHeap("TestHeap") {}
		long	Count()			{ return m_uNumAllocsInHeap; }
		const char*	Name()		{ return m_szClassName; }
	};
}

TEST_CLASS(MyHeapTests)
{
public:
	TEST_METHOD(AllocZeroesAndCounts)
	{
		CountedHeap	heap;
		Assert::AreEqual("TestHeap", heap.Name());
		unsigned char*	p = (unsigned char*)heap.Alloc(64);
		Assert::IsNotNull(p);
		Assert::AreEqual(1L, heap.Count());
		for(int i = 0; i < 64; i++)
			Assert::AreEqual(0, (int)p[i]);
		Assert::IsTrue(heap.IsValidPt(p) != FALSE);
		heap.Free(p);
		Assert::AreEqual(0L, heap.Count());
	}

	TEST_METHOD(RefusesZeroAndLowAddresses)
	{
		CountedHeap	heap;
		Assert::IsNull(heap.Alloc(0));
		Assert::AreEqual(0L, heap.Count());
		heap.Free(NULL);
		Assert::IsFalse(heap.IsValidPt(NULL) != FALSE);
		Assert::IsFalse(heap.IsValidPt((void*)0x1000) != FALSE);
	}
};
