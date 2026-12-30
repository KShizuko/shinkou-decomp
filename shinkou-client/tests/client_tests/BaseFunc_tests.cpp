#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "BaseFunc.h"
#include "NetworkDef.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(ClientBaseFuncHeader)
{
public:
    TEST_METHOD(ExchangeShortBitsRotatesTheLowWordRight)
    {
        Assert::AreEqual(0x1234u, ExchangeShortBits(0x1234, 0));
        Assert::AreEqual(0x4123u, ExchangeShortBits(0x1234, 4));
        Assert::AreEqual(0x3412u, ExchangeShortBits(0x1234, 8));
        Assert::AreEqual(0x2341u, ExchangeShortBits(0x1234, 12));
        Assert::AreEqual(0x4123u, ExchangeShortBits(0xABCD1234, 4));
        Assert::AreEqual(0x0002u, ExchangeShortBits(0x0001, 15));
    }

    TEST_METHOD(ExchangeLongBitsRotatesTheDwordRight)
    {
        Assert::AreEqual(0x12345678u, ExchangeLongBits(0x12345678, 0));
        Assert::AreEqual(0x81234567u, ExchangeLongBits(0x12345678, 4));
        Assert::AreEqual(0x56781234u, ExchangeLongBits(0x12345678, 16));
        Assert::AreEqual(0x23456781u, ExchangeLongBits(0x12345678, 28));
        Assert::AreEqual(0x00000002u, ExchangeLongBits(0x00000001, 31));
    }

    TEST_METHOD(MouseEventCodesAreSignedPairs)
    {
        Assert::AreEqual(-_MOUSE_CLICK, _MOUSE_RIGHTCLICK);
        Assert::AreEqual(-_MOUSE_DOWN, _MOUSE_RIGHTDOWN);
        Assert::AreEqual(-_MOUSE_HOLD, _MOUSE_RIGHTHOLD);
    }
};

static const char* FixturePath(char* buf, size_t cb, const char* name)
{
    const char* file = __FILE__;
    const char* slash = strrchr(file, '\\');
    const char* slash2 = strrchr(file, '/');
    if (slash2 > slash) slash = slash2;
    size_t n = slash ? (size_t)(slash - file + 1) : 0;
    if (n + strlen("fixtures\\") + strlen(name) + 1 > cb) { buf[0] = 0; return buf; }
    memcpy(buf, file, n);
    buf[n] = 0;
    strcat(buf, "fixtures\\");
    strcat(buf, name);
    return buf;
}

TEST_CLASS(ClientBaseFuncMethods)
{
public:
    TEST_METHOD(Double2IntRoundsHalfUp)
    {
        Assert::AreEqual(1, Double2Int(0.5));
        Assert::AreEqual(1, Double2Int(1.25));
        Assert::AreEqual(2, Double2Int(1.5));
        Assert::AreEqual(0, Double2Int(0.25));
    }

    TEST_METHOD(ReplaceStringSwapsEveryMatchWithinTheLimit)
    {
        char s[] = "a[b]c[d]";
        ReplaceString(s, '[', '?');
        Assert::AreEqual("a?b]c?d]", s);
        ReplaceString(NULL, 'x', 'y');
        char big[1030];
        memset(big, 'x', sizeof(big) - 1); big[sizeof(big) - 1] = 0;
        ReplaceString(big, 'x', 'y');
        Assert::AreEqual('x', big[0]);
    }

    TEST_METHOD(RandGetOfZeroIsZero)
    {
        Assert::AreEqual(0, RandGet(0));
        int r = RandGet(5);
        Assert::IsTrue(r >= 0 && r < 5);
    }

    TEST_METHOD(GetDateIsADayOfMonth)
    {
        DWORD d = GetDate();
        Assert::IsTrue(d >= 1 && d <= 31);
    }

    TEST_METHOD(MouseSetCheckProcessRoundTrip)
    {
        int x = 0, y = 0;
        MouseSet(12, 34, _MOUSE_CLICK);
        Assert::AreEqual((int)_MOUSE_CLICK, MouseCheck(x, y));
        Assert::AreEqual(12, x); Assert::AreEqual(34, y);
        MouseProcess();
        Assert::AreEqual((int)_MOUSE_NONE, MouseCheck(x, y));
    }

    TEST_METHOD(IniStrGetAndIniDataGetReadTheFixture)
    {
        char path[512];
        FixturePath(path, sizeof(path), "basefunc.ini");
        char value[256] = "";
        Assert::IsTrue(IniStrGet(path, "Section", "Key", value) != 0);
        Assert::AreEqual("Value", value);
        int n = 0;
        Assert::IsTrue(IniDataGet(path, "Section", "Number", n) != 0);
        Assert::AreEqual(42, n);
        Assert::IsTrue(IniDataGet(path, "Other", "Number", n) != 0);
        Assert::AreEqual(7, n);
        Assert::IsTrue(IniStrGet(path, "Other", "Name", value) != 0);
        Assert::AreEqual("Shinkou", value);
        Assert::IsTrue(IniStrGet(path, "Other", "Key", value) == 0);
        Assert::IsTrue(IniStrGet(path, "Missing", "Key", value) == 0);
        Assert::IsTrue(IniStrGet(NULL, "Section", "Key", value) == 0);
        Assert::IsTrue(IniDataGet(path, "Section", NULL, n) == 0);
        Assert::IsTrue(IniStrGet("no-such-file.ini", "Section", "Key", value) == 0);
    }
    TEST_METHOD(RepairStringCutsABrokenLeadByte)
    {
        char s[8] = { 'a', 'b', (char)0xB0, 0, 0, 0, 0, 0 };
        RepairString(s);
        Assert::AreEqual('a', s[0]);
        Assert::AreEqual('b', s[1]);
        Assert::AreEqual((char)0, s[2]);
        char t[8] = { 'x', (char)0x80, 'y', 0, 0, 0, 0, 0 };
        RepairString(t);
        Assert::AreEqual('x', t[0]);
        Assert::AreEqual((char)0, t[1]);
        char u[8] = { (char)0xB0, (char)0xA1, 'z', 0, 0, 0, 0, 0 };
        RepairString(u);
        Assert::AreEqual((char)0xB0, u[0]);
        Assert::AreEqual((char)0xA1, u[1]);
        Assert::AreEqual('z', u[2]);
        RepairString(NULL);
    }
};
