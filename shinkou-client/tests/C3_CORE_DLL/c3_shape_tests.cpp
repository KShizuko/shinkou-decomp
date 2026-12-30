#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "c3_shape.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(C3ShapeHeader)
{
public:
    TEST_METHOD(ClearImageMatchesShapeClear)
    {
        C3Shape s;
        memset(&s, 0xCD, sizeof(s));
        s.lpName = 0; s.dwLineCount = 0; s.lpLine = 0;
        s.lpTexName = 0; s.nTex = -1; s.lpMotion = 0;
        s.vb = 0; s.dwSegment = 0; s.dwSegmentCur = 0;
        s.bFrist = TRUE; s.dwSmooth = 0;
        const DWORD* w = reinterpret_cast<const DWORD*>(&s);
        for (int i = 0; i < 3; i++) Assert::AreEqual<DWORD>(0, w[i]);
        Assert::AreEqual<DWORD>(0, w[0x0C / 4]);
        Assert::AreEqual<DWORD>(0xFFFFFFFF, w[0x10 / 4]);
        Assert::AreEqual<DWORD>(0, w[0x14 / 4]);
        for (int i = 0x18 / 4; i <= 0x20 / 4; i++) Assert::AreEqual<DWORD>(0, w[i]);
        Assert::AreEqual<DWORD>(0xCDCDCDCD, w[0x24 / 4]);
        Assert::AreEqual<DWORD>(1, w[0x3C / 4]);
        Assert::AreEqual<DWORD>(0, w[0x40 / 4]);
        Assert::AreEqual<DWORD>(0xCDCDCDCD, w[0x44 / 4]);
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
    struct ShapeDevice
    {
        LPDIRECT3D9 d3d;
        LPDIRECT3DDEVICE9 dev;
        LPDIRECT3DDEVICE9* slot;
        ShapeDevice() : d3d(0), dev(0), slot(0)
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
        ~ShapeDevice()
        {
            DeleteCriticalSection(&g_CriticalSection);
            if (slot) *slot = 0;
            if (dev) dev->Release();
            if (d3d) d3d->Release();
        }
    };

    struct SBlob
    {
        std::vector<BYTE> v;
        void Raw(const void* p, size_t n) { const BYTE* b = (const BYTE*) p; v.insert(v.end(), b, b + n); }
        void U32(DWORD d) { Raw(&d, 4); }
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

    D3DXMATRIX ShapeTranslation(float x, float y, float z)
    {
        D3DXMATRIX m;
        D3DXMatrixIdentity(&m);
        m._41 = x; m._42 = y; m._43 = z;
        return m;
    }

    void BuildShapeFixtures(const std::string& dir)
    {
        CreateDirectoryA(dir.c_str(), 0);
        C3DataFileHeader hdr; hdr.id = 0; hdr.number = 0; hdr.offset = sizeof(hdr);
        ShinkouFixtures::WriteBlob(dir + "\\shape.wdf", &hdr, sizeof(hdr));
        std::string sub = dir + "\\shape";
        CreateDirectoryA(sub.c_str(), 0);

        SBlob sh;
        sh.Str("blade"); sh.U32(1); sh.U32(2); sh.Vec(0, 0, 0); sh.Vec(0, 1, 0); sh.Str("none"); sh.U32(2);
        sh.Write(sub + "\\shape.c3", true);
        sh.Write(sub + "\\shape.pack", false);

        D3DXMATRIX id; D3DXMatrixIdentity(&id);
        SBlob sm;
        sm.U32(3); sm.Mat(id); sm.Mat(ShapeTranslation(1, 0, 0)); sm.Mat(ShapeTranslation(2, 0, 0));
        sm.Write(sub + "\\smotion.c3", true);
        sm.Write(sub + "\\smotion.pack", false);

        SBlob empty;
        empty.Write(sub + "\\shape_save.c3", true);
        empty.Write(sub + "\\smotion_save.c3", true);
    }
}

TEST_CLASS(C3ShapeFunctions)
{
public:
    TEST_METHOD(SegmentsFramesAndMatrices)
    {
        C3SMotion m;
        SMotion_Clear(&m);
        Assert::AreEqual<DWORD>(0, m.dwFrames); Assert::IsNull(m.lpFrames); Assert::AreEqual(0, m.nFrame);
        D3DXMatrixIdentity(&m.matrix);
        m.dwFrames = 4;

        C3Shape s;
        Shape_Clear(&s);
        s.lpMotion = &m;
        Shape_SetSegment(&s, 3, 7);
        Assert::AreEqual<DWORD>(33, s.dwSegment); Assert::AreEqual<DWORD>(10, s.dwSmooth); Assert::AreEqual<DWORD>(0, s.dwSegmentCur);
        Assert::IsNotNull(s.vb);
        Assert::AreEqual<DWORD>(0, s.vb[33 * 6 - 1].color);
        Shape_SetSegment(&s, 1, 1);
        Assert::AreEqual<DWORD>(11, s.dwSegment);

        Shape_NextFrame(&s, 3); Assert::AreEqual(3, m.nFrame);
        Shape_NextFrame(&s, 2); Assert::AreEqual(1, m.nFrame);
        Shape_SetFrame(&s, 9); Assert::AreEqual(9, m.nFrame);

        D3DXMATRIX t = ShapeTranslation(0, 0, 5);
        Shape_Muliply(&s, &t); Shape_Muliply(&s, &t);
        Assert::AreEqual(10.0f, m.matrix._43);
        Shape_ClearMatrix(&s);
        Assert::AreEqual(0.0f, m.matrix._43); Assert::AreEqual(1.0f, m.matrix._33);
        Shape_ChangeTexture(&s, 4);
        Assert::AreEqual(4, s.nTex);
    }

    TEST_METHOD(LoadDrawSave)
    {
        ShapeDevice dd;
        if (!dd.dev) { Logger::WriteMessage("no NULLREF device; skipped"); return; }
        std::string dir = ShinkouFixtures::Dir();
        BuildShapeFixtures(dir);
        ShinkouFixtures::CwdGuard cwd(dir);
        Assert::IsTrue(MyDataFileOpen("shape.wdf"));

        FILE* f = Common_OpenRes("shape/shape.c3");
        Assert::IsNotNull(f);
        C3Shape* s = 0;
        Assert::IsTrue(Shape_Load(&s, f, FALSE));
        Common_ClearRes(f);
        Assert::AreEqual("blade", s->lpName); Assert::AreEqual("none", s->lpTexName); Assert::AreEqual(-1, s->nTex);
        Assert::AreEqual<DWORD>(1, s->dwLineCount); Assert::AreEqual<DWORD>(2, s->lpLine[0].dwVecCount); Assert::AreEqual(1.0f, s->lpLine[0].lpVB[1].y);
        Assert::AreEqual<DWORD>(22, s->dwSegment); Assert::AreEqual<DWORD>(10, s->dwSmooth); Assert::IsNotNull(s->vb); Assert::IsTrue(s->bFrist == TRUE);

        f = Common_OpenRes("shape/smotion.c3");
        Assert::IsNotNull(f);
        C3SMotion* m = 0;
        Assert::IsTrue(SMotion_Load(&m, f));
        Common_ClearRes(f);
        Assert::AreEqual<DWORD>(3, m->dwFrames); Assert::AreEqual(2.0f, m->lpFrames[2]._41); Assert::AreEqual(1.0f, m->matrix._22); Assert::AreEqual(0, m->nFrame);

        HANDLE h = CreateFileA("shape\\smotion.pack", GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
        Assert::IsTrue(h != INVALID_HANDLE_VALUE);
        C3SMotion* mp = 0;
        Assert::IsTrue(SMotion_LoadPack(&mp, h));
        CloseHandle(h);
        Assert::AreEqual<DWORD>(3, mp->dwFrames); Assert::AreEqual(1.0f, mp->lpFrames[1]._41);
        SMotion_Unload(&mp);
        Assert::IsNull(mp);
        h = CreateFileA("shape\\shape.pack", GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
        Assert::IsTrue(h != INVALID_HANDLE_VALUE);
        C3Shape* sp = 0;
        Assert::IsTrue(Shape_LoadPack(&sp, h, FALSE));
        CloseHandle(h);
        Assert::AreEqual("blade", sp->lpName); Assert::AreEqual<DWORD>(22, sp->dwSegment); Assert::AreEqual(1.0f, sp->lpLine[0].lpVB[1].y);
        Shape_Unload(&sp);
        Assert::IsNull(sp);

        dd.dev->SetRenderState(D3DRS_DITHERENABLE, FALSE);
        Shape_Prepare();
        DWORD st = 0;
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_SRCBLEND, &st))); Assert::AreEqual<DWORD>(D3DBLEND_SRCALPHA, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_DESTBLEND, &st))); Assert::AreEqual<DWORD>(D3DBLEND_INVSRCALPHA, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_ALPHABLENDENABLE, &st))); Assert::AreEqual<DWORD>(TRUE, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_DITHERENABLE, &st))); Assert::AreEqual<DWORD>(TRUE, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_CULLMODE, &st))); Assert::AreEqual<DWORD>(D3DCULL_NONE, st);

        s->lpMotion = m;
        Assert::IsTrue(Begin3D());
        Shape_SetFrame(s, 1);
        Assert::IsTrue(Shape_Draw(s, FALSE));
        Assert::IsTrue(s->bFrist == FALSE); Assert::AreEqual<DWORD>(0, s->dwSegmentCur);
        Assert::AreEqual(1.0f, s->last[0].x, 2e-6f); Assert::AreEqual(1.0f, s->last[1].x, 2e-6f); Assert::AreEqual(1.0f, s->last[1].y, 2e-6f);

        Shape_SetFrame(s, 2);
        Assert::IsTrue(Shape_Draw(s, FALSE));
        Assert::AreEqual<DWORD>(11, s->dwSegmentCur);
        Assert::AreEqual(2.0f, s->last[0].x, 2e-6f); Assert::AreEqual(0.0f, s->last[0].y, 2e-6f); Assert::AreEqual(1.0f, s->last[1].y, 2e-6f);
        Assert::AreEqual(1.0f + 1.0f / 11.0f, s->vb[0].x, 1e-5f);
        Assert::AreEqual(1.0f, s->vb[2].x, 2e-6f); Assert::AreEqual(1.0f, s->vb[2].y, 2e-6f);
        Assert::AreEqual<DWORD>(0xFFFFFFFF, s->vb[0].color);
        Assert::AreEqual(2.0f, s->vb[60].x, 2e-6f); Assert::AreEqual(1.0f, s->vb[61].y, 2e-6f);
        Assert::AreEqual(0.95f, s->vb[60].u, 1e-5f); Assert::AreEqual(1.0f, s->vb[61].v, 2e-6f);
        Assert::AreEqual(0.95f - 0.9f / 22.0f, s->vb[62].u, 1e-5f);
        Assert::AreEqual(12.0f * 0.9f / 22.0f + 0.05f, s->vb[0].u, 1e-5f);
        Assert::AreEqual(0.0f, s->vb[11 * 6].x, 2e-6f);

        D3DXMATRIX t = ShapeTranslation(0, 0, 5);
        Shape_Muliply(s, &t);
        Assert::IsTrue(Shape_Draw(s, FALSE));
        Assert::AreEqual(5.0f, s->last[0].z, 1e-5f); Assert::AreEqual<DWORD>(0, s->dwSegmentCur);
        Assert::IsTrue(Shape_Draw(s, TRUE));
        Assert::AreEqual(0.0f, s->last[0].z, 2e-6f);
        Shape_ClearMatrix(s);
        End3D();

        Assert::IsTrue(Shape_Save((char*) "shape\\shape_save.c3", s, FALSE));
        f = Common_OpenRes("shape/shape_save.c3");
        Assert::IsNotNull(f);
        Common_SeekRes(f, 8);
        C3Shape* s2 = 0;
        Assert::IsTrue(Shape_Load(&s2, f, FALSE));
        Common_ClearRes(f);
        Assert::AreEqual("blade", s2->lpName); Assert::AreEqual<DWORD>(242, s2->dwSegment); Assert::AreEqual(1.0f, s2->lpLine[0].lpVB[1].y);
        Shape_Unload(&s2);

        Assert::IsTrue(SMotion_Save((char*) "shape\\smotion_save.c3", m, FALSE));
        f = Common_OpenRes("shape/smotion_save.c3");
        Assert::IsNotNull(f);
        Common_SeekRes(f, 8);
        C3SMotion* m2 = 0;
        Assert::IsTrue(SMotion_Load(&m2, f));
        Common_ClearRes(f);
        Assert::AreEqual<DWORD>(3, m2->dwFrames); Assert::AreEqual(2.0f, m2->lpFrames[2]._41);
        SMotion_Unload(&m2);

        s->lpMotion = 0;
        Shape_Unload(&s);
        Assert::IsNull(s);
        SMotion_Unload(&m);
        Assert::IsNull(m);
    }
};
