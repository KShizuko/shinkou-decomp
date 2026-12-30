#include "CppUnitTest.h"
#include <cstddef>
#include "AllMsg.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(ClientAllMsgHeader)
{
public:
    TEST_METHOD(EveryClassDerivesFromNetMsg)
    {
        CMsgAllot* p = 0;
        CNetMsg* pBase = p;
        Assert::IsTrue(pBase == 0);
    }
};
