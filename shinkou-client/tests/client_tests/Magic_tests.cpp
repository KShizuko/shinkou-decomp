#include "CppUnitTest.h"
#include <cstddef>
#include <cstring>
#include <type_traits>
#include "Magic.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static const char* MagicFixtureDir(char* buf, size_t cb)
{
    const char* file = __FILE__;
    const char* slash = strrchr(file, '\\');
    const char* slash2 = strrchr(file, '/');
    if (slash2 > slash) slash = slash2;
    size_t n = slash ? (size_t)(slash - file + 1) : 0;
    if (n + strlen("fixtures\\magicdata") + 1 > cb) { buf[0] = 0; return buf; }
    memcpy(buf, file, n);
    buf[n] = 0;
    strcat(buf, "fixtures\\magicdata");
    return buf;
}

TEST_CLASS(ClientMagicHeaders)
{
public:

    TEST_METHOD(MagicDataReadsTheIniColumnsInRecordOrder)
    {
        char szOld[MAX_PATH] = "", szDir[MAX_PATH];
        GetCurrentDirectoryA(MAX_PATH, szOld);
        Assert::IsTrue(SetCurrentDirectoryA(MagicFixtureDir(szDir, sizeof(szDir))) != FALSE);
        {
            CMagicData data;
            MagicTypeInfo info;
            memset(&info, 0, sizeof(info));
            Assert::IsTrue(data.GetMagicTypeInfo(1000, 6, info) != FALSE);
            Assert::AreEqual((unsigned)1000, (unsigned)info.idMagicType);
            Assert::AreEqual("FireBall", info.szName);
            Assert::AreEqual((unsigned)2, (unsigned)info.dwCrime);
            Assert::AreEqual((unsigned)8, (unsigned)info.dwPower);
            Assert::AreEqual((unsigned)19, (unsigned)info.dwWeaponSubType);
            Assert::AreEqual((unsigned)32, (unsigned)info.dwSenderAction);
            Assert::AreEqual("Up~2", info.szDisc);
            Assert::AreEqual("Attack~one", info.szDiscEx);
            Assert::AreEqual("IntE", info.szIntoneEffect);
            Assert::AreEqual("SendS", info.szSenderSound);
            Assert::AreEqual((unsigned)7, (unsigned)info.dwTargetDelay);
            Assert::AreEqual("Trc", info.szTraceEffect);
            Assert::AreEqual((unsigned)33, (unsigned)info.dwScreenRepresent);
            Assert::AreEqual((unsigned)1, (unsigned)info.dwCanBeusedInMarket);
            Assert::AreEqual((unsigned)35, (unsigned)info.dwTargetWoundDelay);

            Assert::IsTrue(data.GetMagicTypeInfo(1000, 7, info) != FALSE);
            Assert::AreEqual("Attack~two", info.szDiscEx);
            Assert::IsFalse(data.GetMagicTypeInfo(1000, 8, info) != FALSE);
            Assert::IsFalse(data.GetMagicTypeInfo(1001, 6, info) != FALSE);
        }
        SetCurrentDirectoryA(szOld);
    }
};
