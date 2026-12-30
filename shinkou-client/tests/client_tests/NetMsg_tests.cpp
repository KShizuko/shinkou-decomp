#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "NetMsg.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
    typedef CEncryptClient<0x20, 0xFD, 0x07, 0x1F, 0x7A, 0xCF, 0xE5, 0x3F> Cipher;

    struct CipherProbe : Cipher
    {
        const unsigned char* T1() const { return m_cGlobalEncrypt.m_bufEncrypt1; }
        const unsigned char* T2() const { return m_cGlobalEncrypt.m_bufEncrypt2; }
        int Pos1() const { return m_nPos1; }
        int Pos2() const { return m_nPos2; }
    };

    void BuildTables(unsigned char* t1, unsigned char* t2)
    {
        unsigned n = 0x1F;
        for (int i = 0; i < 256; i++) { t1[i] = (unsigned char) n; n = ((((n << 5) % 256) + 0xFD) * n + 7) % 256; }
        unsigned char m = 0x3F;
        for (int i = 0; i < 256; i++) { t2[i] = m; m = (unsigned char) ((unsigned char) ((unsigned char) (0x7A * m) - 0x31) * m - 0x1B); }
    }
}

TEST_CLASS(ClientNetworkHeaders)
{
public:

    TEST_METHOD(CipherTablesAreBuiltRight)
    {
        CipherProbe c;
        unsigned char t1[256], t2[256];
        BuildTables(t1, t2);
        Assert::AreEqual<int>(0x1F, c.T1()[0]);
        Assert::AreEqual<int>(0x3F, c.T2()[0]);
        for (int i = 0; i < 256; i++)
        {
            Assert::AreEqual<int>(t1[i], c.T1()[i]);
            Assert::AreEqual<int>(t2[i], c.T2()[i]);
        }
        Assert::AreEqual(0, c.Pos1()); Assert::AreEqual(0, c.Pos2());
    }

    TEST_METHOD(EncryptXorsTheTwoTablesOnly)
    {
        CipherProbe c;
        unsigned char b[3] = { 0, 0x5A, 0xFF };
        const unsigned char* t1 = c.T1(); const unsigned char* t2 = c.T2();
        c.Encrypt(b, 3);
        for (int i = 0; i < 3; i++)
        {
            unsigned char expect = (unsigned char) ((i == 0 ? 0 : i == 1 ? 0x5A : 0xFF) ^ t1[i] ^ t2[0]);
            Assert::AreEqual<int>(expect, b[i]);
        }
        Assert::AreEqual<int>(0x20, b[0]);
        Assert::AreEqual(3, c.Pos1()); Assert::AreEqual(0, c.Pos2());
        CipherProbe r;
        r.Encrypt(b, 3);
        Assert::AreEqual<int>(0, b[0]); Assert::AreEqual<int>(0x5A, b[1]); Assert::AreEqual<int>(0xFF, b[2]);

        CipherProbe d;
        unsigned char big[256] = { 0 };
        d.Encrypt(big, 256, false);
        Assert::AreEqual(0, d.Pos1()); Assert::AreEqual(0, d.Pos2());
        d.Encrypt(big, 256);
        Assert::AreEqual(0, d.Pos1()); Assert::AreEqual(1, d.Pos2());
        d.Encrypt(big, 1);
        Assert::AreEqual(1, d.Pos1()); Assert::AreEqual(1, d.Pos2());
    }

    TEST_METHOD(ChangeCodeRekeysBothTables)
    {
        unsigned char t1[256], t2[256];
        BuildTables(t1, t2);
        CipherProbe c;
        c.Encrypt(t1, 0);
        const DWORD key = 0x12345678;
        c.ChangeCode(key);
        const DWORD key2 = key * key;
        for (int i = 0; i < 256; i += 4)
        {
            Assert::AreEqual<DWORD>(*(const DWORD*) &t1[i] ^ key, *(const DWORD*) (c.T1() + i));
            Assert::AreEqual<DWORD>(*(const DWORD*) &t2[i] ^ key2, *(const DWORD*) (c.T2() + i));
        }
        Assert::AreEqual(0, c.Pos1()); Assert::AreEqual(0, c.Pos2());
        c.ChangeCode(key);
        Assert::AreEqual(0, memcmp(t1, c.T1(), 256)); Assert::AreEqual(0, memcmp(t2, c.T2(), 256));
    }
};
