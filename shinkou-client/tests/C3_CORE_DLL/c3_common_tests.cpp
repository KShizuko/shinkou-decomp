#include "CppUnitTest.h"
#include <cstddef>
#include <string>
#include "c3_common.h"
#include "c3_main.h"
#include "c3_datafile.h"
#include "MyDataFile.h"
#include "shinkou_fixtures.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(ChunkHeader) == 8, "");
static_assert(offsetof(ChunkHeader, byChunkID) == 0 && offsetof(ChunkHeader, dwChunkSize) == 4, "");

namespace
{
    struct FakeCom
    {
        int releases;
        FakeCom() : releases(0) {}
        void Release() { releases++; }
    };

    int g_dtors = 0;
    struct Counted
    {
        ~Counted() { g_dtors++; }
    };

    const float EPS = 1e-5f;
    void Near(float e, float a, const wchar_t* w) { Assert::IsTrue(fabsf(e - a) <= EPS, w); }

    void BuildFixtures(const std::string& dir)
    {
        CreateDirectoryA(dir.c_str(), 0);
        const char* a = "alpha-content";
        C3DataFileIndex idx[1];
        idx[0].uid = real_name("common/a.txt"); idx[0].size = (DWORD) strlen(a); idx[0].space = 0;
        C3DataFileHeader hdr; hdr.id = 0; hdr.number = 1; hdr.offset = sizeof(hdr);
        idx[0].offset = sizeof(hdr) + sizeof(idx);
        std::string blob((const char*) &hdr, sizeof(hdr));
        blob.append((const char*) idx, sizeof(idx)).append(a);
        ShinkouFixtures::WriteBlob(dir + "\\common.wdf", blob.data(), (DWORD) blob.size());
        CreateDirectoryA((dir + "\\common").c_str(), 0);
        std::string c3("MAXFILE C3 00001");
        ChunkHeader ch = { { 'T', 'E', 'S', 'T' }, 4 };
        c3.append((const char*) &ch, sizeof(ch)).append("abcd");
        ShinkouFixtures::WriteBlob(dir + "\\common\\chunk.c3", c3.data(), (DWORD) c3.size());
        ShinkouFixtures::WriteBlob(dir + "\\unregistered.c3", c3.data(), (DWORD) c3.size());
    }
}

TEST_CLASS(C3CommonMacros)
{
public:
    TEST_METHOD(SafeReleaseReleasesOnceAndNulls)
    {
        FakeCom com;
        FakeCom* p = &com;
        SafeRelease(p);
        Assert::IsNull(p);
        Assert::AreEqual(1, com.releases);
        SafeRelease(p);
        Assert::AreEqual(1, com.releases);
    }

    TEST_METHOD(SafeDeleteAndSafeDeleteEx)
    {
        g_dtors = 0;
        Counted* one = new Counted;
        SafeDelete(one);
        Assert::IsNull(one);
        Assert::AreEqual(1, g_dtors);
        Counted* many = new Counted[3];
        SafeDeleteEx(many);
        Assert::IsNull(many);
        Assert::AreEqual(4, g_dtors);
        SafeDelete(one);
        SafeDeleteEx(many);
        Assert::AreEqual(4, g_dtors);
    }

    TEST_METHOD(AssertMacroIsAnExpressionStatement)
    {
        int n = 1;
#ifndef _DEBUG
        Assert(n == 0);
#endif
        Assert(n == 1);
        if (n) Assert(n == 1); else Assert(n == 0);
        Assert::AreEqual(1, n);
    }

    TEST_METHOD(ChunkHeaderIdIsRawBytes)
    {
        ChunkHeader h = { { 'P', 'H', 'Y', ' ' }, 0x1234 };
        Assert::AreEqual<unsigned long>(0x1234, h.dwChunkSize);
        Assert::AreEqual(0, memcmp(h.byChunkID, "PHY ", 4));
        Assert::AreEqual<unsigned long>(0x20594850, *(DWORD*) h.byChunkID);
    }
};

TEST_CLASS(C3CommonFunctions)
{
public:
    TEST_METHOD(RandomFloatCmpCutString)
    {
        for (int i = 0; i < 200; i++)
        {
            int r = Random(3, 7);
            Assert::IsTrue(r >= 3 && r <= 7);
        }
        Assert::AreEqual(5, Random(5, 5));
        Assert::AreEqual(0, FloatCmp(1.0f, 1.00001f));
        Assert::AreEqual(1, FloatCmp(2.0f, 1.0f));
        Assert::AreEqual(-1, FloatCmp(1.0f, 2.0f));
        Assert::AreEqual(0, FloatCmp(1.0f, 1.4f, 0.5f));
        char s[32];
        strcpy(s, "a\\bb\\ccc"); CutString(s, 1); Assert::AreEqual("bb\\ccc", s);
        strcpy(s, "a\\bb\\ccc"); CutString(s, 2); Assert::AreEqual("ccc", s);
        strcpy(s, "a\\bb\\ccc"); CutString(s, 0); Assert::AreEqual("a\\bb\\ccc", s);
        strcpy(s, "a\\bb\\ccc"); CutString(s, 5); Assert::AreEqual("a\\bb\\ccc", s);
    }

    TEST_METHOD(MatrixHelpersPostMultiply)
    {
        D3DXMATRIX m, t;
        D3DXMatrixIdentity(&m);
        Common_Translate(&m, 1.0f, 2.0f, 3.0f);
        Common_Scale(&m, 2.0f, 2.0f, 2.0f);
        Near(2.0f, m._41, L"_41"); Near(4.0f, m._42, L"_42"); Near(6.0f, m._43, L"_43"); Near(2.0f, m._11, L"_11");
        D3DXMatrixIdentity(&m);
        Common_Rotate(&m, 0.0f, 0.0f, D3DXToRadian(90.0f));
        D3DXVECTOR3 v;
        D3DXVec3TransformCoord(&v, &D3DXVECTOR3(1, 0, 0), &m);
        Near(0.0f, v.x, L"rot x"); Near(1.0f, v.y, L"rot y");
        D3DXMatrixIdentity(&m);
        D3DXVECTOR4 light(0.0f, 10.0f, 0.0f, 1.0f);
        Common_Shadow(&m, &light, &D3DXVECTOR3(0, 0, 0), &D3DXVECTOR3(0, 1, 0));
        D3DXVec3TransformCoord(&v, &D3DXVECTOR3(1, 5, 1), &m);
        Near(2.0f, v.x, L"shadow x"); Near(0.0f, v.y, L"shadow y"); Near(2.0f, v.z, L"shadow z");
        (void) t;
    }

    TEST_METHOD(IntersectPlaneHitsTheGround)
    {
        D3DXVECTOR3 org(2, 10, 3), dir(0, -1, 0), nor(0, 1, 0), pt(0, 0, 0), res(9, 9, 9);
        IntersectPlane(&org, &dir, &nor, &pt, &res);
        Near(9.0f, res.x, L"x"); Near(9.0f, res.y, L"y"); Near(9.0f, res.z, L"z");
    }

    TEST_METHOD(ResourceFilesAndTheLooseFileRegistry)
    {
        std::string dir = ShinkouFixtures::Dir();
        BuildFixtures(dir);
        ShinkouFixtures::CwdGuard cwd(dir);
        Assert::IsTrue(MyDataFileOpen("common.wdf"));

        FILE* f = Common_OpenRes("unregistered.c3");
        Assert::IsNotNull(f);
        Assert::IsNull(Common_OpenRes("no-such-file.c3"));
        f = Common_OpenRes("common/chunk.c3");
        Assert::IsNotNull(f);
        Assert::IsFalse(Common_IsEofRes());
        ChunkHeader ch;
        Common_GetChunk(f, &ch);
        Assert::AreEqual(0, memcmp(ch.byChunkID, "TEST", 4));
        Assert::AreEqual<DWORD>(4, ch.dwChunkSize);
        Common_SeekRes(f, 4);
        Assert::IsTrue(Common_IsEofRes());
        Common_ClearRes(f);

        int size = 0;
        HANDLE h = Common_OpenResPack("common/a.txt", size);
        Assert::IsTrue(h != NULL && h != INVALID_HANDLE_VALUE);
        Assert::AreEqual(13, size);
        Assert::IsNull(Common_OpenResPack("common/missing.txt", size));
    }
};
