#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "BoothNpc.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(ClientBoothNpcHeader)
{
public:
    TEST_METHOD(TheMaskTableIsWhole)
    {
        for (int d = 0; d < 4; d++)
            for (int i = 0; i < 5; i++)
            {
                Assert::IsTrue(BoothMaskOffset[d][i][0] == BoothMaskOffset[d + 4][i][0]);
                Assert::IsTrue(BoothMaskOffset[d][i][1] == BoothMaskOffset[d + 4][i][1]);
            }
        Assert::IsTrue(BoothMaskOffset[0][0][0] == -1);
        Assert::IsTrue(BoothMaskOffset[0][4][0] == 1);
        Assert::IsTrue(BoothMaskOffset[1][1][1] == -1);
        Assert::IsTrue(BoothMaskOffset[2][0][1] == 1);
        Assert::IsTrue(BoothMaskOffset[3][1][0] == -1);
        Assert::IsTrue(BoothMaskOffset[3][3][1] == -1);
    }
};
