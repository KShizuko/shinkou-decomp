#include "CppUnitTest.h"
#include <type_traits>
#include "NetCmd.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(ClientNetCmd)
{
public:
    TEST_METHOD(SendersAreStatic)
    {
        Assert::IsTrue(std::is_empty<CNetCmd>::value);
    }
};
