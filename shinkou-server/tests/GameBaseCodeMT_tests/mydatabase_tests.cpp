#include "CppUnitTest.h"
#include "Mydb.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(MyDatabaseTests)
{
public:
	TEST_METHOD(CheckSqlRefusesNull)
	{
		Assert::IsFalse(CMyDatabase::CheckSQL(NULL));
	}

	TEST_METHOD(CheckSqlNeedsWhereAndLimit)
	{
		Assert::IsTrue(CMyDatabase::CheckSQL("UPDATE cq_user SET money=1 WHERE id=1 LIMIT 1"));
		Assert::IsFalse(CMyDatabase::CheckSQL("UPDATE cq_user SET money=1 WHERE id=1"));
		Assert::IsFalse(CMyDatabase::CheckSQL("UPDATE cq_user SET money=1 LIMIT 1"));
		Assert::IsTrue(CMyDatabase::CheckSQL("DELETE FROM cq_item WHERE id=1"));
		Assert::IsFalse(CMyDatabase::CheckSQL("DELETE FROM cq_item"));
		Assert::IsTrue(CMyDatabase::CheckSQL("SELECT * FROM cq_user"));
		Assert::IsTrue(CMyDatabase::CheckSQL("INSERT cq_item SET id=1"));
	}

	TEST_METHOD(CheckSqlLooksForTheCapitalWordsAnywhere)
	{
		Assert::IsTrue(CMyDatabase::CheckSQL("update cq_user set money=1"));
		Assert::IsTrue(CMyDatabase::CheckSQL("delete from cq_item"));
		Assert::IsFalse(CMyDatabase::CheckSQL("INSERT cq_leaveword SET words='UPDATE'"));
		Assert::IsTrue(CMyDatabase::CheckSQL("SELECT * FROM cq_log WHERE text='DELETE'"));
		Assert::IsFalse(CMyDatabase::CheckSQL("SELECT 'DELETE'"));
	}
};
