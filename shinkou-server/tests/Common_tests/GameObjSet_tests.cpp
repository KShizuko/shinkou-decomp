#include "CppUnitTest.h"
#include "Common_tests.h"
#include "Containers_tests.h"
#include "GameObjSet.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(GameObjSetTests)
{
public:
	TEST_METHOD(OwnerReleasesOnDeleteAndOnRelease)
	{
		TestObj	one(1), two(2), three(3);
		CGameObjSet<TestObj>*	pSet = CGameObjSet<TestObj>::CreateNew(true);
		pSet->AddObj(&one);
		pSet->AddObj(&two);
		pSet->AddObj(&three);
		Assert::AreEqual(3, pSet->GetAmount());
		Assert::IsTrue(pSet->GetObjByIndex(1) == &two);
		Assert::IsTrue(pSet->DelObj(2));
		Assert::AreEqual(1, two.m_nReleasedByOwner);
		Assert::IsTrue(pSet->PopObj(3) == &three);
		Assert::AreEqual(0, three.m_nReleasedByOwner);
		pSet->Release();
		Assert::AreEqual(1, one.m_nReleasedByOwner);
		Assert::AreEqual(0, three.m_nReleasedByOwner);
	}

	TEST_METHOD(NotOwnerReleasesNothing)
	{
		TestObj	one(1);
		CGameObjSet<TestObj>*	pSet = CGameObjSet<TestObj>::CreateNew(false);
		pSet->AddObj(&one);
		Assert::IsTrue(pSet->DelObj(1));
		pSet->AddObj(&one);
		pSet->Release();
		Assert::AreEqual(0, one.m_nReleasedByOwner);
	}

	TEST_METHOD(DeleteWhileIteratingBackwards)
	{
		TestObj	one(1), two(2), three(3);
		CGameObjSet<TestObj>*	pSet = CGameObjSet<TestObj>::CreateNew(true);
		pSet->AddObj(&one);
		pSet->AddObj(&two);
		pSet->AddObj(&three);
		String	strSeen;
		for(CGameObjSet<TestObj>::Iterator iter = pSet->NewEnum(); iter.Next(); )
		{
			strSeen	+= DumpString(iter->GetID());
			if(iter->GetID() == 2)
				Assert::IsTrue(pSet->DelObj(iter));
		}
		Assert::AreEqual("321", (const char*)strSeen);
		Assert::AreEqual(2, pSet->GetAmount());
		Assert::AreEqual(1, two.m_nReleasedByOwner);
		Assert::IsNull(pSet->GetObj(2));
		pSet->Release();
	}
};
