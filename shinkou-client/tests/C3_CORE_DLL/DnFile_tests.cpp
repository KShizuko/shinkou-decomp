#include "CppUnitTest.h"
#include <cstring>
#include <string>
#include <vector>
#include "DnFile.h"
#include "c3_datafile.h"
#include "shinkou_fixtures.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

C3_CORE_DLL_API DWORD stringtoid ( const char* str );

namespace
{
    void Put32(std::vector<unsigned char>& v, unsigned long x) { for (int i = 0; i < 4; i++) v.push_back((unsigned char)(x >> (8 * i))); }

    std::vector<unsigned char> MakePack(unsigned long version, const char* sig, const char* entryName, const char* data)
    {
        std::vector<unsigned char> v(32, 0);
        memcpy(&v[0], sig, strlen(sig));
        Put32(v, version);
        Put32(v, 1);
        unsigned long size = (unsigned long)strlen(data);
        unsigned long offset = 32 + 4 + 4 + 12;
        Put32(v, stringtoid(entryName));
        Put32(v, size);
        Put32(v, offset);
        v.insert(v.end(), data, data + size);
        return v;
    }
}

TEST_CLASS(DnFileTests)
{
public:
    TEST_METHOD(OpenFileAcceptsOnlyASignedVersion1000DnpName)
    {
        std::string dir = ShinkouFixtures::Dir();
        std::vector<unsigned char> bad = MakePack(999, "DawnPack.TqDigital", "dnbad\\a.txt", "x");
        ShinkouFixtures::WriteBlob(dir + "\\dnbad.dnp", &bad[0], (DWORD)bad.size());
        std::vector<unsigned char> sig = MakePack(1000, "DawnPack.Other", "dnsig\\a.txt", "x");
        ShinkouFixtures::WriteBlob(dir + "\\dnsig.dnp", &sig[0], (DWORD)sig.size());
        ShinkouFixtures::CwdGuard cwd(dir);

        Assert::IsFalse(g_objDnFile.OpenFile(NULL));
        Assert::IsFalse(g_objDnFile.OpenFile("dn.wdf"));
        Assert::IsFalse(g_objDnFile.OpenFile("np"));
        Assert::IsFalse(g_objDnFile.OpenFile("missing.dnp"));
        Assert::IsFalse(g_objDnFile.OpenFile("dnbad.dnp"));
        Assert::IsFalse(g_objDnFile.OpenFile("dnsig.dnp"));
    }

    TEST_METHOD(PackedFileIsServedFromMemoryByAnyCaseAndSlash)
    {
        std::string dir = ShinkouFixtures::Dir();
        std::vector<unsigned char> p = MakePack(1000, "DawnPack.TqDigital", "dnpack\\data\\hello.txt", "hello pack");
        ShinkouFixtures::WriteBlob(dir + "\\dnpack.dnp", &p[0], (DWORD)p.size());
        ShinkouFixtures::CwdGuard cwd(dir);

        Assert::IsTrue(g_objDnFile.OpenFile("DnPack.dnp"));
        Assert::IsFalse(g_objDnFile.OpenFile("dnpack.dnp"));

        g_objDnFile.BeforeUseDnFile();
        unsigned long size = 0;
        const char* data = (const char*)g_objDnFile.GetMPtr("DnPack/Data/HELLO.txt", size);
        Assert::IsNotNull(data);
        Assert::AreEqual<unsigned long>(10, size);
        Assert::AreEqual(0, memcmp(data, "hello pack", 10));

        size = 77;
        Assert::IsNull(g_objDnFile.GetMPtr("dnpack/data/other.txt", size));
        Assert::AreEqual<unsigned long>(77, size);
        Assert::IsNull(g_objDnFile.GetMPtr("nopack/hello.txt", size));
        Assert::IsNull(g_objDnFile.GetMPtr(NULL, size));
        g_objDnFile.AfterUseDnFile();
    }

    TEST_METHOD(DisperseFileBypassesThePackAndGetFPtrFallsBackToTheLooseFile)
    {
        std::string dir = ShinkouFixtures::Dir();
        std::vector<unsigned char> p = MakePack(1000, "DawnPack.TqDigital", "dnloose\\f.txt", "packed!");
        ShinkouFixtures::WriteBlob(dir + "\\dnloose.dnp", &p[0], (DWORD)p.size());
        CreateDirectoryA((dir + "\\dnloose").c_str(), NULL);
        ShinkouFixtures::WriteBlob(dir + "\\dnloose\\f.txt", "loose file", 10);
        ShinkouFixtures::CwdGuard cwd(dir);
        Assert::IsTrue(g_objDnFile.OpenFile("dnloose.dnp"));

        unsigned long size = 0;
        FILE* f = g_objDnFile.GetFPtr("dnloose/f.txt", size);
        Assert::IsNotNull(f);
        Assert::AreEqual<unsigned long>(7, size);
        char buf[16] = "";
        fread(buf, 1, size, f);
        Assert::AreEqual(0, memcmp(buf, "packed!", 7));

        g_objDnFile.AddDisperseFile("DnLoose/F.TXT");
        Assert::IsNull(g_objDnFile.GetMPtr("dnloose/f.txt", size));
        f = g_objDnFile.GetFPtr("dnloose/f.txt", size);
        Assert::IsNotNull(f);
        Assert::AreEqual<unsigned long>(10, size);
        fread(buf, 1, size, f);
        Assert::AreEqual(0, memcmp(buf, "loose file", 10));
        g_objDnFile.ClearPtr();
    }
};
