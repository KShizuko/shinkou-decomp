#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include <string>
#include <vector>
#include "c3_sprite.h"
#include "c3_datafile.h"
#include "MyDataFile.h"
#include "shinkou_fixtures.h"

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
            InitializeCriticalSection(&g_CriticalSection);
        }
        ~DllDevice()
        {
            DeleteCriticalSection(&g_CriticalSection);
            if (slot) *slot = 0;
            if (dev) dev->Release();
            if (d3d) d3d->Release();
        }
    };

    void Put32(std::vector<BYTE>& v, DWORD d) { v.push_back((BYTE) d); v.push_back((BYTE) (d >> 8)); v.push_back((BYTE) (d >> 16)); v.push_back((BYTE) (d >> 24)); }
    void Put16(std::vector<BYTE>& v, WORD w) { v.push_back((BYTE) w); v.push_back((BYTE) (w >> 8)); }

    std::vector<BYTE> MakeBmp24(int w, int h, DWORD color)
    {
        std::vector<BYTE> v;
        const DWORD pitch = (w * 3 + 3) & ~3, size = 54 + pitch * h;
        v.push_back('B'); v.push_back('M'); Put32(v, size); Put32(v, 0); Put32(v, 54);
        Put32(v, 40); Put32(v, w); Put32(v, h); Put16(v, 1); Put16(v, 24); Put32(v, 0); Put32(v, pitch * h); Put32(v, 0); Put32(v, 0); Put32(v, 0); Put32(v, 0);
        for (int y = 0; y < h; y++)
        {
            for (int x = 0; x < w; x++) { v.push_back((BYTE) color); v.push_back((BYTE) (color >> 8)); v.push_back((BYTE) (color >> 16)); }
            for (DWORD p = w * 3; p < pitch; p++) v.push_back(0);
        }
        return v;
    }

    void BuildFixtures(const std::string& dir)
    {
        CreateDirectoryA(dir.c_str(), 0);
        C3DataFileHeader hdr; hdr.id = 0; hdr.number = 0; hdr.offset = sizeof(hdr);
        ShinkouFixtures::WriteBlob(dir + "\\sprite.wdf", &hdr, sizeof(hdr));
        CreateDirectoryA((dir + "\\sprite").c_str(), 0);
        std::vector<BYTE> tex = MakeBmp24(8, 4, 0x0000FF);
        ShinkouFixtures::WriteBlob(dir + "\\sprite\\sprite.bmp", &tex[0], (DWORD) tex.size());
    }
}

TEST_CLASS(C3SpriteHeader)
{
public:
    TEST_METHOD(ClearImageMatchesSpriteClear)
    {
        C3Sprite s;
        memset(&s, 0xCD, sizeof(s));
        Sprite_Clear(&s);
        const DWORD* w = reinterpret_cast<const DWORD*>(&s);
        for (int v = 0; v < 4; v++)
        {
            Assert::AreEqual<DWORD>(0x3F800000, w[v * 7 + 3]);
            Assert::AreEqual<DWORD>(0xFFFFFFFF, w[v * 7 + 4]);
        }
        Assert::AreEqual<DWORD>(0x3F800000, w[0x34 / 4]);
        Assert::AreEqual<DWORD>(0x3F800000, w[0x4C / 4]);
        Assert::AreEqual<DWORD>(0x3F800000, w[0x68 / 4]);
        Assert::AreEqual<DWORD>(0x3F800000, w[0x6C / 4]);
        Assert::AreEqual<DWORD>(0, w[0x14 / 4]);
        Assert::AreEqual<DWORD>(0, w[0x70 / 4]);
    }

    TEST_METHOD(SetColorPacksArgb)
    {
        Assert::AreEqual<DWORD>(0x80FF0102, D3DCOLOR_ARGB(0x80, 0xFF, 0x01, 0x02));
    }
};

TEST_CLASS(C3SpriteFunctions)
{
public:
    TEST_METHOD(ColorAndMirror)
    {
        C3Sprite s;
        Sprite_Clear(&s);
        Sprite_SetColor(&s, 0x80, 0x10, 0x20, 0x30);
        for (int v = 0; v < 4; v++) Assert::AreEqual<DWORD>(0x80102030, s.vertex[v].color);
        Sprite_Mirror(&s);
        Assert::AreEqual(1.0f, s.vertex[0].u); Assert::AreEqual(1.0f, s.vertex[1].u);
        Assert::AreEqual(0.0f, s.vertex[2].u); Assert::AreEqual(0.0f, s.vertex[3].u);
        Assert::AreEqual(0.0f, s.vertex[0].v); Assert::AreEqual(1.0f, s.vertex[1].v);
    }

    TEST_METHOD(LoadSetCoorDrawLockUnload)
    {
        DllDevice dd;
        if (!dd.dev) { Logger::WriteMessage("no NULLREF device; skipped"); return; }
        std::string dir = ShinkouFixtures::Dir();
        BuildFixtures(dir);
        ShinkouFixtures::CwdGuard cwd(dir);
        Assert::IsTrue(MyDataFileOpen("sprite.wdf"));

        C3Sprite* s = 0;
        Assert::IsTrue(Sprite_Load(&s, (char*) "sprite/sprite.bmp", D3DPOOL_MANAGED, TRUE, 0));
        Assert::IsNotNull(s); Assert::IsNotNull(s->lpTex);
        int nTex = s->lpTex->nID;
        Assert::IsTrue(nTex >= 0 && g_lpTex[nTex] == s->lpTex);
        Assert::AreEqual(0.0f, s->vertex[0].x); Assert::AreEqual(8.0f, s->vertex[2].x); Assert::AreEqual(4.0f, s->vertex[1].y);
        Assert::AreEqual(0.0f, s->vertex[0].u); Assert::AreEqual(1.0f, s->vertex[3].u); Assert::AreEqual(1.0f, s->vertex[3].v);

        RECT rc = { 2, 1, 6, 3 };
        Sprite_SetCoor(s, &rc, 10, 20, 40, 10);
        Assert::AreEqual(0.25f, s->vertex[0].u); Assert::AreEqual(0.25f, s->vertex[0].v);
        Assert::AreEqual(0.75f, s->vertex[2].u); Assert::AreEqual(0.75f, s->vertex[1].v);
        Assert::AreEqual(10.0f, s->vertex[0].x); Assert::AreEqual(50.0f, s->vertex[2].x);
        Assert::AreEqual(20.0f, s->vertex[0].y); Assert::AreEqual(30.0f, s->vertex[1].y);
        Sprite_SetCoor(s, &rc, 1, 2, 0, 0);
        Assert::AreEqual(9.0f, s->vertex[2].x); Assert::AreEqual(6.0f, s->vertex[3].y);

        Sprite_Prepare();
        Assert::IsTrue(Begin3D());
        Assert::IsTrue(Sprite_Draw(s, 0));
        Assert::IsTrue(Sprite_Draw(s, 1));
        Assert::IsTrue(Sprite_Draw(s, 2));
        End3D();

        D3DLOCKED_RECT lr;
        ZeroMemory(&lr, sizeof(lr));
        Sprite_Lock(s, NULL, &lr);
        Assert::IsNotNull(lr.pBits);
        Assert::AreEqual<DWORD>(0x000000FF, *(DWORD*) lr.pBits);
        Sprite_Unlock(s);

        C3Sprite* c = 0;
        Assert::IsTrue(Sprite_Create(&c, 16, 16, 1, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED));
        Assert::IsNotNull(c->lpTex);
        Assert::AreEqual<unsigned>(16, c->lpTex->Info.Width);
        c->lpTex->lpTex->Release();

        Sprite_Unload(&s);
        Assert::IsNull(s);
        Assert::IsNull(g_lpTex[nTex]);
    }
};
