#include "CppUnitTest.h"
#include "Common_tests.h"
#include "Containers_tests.h"
#include "GameObjArray.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(GameObjArrayTests)
{
public:
	TEST_METHOD(SlotsIterateAndRelease)
	{
		TestObj	one(1), two(2);
		CGameObjArray<TestObj>*	pSet = CGameObjArray<TestObj>::CreateNew(2, true);
		(*pSet)[0]	= &one;
		(*pSet)[1]	= &two;
		Assert::AreEqual(2, pSet->Size());
		Assert::IsTrue(pSet->GetObj(2) == &two);
		String	strSeen;
		for(CGameObjArray<TestObj>::Iterator iter = pSet->NewEnum(); iter.Next(); )
			strSeen	+= DumpString(iter->GetID());
		Assert::AreEqual("21", (const char*)strSeen);
		Assert::IsTrue(pSet->Resize(3));
		Assert::IsNull(pSet->GetObjByIndex(2));
		pSet->Release();
		Assert::AreEqual(1, one.m_nReleased);
		Assert::AreEqual(1, two.m_nReleased);
	}

	TEST_METHOD(DelObjReleasesAndEmptiesTheSlot)
	{
		TestObj	one(1), two(2);
		CGameObjArray<TestObj>*	pSet = CGameObjArray<TestObj>::CreateNew(2, true);
		(*pSet)[0]	= &one;
		(*pSet)[1]	= &two;
		CGameObjArray<TestObj>::Iterator iter = pSet->NewEnum();
		Assert::IsTrue(iter.Next());
		Assert::IsTrue(pSet->DelObj(iter));
		Assert::AreEqual(1, two.m_nReleased);
		Assert::IsNull(pSet->GetObjByIndex(1));
		Assert::AreEqual(2, pSet->Size());
		(*pSet)[1]	= NULL;
		pSet->Release();
		Assert::AreEqual(1, one.m_nReleased);
		Assert::AreEqual(1, two.m_nReleased);
	}
};
