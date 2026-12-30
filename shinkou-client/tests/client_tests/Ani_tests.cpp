#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include <vector>
#include <string>
#include "Ani.h"
#include "nd_bitmap.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

DWORD Str2ID(const char* str);

namespace
{
    class TestFrameSet : public IFrameSet
    {
    public:
        std::vector<const char*> frames;
        unsigned long GetFrameAmount() override { return (unsigned long) frames.size(); }
        char* GetFrameByIndex(int nIndex) override { return const_cast<char*>(frames[nIndex]); }
    };
}

TEST_CLASS(ClientAni)
{
public:

    TEST_METHOD(DataAniStaticsAreCreated)
    {
        Assert::IsNotNull(CAni::s_pDai);
        Assert::IsNotNull(CAni::s_pFrameSet);
    }

    TEST_METHOD(CreateFromEmptyFrameSetIsLoadedWithNoFrames)
    {
        TestFrameSet set;
        CAni ani;
        Assert::IsTrue(ani.Create(&set) != FALSE);
        Assert::AreEqual((int) ANISTATUS_LOADED, ani.GetStatus());
        Assert::AreEqual(0, ani.GetFrameAmount());
        Assert::IsNull(ani.GetFrame(0));
        Assert::IsTrue(ani.Show(0, 0, 0) == FALSE);
        ani.Destroy();
        Assert::AreEqual((int) ANISTATUS_INIT, ani.GetStatus());
    }

    TEST_METHOD(CreateFromNullFrameSetFails)
    {
        CAni ani;
        Assert::IsTrue(ani.Create((IFrameSet*) NULL) == FALSE);
        Assert::AreEqual((int) ANISTATUS_FAILED, ani.GetStatus());
    }

    TEST_METHOD(CreateWithNullFrameNameFailsAndFreesTheFrame)
    {
        TestFrameSet set;
        set.frames.push_back(NULL);
        CAni ani;
        Assert::IsTrue(ani.Create(&set) == FALSE);
        Assert::AreEqual((int) ANISTATUS_FAILED, ani.GetStatus());
        Assert::AreEqual(0, ani.GetFrameAmount());
    }

    TEST_METHOD(DynamicAniKeepsItsNames)
    {
        CDynamicAni* p = new CDynamicAni("ani/test.ani", "Walk", TRUE);
        Assert::AreEqual("ani/test.ani", p->m_szIniFile);
        Assert::AreEqual("Walk", p->m_szIndex);
        Assert::IsTrue(p->m_bHalf != FALSE);
        Assert::AreEqual((DWORD) Str2ID("ani/test.aniWalk"), (DWORD) p->m_idAni);
        Assert::AreEqual((int) ANISTATUS_INIT, p->GetStatus());
        delete p;
    }
};
