#include "CppUnitTest.h"
#include <cstring>
#include <string>
#include <vector>
#include "DataAniModule.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
    std::string Dir()
    {
        std::string f = __FILE__;
        return f.substr(0, f.find_last_of("\\/")) + "\\fixtures";
    }

    void WriteBlob(const std::string& path, const void* data, size_t size)
    {
        CreateDirectoryA(Dir().c_str(), NULL);
        HANDLE h = CreateFileA(path.c_str(), GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
        Assert::IsTrue(h != INVALID_HANDLE_VALUE, L"fixture write");
        DWORD w = 0;
        WriteFile(h, data, (DWORD) size, &w, 0);
        CloseHandle(h);
    }

    void Put(std::vector<unsigned char>& v, const void* p, size_t n) { v.insert(v.end(), (const unsigned char*) p, (const unsigned char*) p + n); }
    void Put16(std::vector<unsigned char>& v, unsigned short x) { Put(v, &x, 2); }
    void Put32(std::vector<unsigned char>& v, unsigned long x) { Put(v, &x, 4); }
    void PutStr(std::vector<unsigned char>& v, const char* s) { Put16(v, (unsigned short) (strlen(s) + 1)); Put(v, s, strlen(s) + 1); }

    std::vector<unsigned char> MakeDai(const char* upperFileName)
    {
        std::vector<unsigned char> v;
        char title[8] = "ND_DAI";
        Put(v, title, 8);
        Put32(v, 1000);
        Put16(v, 1); PutStr(v, "ani/");
        v.push_back(1); PutStr(v, ".bmp");
        Put16(v, 1); PutStr(v, "Wa");
        Put32(v, 1);
        unsigned char frames = 1;
        v.push_back((unsigned char) (frames ^ upperFileName[0]));
        Put16(v, 0); v.push_back('l'); v.push_back('k');
        Put16(v, 0); v.push_back(0); v.push_back(0); Put16(v, 65534); v.push_back('a'); v.push_back('b');
        return v;
    }
}

TEST_CLASS(DataModuleInterfaces)
{
public:
    TEST_METHOD(ResultCodes)
    {
        Assert::AreEqual(0, (int) IDai::SUCCESS);
        Assert::AreEqual(4, (int) IDai::CODE_UNKNOW_FEXT);
        Assert::AreEqual(5, (int) IDai::CODE_OPENFILE_FALSE);
        Assert::AreEqual(10, (int) IDai::CODE_UNKNOW_FILEHEAD);
        Assert::AreEqual(11, (int) IDai::CODE_UNKNOW_VERSION);
        Assert::AreEqual(17, (int) IDai::CODE_INFO_NOTFOUND);
    }

    TEST_METHOD(LoadRejectsWhatItCannotRead)
    {
        IDai* dai = IDai::CreateNew();
        Assert::IsNotNull(dai);
        Assert::AreEqual<unsigned long>(IDai::CODE_UNKNOW_FEXT, dai->Load((Dir() + "\\none.txt").c_str(), FALSE));
        Assert::AreEqual<unsigned long>(IDai::CODE_OPENFILE_FALSE, dai->Load((Dir() + "\\missing.ani").c_str(), FALSE));
        Assert::AreEqual<unsigned long>(IDai::CODE_OPENFILE_FALSE, dai->Load((Dir() + "\\missing.dai").c_str(), FALSE));
        delete dai;
    }

    TEST_METHOD(TextAniIsIndexedBySection)
    {
        const char* ani = "[Walk]\nFrameAmount=2\nFrame0=ani/a.bmp\nFrame1=ani/b.bmp\n[Stand]\nFrameAmount=1\nFrame0=ani/s.bmp\n";
        WriteBlob(Dir() + "\\dmtext.ani", ani, strlen(ani));
        IDai* dai = IDai::CreateNew();
        IFrameSet* frames = IFrameSet::CreateNew();
        std::string name = Dir() + "\\dmtext.ani";
        Assert::AreEqual<unsigned long>(IDai::SUCCESS, dai->Load(name.c_str(), FALSE));
        Assert::AreEqual<unsigned long>(IDai::SUCCESS, dai->Load(name.c_str(), FALSE));

        Assert::AreEqual<unsigned long>(IDai::SUCCESS, dai->Locate(name.c_str(), "Walk", frames));
        Assert::AreEqual<unsigned long>(2, frames->GetFrameAmount());
        Assert::AreEqual("ani/a.bmp", frames->GetFrameByIndex(0));
        Assert::AreEqual("ani/b.bmp", frames->GetFrameByIndex(1));

        Assert::AreEqual<unsigned long>(IDai::SUCCESS, dai->Locate(name.c_str(), "Stand", frames));
        Assert::AreEqual<unsigned long>(1, frames->GetFrameAmount());
        Assert::AreEqual("ani/s.bmp", frames->GetFrameByIndex(0));

        Assert::AreEqual<unsigned long>(IDai::CODE_INFO_NOTFOUND, dai->Locate(name.c_str(), "Run", frames));
        Assert::AreEqual<unsigned long>(IDai::CODE_INFO_NOTFOUND, dai->Locate((Dir() + "\\other.ani").c_str(), "Walk", frames));
        Assert::AreEqual<unsigned long>(IDai::CODE_INTERIOR_ERROR, dai->Locate(NULL, "Walk", frames));
        delete frames;
        delete dai;
    }

    TEST_METHOD(PackedDaiAndTheForcedExtension)
    {
        std::vector<unsigned char> d = MakeDai("DMBIN");
        WriteBlob(Dir() + "\\dmbin.dai", &d[0], d.size());
        IDai* dai = IDai::CreateNew();
        IFrameSet* frames = IFrameSet::CreateNew();
        Assert::AreEqual<unsigned long>(IDai::SUCCESS, dai->Load((Dir() + "\\dmbin.ani").c_str(), TRUE));
        Assert::AreEqual<unsigned long>(IDai::SUCCESS, dai->Locate((Dir() + "\\dmbin.dai").c_str(), "Walk", frames));
        Assert::AreEqual<unsigned long>(1, frames->GetFrameAmount());
        Assert::AreEqual("ani/ab.bmp", frames->GetFrameByIndex(0));
        Assert::AreEqual<unsigned long>(IDai::CODE_INFO_NOTFOUND, dai->Locate((Dir() + "\\dmbin.dai").c_str(), "walk", frames));
        delete frames;
        delete dai;
    }

    TEST_METHOD(FrameSetCollectsCopies)
    {
        IFrameSet* frames = IFrameSet::CreateNew();
        char name[] = "x.bmp";
        frames->InsertFrame(name);
        name[0] = 'y';
        frames->InsertFrame(NULL);
        Assert::AreEqual<unsigned long>(1, frames->GetFrameAmount());
        Assert::AreEqual("x.bmp", frames->GetFrameByIndex(0));
        frames->Clear();
        Assert::AreEqual<unsigned long>(0, frames->GetFrameAmount());
        delete frames;
    }
};
