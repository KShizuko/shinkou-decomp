#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include <string>
#include "c3_datafile.h"
#include "MyDataFile.h"
#include "c3_common.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

C3_CORE_DLL_API DWORD stringtoid ( const char* str );

static_assert(sizeof(C3DataFileIndex) == 0x10, "");
static_assert(offsetof(C3DataFileIndex, uid) == 0 && offsetof(C3DataFileIndex, offset) == 4 && offsetof(C3DataFileIndex, size) == 8, "");
static_assert(sizeof(C3DataFileHeader) == 0xC, "");
static_assert(offsetof(C3DataFileHeader, number) == 4 && offsetof(C3DataFileHeader, offset) == 8, "");

namespace
{
    std::string FixtureDir()
    {
        std::string f = __FILE__;
        return f.substr(0, f.find_last_of("\\/")) + "\\fixtures";
    }

    void WriteBlob(const std::string& path, const void* data, DWORD size)
    {
        HANDLE h = CreateFileA(path.c_str(), GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
        Assert::IsTrue(h != INVALID_HANDLE_VALUE, L"fixture write");
        DWORD w = 0;
        WriteFile(h, data, size, &w, 0);
        CloseHandle(h);
    }

    void BuildLooseFiles(const std::string& dir)
    {
        CreateDirectoryA(dir.c_str(), 0);
        CreateDirectoryA((dir + "\\shinkou").c_str(), 0);
        WriteBlob(dir + "\\shinkou\\loose.txt", "x", 1);
    }

    void BuildPack(const std::string& dir)
    {
        CreateDirectoryA(dir.c_str(), 0);
        const char* a = "alpha-content";
        const char* b = "bravo-content-longer";
        C3DataFileIndex idx[2];
        idx[0].uid = real_name("shinkou/a.txt"); idx[0].size = (DWORD) strlen(a); idx[0].space = 0;
        idx[1].uid = real_name("shinkou/b.txt"); idx[1].size = (DWORD) strlen(b); idx[1].space = 0;
        if (idx[0].uid > idx[1].uid) { C3DataFileIndex t = idx[0]; idx[0] = idx[1]; idx[1] = t; const char* s = a; a = b; b = s; }
        C3DataFileHeader hdr; hdr.id = 0; hdr.number = 2; hdr.offset = sizeof(hdr);
        DWORD dataStart = sizeof(hdr) + sizeof(idx);
        idx[0].offset = dataStart; idx[1].offset = dataStart + idx[0].size;
        std::string blob((const char*) &hdr, sizeof(hdr));
        blob.append((const char*) idx, sizeof(idx));
        blob.append(a).append(b);
        WriteBlob(dir + "\\shinkou.wdf", blob.data(), (DWORD) blob.size());
        BuildLooseFiles(dir);
    }

    struct CwdGuard
    {
        char old[MAX_PATH];
        CwdGuard(const std::string& dir) { GetCurrentDirectoryA(MAX_PATH, old); SetCurrentDirectoryA(dir.c_str()); }
        ~CwdGuard() { SetCurrentDirectoryA(old); }
    };
}

TEST_CLASS(C3DataFileHeader_)
{
public:
    TEST_METHOD(ConstructorSetsTheDefaults)
    {
        C3DataFile f;
        Assert::IsTrue(f.m_File == INVALID_HANDLE_VALUE);
        Assert::IsNull(f.m_Index);
        Assert::AreEqual<DWORD>(0, f.m_Id);
    }
};

TEST_CLASS(C3DataFileFunctions)
{
public:
    TEST_METHOD(StringHashIsCaseSensitive)
    {
        DWORD abc = stringtoid("abc");
        Assert::AreEqual(abc, stringtoid("abc"));
        Assert::AreNotEqual(abc, stringtoid("ABC"));
        Assert::AreNotEqual(abc, stringtoid("abd"));
    }

    TEST_METHOD(PackAndRealNames)
    {
        Assert::AreEqual(stringtoid("data.wdf"), pack_name("Data/Some/File.C3"));
        Assert::AreEqual<DWORD>(0, pack_name(""));
        Assert::AreEqual(stringtoid("data/some/file.c3"), real_name("Data\\Some\\File.C3"));
        Assert::AreEqual(real_name("a/b"), real_name("A\\B"));
    }

    TEST_METHOD(SearchHalvesTheSortedIds)
    {
        C3DataFileIndex idx[3] = { { 10, 100, 1, 0 }, { 20, 200, 2, 0 }, { 30, 300, 3, 0 } };
        C3DataFile df;
        df.m_Index = idx; df.m_Number = 3; df.m_Id = 7; df.m_File = INVALID_HANDLE_VALUE;
        Assert::IsTrue(DataFile_SearchFile(&df, 20) == &idx[1]);
        Assert::IsTrue(DataFile_SearchFile(&df, 30) == &idx[2]);
        Assert::IsNull(DataFile_SearchFile(&df, 25));
        Assert::IsTrue(DataFile_IsOpen(&df, 7));
        Assert::IsFalse(DataFile_IsOpen(&df, 8));
        Assert::IsFalse(DataFile_IsValid(&df));
        Assert::IsTrue(DataFile_GetFileHandle(&df) == INVALID_HANDLE_VALUE);
        df.m_Number = 0;
        Assert::IsNull(DataFile_SearchFile(&df, 10));
    }

    TEST_METHOD(CloseReleasesIndexAndResets)
    {
        C3DataFile df;
        df.m_Index = 0;
        df.m_Number = 1; df.m_Id = 5; df.m_File = INVALID_HANDLE_VALUE;
        DataFile_Close(&df);
        Assert::IsNull(df.m_Index);
        Assert::AreEqual<DWORD>(0, df.m_Id);
        Assert::AreEqual(0, df.m_Number);
        Assert::IsTrue(df.m_File == INVALID_HANDLE_VALUE);
    }

    TEST_METHOD(PackOpenAndLoad)
    {
        std::string dir = FixtureDir();
        BuildPack(dir);
        CwdGuard cwd(dir);
        Assert::IsTrue(MyDataFileOpen("shinkou.wdf"));
        DWORD size = 0;
        void* p = MyDataFileLoad("shinkou/a.txt", size);
        Assert::IsNotNull(p);
        Assert::AreEqual<DWORD>(13, size);
        Assert::AreEqual(0, memcmp(p, "alpha-content", 13));
        void* q = DataFile_Load("SHINKOU/B.TXT", size);
        Assert::IsNotNull(q);
        Assert::AreEqual<DWORD>(20, size);
        Assert::AreEqual(0, memcmp(q, "bravo-content-longer", 20));
        Assert::IsNull(MyDataFileLoad("shinkou/missing.txt", size));
        Assert::IsNull(MyDataFileLoad("other/a.txt", size));
    }

    TEST_METHOD(MissingPackFailsAndFillsNoSlot)
    {
        std::string dir = FixtureDir();
        CreateDirectoryA(dir.c_str(), 0);
        DeleteFileA((dir + "\\missing.wdf").c_str());
        CwdGuard cwd(dir);
        Assert::IsFalse(MyDataFileOpen("missing.wdf"));
        DWORD size = 0;
        Assert::IsNull(MyDataFileLoad("missing/loose.txt", size));
    }

    TEST_METHOD(DnpPackOpensThroughTheExport)
    {
        std::string dir = FixtureDir();
        CreateDirectoryA(dir.c_str(), 0);
        std::string pack(32, '\0');
        memcpy(&pack[0], "DawnPack.TqDigital", 18);
        DWORD hdr[2] = { 1000, 0 };
        pack.append((const char*) hdr, sizeof(hdr));
        WriteBlob(dir + "\\dfempty.dnp", pack.data(), (DWORD) pack.size());
        CwdGuard cwd(dir);
        Assert::IsFalse(MyDnpFileOpen(NULL), L"null");
        Assert::IsFalse(MyDnpFileOpen("dfempty.wdf"), L"wdf");
        Assert::IsTrue(MyDnpFileOpen("dfempty.dnp"), L"open");
        Assert::IsFalse(MyDnpFileOpen("dfempty.dnp"), L"again");
    }
};
