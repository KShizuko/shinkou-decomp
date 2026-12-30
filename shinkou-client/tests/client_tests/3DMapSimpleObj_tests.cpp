#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "3DMapSimpleObj.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(ClientMapSimpleObjHeader)
{
public:
    TEST_METHOD(TheTypeIsNine)
    {
        Assert::IsTrue(MAP_3DSIMPLE == 9);
    }
};
