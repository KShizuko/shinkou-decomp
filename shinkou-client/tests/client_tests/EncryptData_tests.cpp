#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "EncryptData.h"
#include "ImageString.h"
#include "FDword.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(ClientEncryptDataMethods)
{
public:
    TEST_METHOD(SetValueGetValueRoundTrips)
    {
        CEncryptData data;
        Assert::AreEqual(0, data.GetValue());
        data.SetValue(12345);
        Assert::AreEqual(12345, data.GetValue());
        data.SetValue(-1);
        Assert::AreEqual(-1, data.GetValue());
        data.SetValue(0x7FFFFFFF);
        Assert::AreEqual(0x7FFFFFFF, data.GetValue());
        data.SetValue(0x01020304);
        Assert::AreEqual(0x01020304, data.GetValue());
    }

    TEST_METHOD(TwoInstancesKeepTheirOwnValues)
    {
        CEncryptData a1;
        CEncryptData a2;
        a1.SetValue(100);
        a2.SetValue(200);
        Assert::AreEqual(100, a1.GetValue());
        Assert::AreEqual(200, a2.GetValue());
    }
};
