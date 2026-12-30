#include "CppUnitTest.h"
#include "Common_tests.h"
#include "Containers_tests.h"
#include "T_SingleMap.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(SingleMapTests)
{
public:
	TEST_METHOD(AddGetDeleteInIdOrder)
	{
		TestObj	one(1), two(2), three(3);
		CSingleMap<TestObj>*	pMap = CSingleMap<TestObj>::CreateNew(true);
		pMap->AddObj(&three);
		pMap->AddObj(&one);
		pMap->AddObj(&two);
		Assert::AreEqual(3, pMap->GetAmount());
		Assert::IsTrue(pMap->GetObj(2) == &two);
		Assert::IsNull(pMap->GetObj(9));
		String	strSeen;
		for(ISingleMap<TestObj>::Iter i = pMap->Begin(); i != pMap->End(); i++)
			strSeen	+= DumpString(pMap->GetObjByIter(i)->GetID());
		Assert::AreEqual("123", (const char*)strSeen);
		Assert::IsTrue(pMap->DelObj(1));
		Assert::AreEqual(1, one.m_nReleasedByOwner);
		Assert::IsFalse(pMap->DelObj(1));
		pMap->Release();
		Assert::AreEqual(1, two.m_nReleasedByOwner);
		Assert::AreEqual(1, three.m_nReleasedByOwner);
	}

	TEST_METHOD(DeleteWhileIterating)
	{
		TestObj	one(1), two(2), three(3);
		CSingleMap<TestObj>*	pMap = CSingleMap<TestObj>::CreateNew(true);
		pMap->AddObj(&one);
		pMap->AddObj(&two);
		pMap->AddObj(&three);
		String	strSeen;
		for(CSingleMap<TestObj>::Iterator iter = pMap->NewEnum(); iter.Next(); )
		{
			strSeen	+= DumpString(iter->GetID());
			if(iter->GetID() == 2)
				Assert::IsTrue(pMap->DelObj(iter));
		}
		Assert::AreEqual("123", (const char*)strSeen);
		Assert::AreEqual(2, pMap->Size());
		Assert::AreEqual(1, two.m_nReleasedByOwner);
		pMap->Release();
	}

	TEST_METHOD(NotOwnerReleasesNothing)
	{
		TestObj	one(1);
		CSingleMap<TestObj>*	pMap = CSingleMap<TestObj>::CreateNew(false);
		pMap->AddObj(&one);
		Assert::IsTrue(pMap->DelObj(1));
		pMap->AddObj(&one);
		pMap->Release();
		Assert::AreEqual(0, one.m_nReleasedByOwner);
	}
};
