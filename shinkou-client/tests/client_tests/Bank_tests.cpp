#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "Bank.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(ClientBankMethods)
{
public:
    TEST_METHOD(ConstructedBankIsClosed)
    {
        CBank bank;
        Assert::AreEqual((OBJID) ID_NONE, bank.GetId());
        Assert::AreEqual((DWORD) 0, bank.GetMoney());
        bank.Open(17);
        bank.SetMoney(250);
        Assert::AreEqual((OBJID) 17, bank.GetId());
        Assert::AreEqual((DWORD) 250, bank.GetMoney());
        bank.Close();
        Assert::AreEqual((OBJID) ID_NONE, bank.GetId());
        Assert::AreEqual((DWORD) 0, bank.GetMoney());
    }
};
