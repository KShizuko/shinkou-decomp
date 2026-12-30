#include "CppUnitTest.h"
#include "Common_tests.h"
#include "VarType.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(VarTypeTests)
{
public:
	TEST_METHOD(DefaultIsInvalid)
	{
		VarType	v;
		Assert::IsFalse(v.IsValid());
		Assert::IsFalse(v == v);
	}

	TEST_METHOD(IntAndString)
	{
		VarType	n(42);
		VarType	s("abc");
		Assert::IsTrue(n.IsIntType());
		Assert::IsTrue(s.IsStringType());
		Assert::AreEqual(42, (int)n);
		Assert::AreEqual("abc", (const char*)(const String&)s);
		Assert::AreEqual("42", (const char*)n.Dump());
		Assert::AreEqual("abc", (const char*)s.Dump());
	}

	TEST_METHOD(EqualityByTypeAndValue)
	{
		Assert::IsTrue(VarType(3) == VarType(3));
		Assert::IsFalse(VarType(3) == VarType(4));
		Assert::IsTrue(VarType("a") == VarType("a"));
		Assert::IsFalse(VarType("a") == VarType("b"));
		Assert::IsFalse(VarType(3) == VarType("3"));
		Assert::IsFalse(VarType("s", VarType::TYPE_SYMBOL) == VarType("s", VarType::TYPE_SYMBOL));
		Assert::IsFalse(VarType(5, VarType::TYPE_OBJID) == VarType(5, VarType::TYPE_OBJID));
		Assert::IsTrue(VarType(3) != VarType(4));
	}

	TEST_METHOD(CopyAndAssignKeepTheirOwnString)
	{
		VarType	a("first");
		VarType	b(a);
		VarType	c(7);
		c	= a;
		a	= VarType(1);
		Assert::IsTrue(a.IsIntType());
		Assert::AreEqual("first", (const char*)b.Dump());
		Assert::AreEqual("first", (const char*)c.Dump());
		c	= c;
		Assert::AreEqual("first", (const char*)c.Dump());
	}

	TEST_METHOD(ClearOfAnIntMakesItInvalid)
	{
		VarType	n(5);
		n.Clear();
		Assert::IsFalse(n.IsValid());
	}

	TEST_METHOD(SetDumpsItsMembers)
	{
		VarTypeSet	set;
		set.Push(VarType(1));
		set.Push(VarType("two"));
		Assert::AreEqual(2, set.Size());
		Assert::AreEqual("{ 1, two }", (const char*)DumpString(set));
		Assert::AreEqual("7", (const char*)DumpString(VarType(7)));
	}
};
