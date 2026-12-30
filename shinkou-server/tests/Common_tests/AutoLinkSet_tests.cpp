#include "CppUnitTest.h"
#include "Common_tests.h"
#include "Containers_tests.h"
#include "AutoLinkSet.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(AutoLinkSetTests)
{
public:
	TEST_METHOD(AddGetDelete)
	{
		TestObj	one(1);
		TestObj	two(2);
		CAutoLinkSet<TestObj>*	pSet = CAutoLinkSet<TestObj>::CreateNew();
		Assert::IsTrue(pSet->AddObj(&one));
		Assert::IsTrue(pSet->AddObj(&two));
		Assert::AreEqual(2, pSet->Size());
		Assert::IsTrue(pSet->GetObj(2) == &two);
		Assert::IsNull(pSet->GetObj(3));
		Assert::IsTrue(pSet->DelObj(1));
		Assert::IsFalse(pSet->DelObj(1));
		Assert::AreEqual(1, pSet->Size());
		pSet->Release();
	}

	TEST_METHOD(IterationDropsClearedLinksAndRunsBackwards)
	{
		TestObj	one(1);
		TestObj	two(2);
		TestObj	three(3);
		CAutoLinkSet<TestObj>*	pSet = CAutoLinkSet<TestObj>::CreateNew();
		pSet->AddObj(&one);
		pSet->AddObj(&two);
		pSet->AddObj(&three);
		two.m_link.Clear();
		String	strSeen;
		for(CAutoLinkSet<TestObj>::Iterator iter = pSet->NewEnum(); iter.Next(); )
			strSeen	+= DumpString(iter->GetID());
		Assert::AreEqual("31", (const char*)strSeen);
		Assert::AreEqual(2, pSet->Size());
		pSet->Release();
	}
};
