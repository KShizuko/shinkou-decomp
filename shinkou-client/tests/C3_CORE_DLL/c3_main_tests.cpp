#include "CppUnitTest.h"
#include <type_traits>
#include "c3_main.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(C3MainHeader)
{
public:
    TEST_METHOD(VersionString)
    {
        Assert::AreEqual<size_t>(64, sizeof(C3_VERSION));
        Assert::AreEqual("MAXFILE C3 00001", C3_VERSION);
        Assert::AreEqual<size_t>(16, strlen(C3_VERSION));
        for (int i = 17; i < 64; i++)
            Assert::AreEqual('\0', C3_VERSION[i]);
    }

    TEST_METHOD(ExportMacrosAreImportsHere)
    {
#ifdef C3_CORE_DLL_EXPORTS
        Assert::Fail(L"tests must not define C3_CORE_DLL_EXPORTS");
#endif
        Assert::AreEqual("__declspec ( dllimport )", _CRT_STRINGIZE(C3_CORE_DLL_API));
        Assert::AreEqual("__declspec ( dllimport )", _CRT_STRINGIZE(C3_CORE_DLL_D3DDATA));
    }
};
