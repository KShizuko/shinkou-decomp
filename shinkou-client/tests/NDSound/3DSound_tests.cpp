#include "CppUnitTest.h"
#include <cstddef>
#include "3DSound.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(Sound3DWithoutRuntime)
{
public:

    TEST_METHOD(ResetOrigPosStoresPositions)
    {
        C3DSound s;
        s.ResetOrigPos(3, -4, 5);
        Assert::AreEqual(3,  s.GetWorldX());
        Assert::AreEqual(-4, s.GetWorldY());
        Assert::AreEqual(5,  s.GetWorldZ());
    }

    TEST_METHOD(SetVolumeWithoutManagerOnlyRecords)
    {
        C3DSound s;
        s.SetVolume(37);
        Assert::AreEqual(37, s.GetVolume());
    }

    TEST_METHOD(IsBeginningCountsTenCalls)
    {
        C3DSound s;
        int nTrue = 0;
        for (int i = 0; i < 20; i++)
            if (s.IsBeginning()) nTrue++;
        Assert::AreEqual(9, nTrue);
        Assert::AreEqual<BOOL>(0, s.IsBeginning());
    }
};
