#include "stdafx.h"
#include "StrRes.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <cstring>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static const char* FixtureDir(char* buf, size_t cb)
{
    const char* file = __FILE__;
    const char* slash = strrchr(file, '\\');
    const char* slash2 = strrchr(file, '/');
    if (slash2 > slash) slash = slash2;
    size_t n = slash ? (size_t)(slash - file + 1) : 0;
    if (n + strlen("fixtures\\strres") + 1 > cb) { buf[0] = 0; return buf; }
    memcpy(buf, file, n);
    buf[n] = 0;
    strcat(buf, "fixtures\\strres");
    return buf;
}

struct FixtureCwd
{
    char m_szOld[MAX_PATH];
    BOOL m_bOk;
    FixtureCwd()
    {
        char szDir[MAX_PATH];
        m_szOld[0] = 0;
        GetCurrentDirectoryA(MAX_PATH, m_szOld);
        m_bOk = SetCurrentDirectoryA(FixtureDir(szDir, sizeof(szDir)));
    }
    ~FixtureCwd() { if (m_szOld[0]) SetCurrentDirectoryA(m_szOld); }
};

TEST_CLASS(StrResTests)
{
public:
    TEST_METHOD(EmptyTableAnswersError)
    {
        CStrRes res;
        Assert::AreEqual("ERROR", res.GetStr(1));
        Assert::AreEqual(g_szStrResError, res.GetStr(1));
    }

    TEST_METHOD(InitReadsTheFixture)
    {
        FixtureCwd cwd;
        Assert::IsTrue(cwd.m_bOk != FALSE);
        CStrRes res;
        res.Init();
        Assert::AreEqual("Hello", res.GetStr(1));
        Assert::AreEqual("A text with spaces and an = sign inside", res.GetStr(2));
        Assert::AreEqual("ERROR", res.GetStr(3));
        Assert::AreEqual("Error", res.GetStr(10017));
        Assert::AreEqual("ERROR", res.GetStr(7));
        Assert::AreEqual("ERROR", res.GetStr(0));
    }

    TEST_METHOD(InitTwiceAndDestroy)
    {
        FixtureCwd cwd;
        Assert::IsTrue(cwd.m_bOk != FALSE);
        CStrRes res;
        res.Init();
        res.Init();
        Assert::AreEqual("Hello", res.GetStr(1));
        res.Destroy();
        Assert::AreEqual("ERROR", res.GetStr(1));
        Assert::AreEqual("ERROR", res.GetStr(10017));
        res.Destroy();
        Assert::AreEqual("ERROR", res.GetStr(2));
    }
};
