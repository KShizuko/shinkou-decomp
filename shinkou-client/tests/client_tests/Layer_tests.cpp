#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "Layer.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(ClientLayerMethods)
{
public:
    TEST_METHOD(NewCreatesTheHeapAndDeleteDestroysItAtZero)
    {
        Assert::IsTrue(CLayer::s_hHeap == NULL && CLayer::s_uNumAllocsInHeap == 0);
        CLayer* a = new CLayer;
        Assert::IsTrue(a != NULL && CLayer::s_hHeap != NULL && CLayer::s_uNumAllocsInHeap == 1);
        CLayer* b = new CLayer;
        Assert::IsTrue(b != NULL && CLayer::s_uNumAllocsInHeap == 2);
        delete a;
        Assert::IsTrue(CLayer::s_hHeap != NULL && CLayer::s_uNumAllocsInHeap == 1);
        delete b;
        Assert::IsTrue(CLayer::s_hHeap == NULL && CLayer::s_uNumAllocsInHeap == 0);
        CLayer::operator delete(NULL);
        Assert::IsTrue(CLayer::s_hHeap == NULL && CLayer::s_uNumAllocsInHeap == 0);
    }
    TEST_METHOD(CtorZeroesTheThreeFields)
    {
        CLayer* p = new CLayer;
        Assert::IsTrue(p->usTerrain == 0 && p->usMask == 0 && p->sAltitude == 0);
        p->usTerrain = 7; p->usMask = 3; p->sAltitude = -5;
        delete p;
        Assert::IsTrue(CLayer::s_hHeap == NULL);
    }
};
