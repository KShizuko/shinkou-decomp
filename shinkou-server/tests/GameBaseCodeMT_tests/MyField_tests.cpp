#include "CppUnitTest.h"
#include "Mydb.h"
#include <type_traits>
#include <utility>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	class CTestField : public CMyField
	{
	public:
		using CMyField::operator=;
		explicit CTestField(unsigned long ulType, char* pszBuffer = NULL)
		{
			m_ulType = ulType;
			m_pMyField = this;
			m_szVal = pszBuffer;
			m_dVal = 0;
		}
		void	RootAt(CTestField& root)	{ m_ulType = root.m_ulType; m_pMyField = &root; }
	};

	static_assert(std::is_same<decltype(std::declval<CTestField&>() = 1), void>::value, "");
	static_assert(std::is_same<decltype(std::declval<CTestField&>() = (LPCTSTR)"x"), void>::value, "");
}

TEST_CLASS(MyFieldTests)
{
public:
	TEST_METHOD(IntegerAssignmentStores)
	{
		CTestField	f(FIELD_TYPE_LONG);
		f = 5;
		Assert::AreEqual(5, (int)f);
		f = (long)-7;
		Assert::AreEqual(-7L, (long)f);
		f = (unsigned long)4000000000ul;
		Assert::AreEqual(4000000000ul, (unsigned long)f);

		CTestField	s(FIELD_TYPE_SHORT);
		s = 300;
		Assert::AreEqual(300, (int)s);
	}

	TEST_METHOD(TinyAssignmentStoresOneByte)
	{
		CTestField	t(FIELD_TYPE_TINY);
		t = 0x12345678;
		t = (unsigned char)200;
		Assert::AreEqual((unsigned char)200, (unsigned char)t);
		Assert::AreEqual(0x123456C8, (int)t);
		t = (char)-3;
		Assert::AreEqual((char)-3, (char)t);
	}

	TEST_METHOD(AssignmentOfAnotherTypeStoresNothing)
	{
		CTestField	f(FIELD_TYPE_LONG);
		f = 9;
		f = 2.5;
		f = (float)1.5f;
		f = (unsigned char)1;
		Assert::AreEqual(9, (int)f);

		CTestField	d(FIELD_TYPE_DOUBLE);
		d = 2.5;
		d = 4;
		Assert::AreEqual(2.5, (double)d);
		Assert::AreEqual(-1, (int)d);
	}

	TEST_METHOD(StringAssignmentCopiesIntoTheBuffer)
	{
		char	sz[16] = "";
		CTestField	f(FIELD_TYPE_STRING, sz);
		f = "abc";
		Assert::AreEqual("abc", sz);

		char	szVar[16] = "old";
		CTestField	v(FIELD_TYPE_VAR_STRING, szVar);
		v = "new";
		Assert::AreEqual("old", szVar);
	}

	TEST_METHOD(FloatAssignmentStoresTheFloat)
	{
		CTestField	f(FIELD_TYPE_FLOAT);
		f = 1.5f;
		Assert::AreEqual(1.5f, (float)f);
		f = 2.5;
		Assert::AreEqual(1.5f, (float)f);
	}

	TEST_METHOD(AssignmentWritesTheRoot)
	{
		CTestField	root(FIELD_TYPE_LONG);
		root = 1;
		CTestField	copy(FIELD_TYPE_LONG);
		copy = 2;
		copy.RootAt(root);
		copy = 7;
		Assert::AreEqual(7, (int)root);
		Assert::AreEqual(2, (int)copy);
	}
};
