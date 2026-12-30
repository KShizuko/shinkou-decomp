#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "ND_Bitmap.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(ClientBitmapHeaders)
{
public:
    TEST_METHOD(D3DDeviceImportIsTheD3D8DecoratedExport)
    {
        HMODULE h = GetModuleHandleA("C3_CORE_DLL.dll");
        Assert::IsTrue(h != NULL);
        void* slot = (void*) GetProcAddress(h, "?g_D3DDevice@@3PAUIDirect3DDevice8@@A");
        Assert::IsTrue(slot != NULL);
        Assert::IsTrue(slot == (void*) &g_D3DDevice);
    }
};
