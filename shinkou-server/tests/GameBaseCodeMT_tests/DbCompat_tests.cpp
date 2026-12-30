#include "CppUnitTest.h"
#include "Mydb.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(DbCompatNameTests)
{
public:
	TEST_METHOD(OnlyTheReservedNamesAreQuoted)
	{
		Assert::AreEqual("`force`", DbCompatName("force"));
		Assert::AreEqual("`condition`", DbCompatName("condition"));
		Assert::AreEqual("`range`", DbCompatName("range"));
		Assert::AreEqual("`force`", DbCompatName("FORCE"));
		Assert::AreEqual("id", DbCompatName("id"));
		Assert::AreEqual("forceful", DbCompatName("forceful"));
		Assert::AreEqual("", DbCompatName(""));
		Assert::IsNull(DbCompatName(NULL));
	}

	TEST_METHOD(OtherNamesAreTheSamePointer)
	{
		const char*	psz = "money";
		Assert::IsTrue(DbCompatName(psz) == psz);
	}
};

TEST_CLASS(DbTextTests)
{
public:
	TEST_METHOD(QuotesAndBackslashesAreEscaped)
	{
		Assert::AreEqual("it\\'s", CDbText("it's").Str());
		Assert::AreEqual("\\\"a\\\\b\\\"", CDbText("\"a\\b\"").Str());
		Assert::AreEqual("x\\' OR 1=1 #", CDbText("x' OR 1=1 #").Str());
	}

	TEST_METHOD(OtherTextIsLeftAsItIs)
	{
		Assert::AreEqual("Torvald", CDbText("Torvald").Str());
		Assert::AreEqual("\xD0\xC5\xD1\xF6", CDbText("\xD0\xC5\xD1\xF6").Str());
		Assert::AreEqual("", CDbText("").Str());
		Assert::AreEqual("", CDbText(NULL).Str());
	}
};
