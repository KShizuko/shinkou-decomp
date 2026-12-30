#include "CppUnitTest.h"
#include "Common_tests.h"
#include "Containers_tests.h"
#include "T_SafePtr.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(SafePtrTests)
{
public:
	TEST_METHOD(ComparesAndConverts)
	{
		TestObj	obj(1);
		TSafePtr<TestObj, 7>	p(&obj);
		Assert::AreEqual(1, p == &obj);
		Assert::AreEqual(0, p == (TestObj*)NULL);
		Assert::IsTrue((TestObj*)p == &obj);
		Assert::AreEqual((OBJID)1, p->GetID());
	}

	TEST_METHOD(NullIsAllowedByTheConversion)
	{
		TSafePtr<TestObj, 7>	p;
		Assert::AreEqual(1, p == (TestObj*)NULL);
		Assert::IsNull((TestObj*)p);
	}
};
