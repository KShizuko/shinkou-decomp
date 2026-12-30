#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "c3_font.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
    struct DllDevice
    {
        LPDIRECT3D9 d3d;
        LPDIRECT3DDEVICE9 dev;
        LPDIRECT3DDEVICE9* slot;
        DllDevice() : d3d(0), dev(0), slot(0)
        {
            HMODULE h = GetModuleHandleA("C3_CORE_DLL.dll");
            slot = h ? (LPDIRECT3DDEVICE9*) GetProcAddress(h, "?g_D3DDevice@@3PAUIDirect3DDevice8@@A") : 0;
            d3d = Direct3DCreate9(D3D_SDK_VERSION);
            if (!d3d || !slot) return;
            D3DPRESENT_PARAMETERS pp;
            ZeroMemory(&pp, sizeof(pp));
            pp.Windowed = TRUE;
            pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
            pp.hDeviceWindow = GetDesktopWindow();
            if (FAILED(d3d->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_NULLREF, GetDesktopWindow(),
                                         D3DCREATE_SOFTWARE_VERTEXPROCESSING, &pp, &dev)))
                dev = 0;
            if (dev) *slot = dev;
        }
        ~DllDevice()
        {
            if (slot) *slot = 0;
            if (dev) dev->Release();
            if (d3d) d3d->Release();
        }
    };
}

TEST_CLASS(C3FontHeader)
{
public:
    TEST_METHOD(GlyphTableIndexIsLeadByteTimes256PlusTrail)
    {
        C3Font* f = 0;
        const char* gbk = "\xB0\xA1";
        size_t off = (size_t) &f->lpChar[(BYTE) gbk[0]][(BYTE) gbk[1]];
        Assert::AreEqual<size_t>(0x11C + 4 * (0xB0 * 256 + 0xA1), off);
    }
};

TEST_CLASS(C3FontFunctions)
{
public:
    TEST_METHOD(CharClearAndFontClear)
    {
        C3Char c; memset(&c, 0xCD, sizeof(c));
        Char_Clear(&c);
        Assert::AreEqual('\0', c.Char[0]); Assert::AreEqual('\0', c.Char[1]); Assert::IsNull(c.lpTex);
        Assert::AreEqual<DWORD>(0xCDCDCDCD, c.dwTime);

        C3Font* f = new C3Font;
        memset(f, 0xCD, sizeof(C3Font));
        f->nSize = 20;
        Font_Clear(f);
        Assert::IsNull(f->lpBuffer); Assert::IsNull(f->hDC);
        Assert::AreEqual(32, f->nSize);
        Assert::AreEqual(32, f->nRealSize);
        Assert::AreEqual<DWORD>(0, f->dwChars);
        Assert::IsNull(f->lpChar[0][0]); Assert::IsNull(f->lpChar[255][255]);
        delete f;
    }

    TEST_METHOD(CreateBuildsTheGdiSurfaceAndSizes)
    {
        C3Font* f = 0;
        Assert::IsTrue(Font_Create(&f, "Arial", 18));
        Assert::IsNotNull(f);
        Assert::AreEqual(32, f->nSize);
        Assert::AreEqual(18, f->nRealSize);
        Assert::AreEqual("Arial", f->szName);
        Assert::IsNotNull(f->hDC); Assert::IsNotNull(f->font); Assert::IsNotNull(f->bitmap); Assert::IsNotNull(f->lpBuffer);
        Assert::AreEqual<DWORD>(0, f->dwChars);
        Font_Release(&f);
        Assert::IsNull(f);
        Font_Release(&f);
    }

    TEST_METHOD(DrawCachesOneGlyphTexturePerCharacter)
    {
        DllDevice dd;
        if (!dd.dev) { Logger::WriteMessage("no NULLREF device; skipped"); return; }
        C3Font* f = 0;
        Assert::IsTrue(Font_Create(&f, "Arial", 16));
        Assert::IsTrue(Begin3D());
        Assert::IsTrue(Font_Draw(f, 10.0f, 20.0f, 0xFFFFFFFF, (char*) "A"));
        C3Char* a = f->lpChar['A'][0];
        Assert::IsNotNull(a);
        Assert::IsNotNull(a->lpTex);
        D3DSURFACE_DESC desc;
        a->lpTex->GetLevelDesc(0, &desc);
        Assert::AreEqual<int>(D3DFMT_A4R4G4B4, desc.Format);
        Assert::AreEqual<unsigned>(16, desc.Width);
        Assert::AreEqual<DWORD>(1, f->dwChars);
        Assert::IsTrue(Font_Draw(f, 0.0f, 0.0f, 0xFF00FF00, (char*) "A"));
        Assert::IsTrue(a == f->lpChar['A'][0]);
        Assert::AreEqual<DWORD>(2, f->dwChars);
        Assert::IsTrue(Font_Draw(f, 0.0f, 0.0f, 0xFFFFFFFF, (char*) "\xB0\xA1"));
        Assert::IsNotNull(f->lpChar[0xB0][0xA1]);
        End3D();
        Font_Release(&f);
    }
};
