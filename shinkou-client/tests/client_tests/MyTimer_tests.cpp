#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MyTimer.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(ClientMyTimerMethods)
{
public:
    TEST_METHOD(ConstructedTimerIsInactiveAndStartupActivatesIt)
    {
        CMyTimer t;
        Assert::IsFalse(t.IsActive());
        Assert::AreEqual((DWORD) 0, t.GetInterval());
        Assert::IsFalse(t.IsTimeOut());
        t.Startup(60000);
        Assert::IsTrue(t.IsActive());
        Assert::AreEqual((DWORD) 60000, t.GetInterval());
        Assert::IsFalse(t.IsTimeOut());
        t.Clear();
        Assert::IsFalse(t.IsActive());
        Assert::AreEqual((DWORD) 0, t.GetInterval());
    }
};
