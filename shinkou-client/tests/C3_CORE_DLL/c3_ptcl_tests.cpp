#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "c3_ptcl.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(C3PtclHeader)
{
public:
    TEST_METHOD(ClearImageMatchesPtclClear)
    {
        C3Ptcl p;
        memset(&p, 0xCD, sizeof(p));
        p.lpName = 0; p.lpVB = 0; p.lpIB = 0; p.nTex = -1; p.lpTexName = 0; p.dwCount = 0; p.dwRow = 1;
        p.lpPtcl = 0; p.nFrame = 0; p.dwFrames = 0;
        D3DXMatrixIdentity(&p.matrix);
        const DWORD* w = reinterpret_cast<const DWORD*>(&p);
        for (int i = 0; i < 10; i++)
            Assert::AreEqual<DWORD>(i == 3 ? 0xFFFFFFFF : i == 6 ? 1 : 0, w[i]);
        for (int i = 0; i < 16; i++)
            Assert::AreEqual<DWORD>(i % 5 == 0 ? 0x3F800000 : 0, w[10 + i]);
    }
};

#include <string>
#include <vector>
#include <cstring>
#include "c3_datafile.h"
#include "MyDataFile.h"
#include "shinkou_fixtures.h"

namespace
{
    struct PtclDevice
    {
        LPDIRECT3D9 d3d;
        LPDIRECT3DDEVICE9 dev;
        LPDIRECT3DDEVICE9* slot;
        PtclDevice() : d3d(0), dev(0), slot(0)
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
        ~PtclDevice()
        {
            DeleteCriticalSection(&g_CriticalSection);
            if (slot) *slot = 0;
            if (dev) dev->Release();
            if (d3d) d3d->Release();
        }
    };

    struct PBlob
    {
        std::vector<BYTE> v;
        void Raw(const void* p, size_t n) { const BYTE* b = (const BYTE*) p; v.insert(v.end(), b, b + n); }
        void U32(DWORD d) { Raw(&d, 4); }
        void U16(WORD w) { Raw(&w, 2); }
        void F32(float f) { Raw(&f, 4); }
        void Str(const char* s) { U32((DWORD) strlen(s)); Raw(s, strlen(s)); }
        void Vec(float x, float y, float z) { F32(x); F32(y); F32(z); }
        void Mat(const D3DXMATRIX& m) { Raw(&m, 64); }
        void Write(const std::string& path, bool header)
        {
            std::vector<BYTE> out;
            if (header) { const char* h = "MAXFILE C3 00001"; out.insert(out.end(), h, h + 16); }
            out.insert(out.end(), v.begin(), v.end());
            ShinkouFixtures::WriteBlob(path, out.empty() ? "" : (const void*) &out[0], (DWORD) out.size());
        }
    };

    std::vector<BYTE> PtclBmp24(int w, int h, DWORD color)
    {
        PBlob b;
        const DWORD pitch = (w * 3 + 3) & ~3, size = 54 + pitch * h;
        b.Raw("BM", 2); b.U32(size); b.U32(0); b.U32(54);
        b.U32(40); b.U32(w); b.U32(h); b.U16(1); b.U16(24); b.U32(0); b.U32(pitch * h); b.U32(0); b.U32(0); b.U32(0); b.U32(0);
        for (int y = 0; y < h; y++)
        {
            for (int x = 0; x < w; x++) { b.v.push_back((BYTE) color); b.v.push_back((BYTE) (color >> 8)); b.v.push_back((BYTE) (color >> 16)); }
            for (DWORD p = w * 3; p < pitch; p++) b.v.push_back(0);
        }
        return b.v;
    }

    void BuildPtclFixtures(const std::string& dir)
    {
        CreateDirectoryA(dir.c_str(), 0);
        C3DataFileHeader hdr; hdr.id = 0; hdr.number = 0; hdr.offset = sizeof(hdr);
        ShinkouFixtures::WriteBlob(dir + "\\ptcl.wdf", &hdr, sizeof(hdr));
        std::string sub = dir + "\\ptcl";
        CreateDirectoryA(sub.c_str(), 0);
        std::vector<BYTE> tex = PtclBmp24(8, 4, 0x0000FF);
        ShinkouFixtures::WriteBlob(sub + "\\sprite.bmp", &tex[0], (DWORD) tex.size());
        PBlob tga;
        const BYTE tgaHdr[18] = { 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 4, 0, 32, 0x28 };
        tga.Raw(tgaHdr, 18);
        for (int i = 0; i < 16; i++) tga.U32(0x80FFFFFF);
        tga.Write(sub + "\\spark.tga", false);

        D3DXMATRIX id; D3DXMatrixIdentity(&id);
        PBlob pt;
        pt.Str("spark"); pt.Str("ptcl/sprite.bmp"); pt.U32(2); pt.U32(2); pt.U32(2);
        pt.U32(2); pt.Vec(0, 0, 0); pt.Vec(1, 1, 1); pt.F32(0.0f); pt.F32(0.75f); pt.F32(0.5f); pt.F32(1.0f); pt.Mat(id);
        pt.U32(0);
        pt.Write(sub + "\\ptcl.c3", true);
        pt.Write(sub + "\\ptcl.pack", false);
        PBlob empty;
        empty.Write(sub + "\\ptcl_save.c3", true);
    }
}

TEST_CLASS(C3PtclFunctions)
{
public:
    TEST_METHOD(FramesAndMatrices)
    {
        C3Ptcl p;
        Ptcl_Clear(&p);
        p.dwFrames = 3;
        Ptcl_NextFrame(&p, 2); Assert::AreEqual(2, p.nFrame);
        Ptcl_NextFrame(&p, 2); Assert::AreEqual(1, p.nFrame);
        Ptcl_SetFrame(&p, 7); Assert::AreEqual(1, p.nFrame);
        D3DXMATRIX t; D3DXMatrixIdentity(&t); t._42 = 3;
        Ptcl_Muliply(&p, &t); Ptcl_Muliply(&p, &t);
        Assert::AreEqual(6.0f, p.matrix._42);
        Ptcl_ClearMatrix(&p);
        Assert::AreEqual(0.0f, p.matrix._42); Assert::AreEqual(1.0f, p.matrix._44);
        Ptcl_ChangeTexture(&p, 5);
        Assert::AreEqual(5, p.nTex);
    }

    TEST_METHOD(LoadDrawSave)
    {
        PtclDevice dd;
        if (!dd.dev) { Logger::WriteMessage("no NULLREF device; skipped"); return; }
        std::string dir = ShinkouFixtures::Dir();
        BuildPtclFixtures(dir);
        ShinkouFixtures::CwdGuard cwd(dir);
        Assert::IsTrue(MyDataFileOpen("ptcl.wdf"));

        FILE* f = Common_OpenRes("ptcl/ptcl.c3");
        Assert::IsNotNull(f);
        C3Ptcl* p = 0;
        Assert::IsTrue(Ptcl_Load(&p, f, TRUE));
        Common_ClearRes(f);
        Assert::AreEqual("spark", p->lpName); Assert::AreEqual("ptcl/sprite.bmp", p->lpTexName);
        Assert::IsTrue(p->nTex >= 0 && g_lpTex[p->nTex] != 0); Assert::AreEqual<unsigned>(8, g_lpTex[p->nTex]->Info.Width);
        Assert::AreEqual<DWORD>(2, p->dwRow); Assert::AreEqual<DWORD>(2, p->dwCount); Assert::AreEqual<DWORD>(2, p->dwFrames);
        Assert::IsNotNull(p->lpVB); Assert::IsNotNull(p->lpIB);
        Assert::AreEqual<DWORD>(2, p->lpPtcl[0].dwCount); Assert::AreEqual(1.0f, p->lpPtcl[0].lpPos[1].z);
        Assert::AreEqual(0.75f, p->lpPtcl[0].lpAge[1]); Assert::AreEqual(0.5f, p->lpPtcl[0].lpSize[0]); Assert::AreEqual(1.0f, p->lpPtcl[0].matrix._11);
        Assert::AreEqual<DWORD>(0, p->lpPtcl[1].dwCount); Assert::IsNull(p->lpPtcl[1].lpPos); Assert::IsNull(p->lpPtcl[1].lpSize);
        int nTex = p->nTex;

        HANDLE h = CreateFileA("ptcl\\ptcl.pack", GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
        Assert::IsTrue(h != INVALID_HANDLE_VALUE);
        C3Ptcl* pp = 0;
        Assert::IsTrue(Ptcl_LoadPack(&pp, h, FALSE));
        CloseHandle(h);
        Assert::AreEqual(-1, pp->nTex); Assert::AreEqual<DWORD>(2, pp->lpPtcl[0].dwCount); Assert::AreEqual(0.75f, pp->lpPtcl[0].lpAge[1]);
        Ptcl_Unload(&pp);
        Assert::IsNull(pp);

        dd.dev->SetRenderState(D3DRS_DITHERENABLE, FALSE);
        Ptcl_Prepare();
        DWORD st = 1;
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_DITHERENABLE, &st))); Assert::AreEqual<DWORD>(TRUE, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_ZWRITEENABLE, &st))); Assert::AreEqual<DWORD>(FALSE, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetSamplerState(0, D3DSAMP_MIPFILTER, &st))); Assert::AreEqual<DWORD>(D3DTEXF_NONE, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetSamplerState(0, D3DSAMP_MINFILTER, &st))); Assert::AreEqual<DWORD>(D3DTEXF_LINEAR, st);

        D3DXMatrixIdentity(&g_ViewMatrix);
        Assert::IsTrue(Begin3D());
        dd.dev->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
        Assert::IsTrue(Ptcl_Draw(p));
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_ALPHABLENDENABLE, &st))); Assert::AreEqual<DWORD>(FALSE, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_ALPHATESTENABLE, &st))); Assert::AreEqual<DWORD>(FALSE, st);
        Assert::AreEqual(-0.5f, p->lpVB[0].x, 2e-6f); Assert::AreEqual(-0.5f, p->lpVB[0].y, 2e-6f); Assert::AreEqual(0.0f, p->lpVB[0].z, 2e-6f);
        Assert::AreEqual(0.0f, p->lpVB[0].u); Assert::AreEqual(0.5f, p->lpVB[0].v); Assert::AreEqual<DWORD>(0xFFFFFFFF, p->lpVB[0].color);
        Assert::AreEqual(0.5f, p->lpVB[3].x, 2e-6f); Assert::AreEqual(0.5f, p->lpVB[3].y, 2e-6f); Assert::AreEqual(0.5f, p->lpVB[3].u, 2e-6f); Assert::AreEqual(0.0f, p->lpVB[3].v, 2e-6f);
        Assert::AreEqual(0.0f, p->lpVB[4].x, 2e-6f); Assert::AreEqual(1.0f, p->lpVB[4].z, 2e-6f);
        Assert::AreEqual(0.5f, p->lpVB[4].u); Assert::AreEqual(1.0f, p->lpVB[4].v);
        Assert::AreEqual(2.0f, p->lpVB[7].x, 2e-6f); Assert::AreEqual(2.0f, p->lpVB[7].y, 2e-6f); Assert::AreEqual(1.0f, p->lpVB[7].u, 2e-6f); Assert::AreEqual(0.5f, p->lpVB[7].v, 2e-6f);
        Assert::AreEqual<WORD>(4, p->lpIB[6]); Assert::AreEqual<WORD>(5, p->lpIB[7]); Assert::AreEqual<WORD>(6, p->lpIB[8]);
        Assert::AreEqual<WORD>(6, p->lpIB[9]); Assert::AreEqual<WORD>(5, p->lpIB[10]); Assert::AreEqual<WORD>(7, p->lpIB[11]);

        C3Texture* alpha = 0;
        Assert::IsTrue(Texture_Load(&alpha, (char*) "ptcl/spark.tga", 1, D3DPOOL_MANAGED, TRUE, 0) >= 0);
        Assert::IsTrue(alpha->Info.Format == D3DFMT_A8R8G8B8);
        Ptcl_ChangeTexture(p, alpha->nID);
        Assert::IsTrue(Ptcl_Draw(p));
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_ALPHABLENDENABLE, &st))); Assert::AreEqual<DWORD>(TRUE, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_SRCBLEND, &st))); Assert::AreEqual<DWORD>(D3DBLEND_SRCALPHA, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_DESTBLEND, &st))); Assert::AreEqual<DWORD>(D3DBLEND_INVSRCALPHA, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_ALPHAREF, &st))); Assert::AreEqual<DWORD>(8, st);
        Ptcl_ChangeTexture(p, nTex);

        Ptcl_SetFrame(p, 1);
        Assert::IsTrue(Ptcl_Draw(p));
        Ptcl_NextFrame(p, 1);
        Assert::AreEqual(0, p->nFrame);
        End3D();

        Assert::IsTrue(Ptcl_Save((char*) "ptcl\\ptcl_save.c3", p, FALSE));
        f = Common_OpenRes("ptcl/ptcl_save.c3");
        Assert::IsNotNull(f);
        Common_SeekRes(f, 8);
        C3Ptcl* p2 = 0;
        Assert::IsTrue(Ptcl_Load(&p2, f, FALSE));
        Common_ClearRes(f);
        Assert::AreEqual("spark", p2->lpName); Assert::AreEqual<DWORD>(2, p2->dwRow); Assert::AreEqual<DWORD>(2, p2->dwFrames);
        Assert::AreEqual(0.75f, p2->lpPtcl[0].lpAge[1]); Assert::AreEqual(1.0f, p2->lpPtcl[0].lpSize[1]); Assert::AreEqual<DWORD>(0, p2->lpPtcl[1].dwCount);
        Ptcl_Unload(&p2);
        Assert::IsNull(p2);

        Ptcl_Unload(&p);
        Assert::IsNull(p);
        Texture_Unload(&g_lpTex[alpha->nID]);
        Texture_Unload(&g_lpTex[nTex]);
        Assert::IsNull(g_lpTex[nTex]);
    }
};
