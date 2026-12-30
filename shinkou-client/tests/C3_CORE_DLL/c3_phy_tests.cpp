#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "c3_phy.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(C3KeyFrame) == 8, "");

static_assert(sizeof(PhyVertex) == 0x4C, "");
static_assert(offsetof(PhyVertex, u) == 0x30 && offsetof(PhyVertex, color) == 0x38 && offsetof(PhyVertex, index) == 0x3C && offsetof(PhyVertex, weight) == 0x44, "");

TEST_CLASS(C3PhyHeader)
{
public:
    TEST_METHOD(ClearImageMatchesPhyClear)
    {
        C3Phy p;
        memset(&p, 0xCD, sizeof(p));
        p.lpName = 0; p.dwBlendCount = 0; p.dwNVecCount = 0; p.dwAVecCount = 0; p.lpVB = 0; p.vb = 0;
        p.dwNTriCount = 0; p.dwATriCount = 0; p.lpIB = 0; p.ib = 0; p.lpTexName = 0; p.nTex = -1;
        ZeroMemory(&p.bboxMin, sizeof(p.bboxMin)); ZeroMemory(&p.bboxMax, sizeof(p.bboxMax)); p.lpMotion = 0;
        p.fA = p.fR = p.fG = p.fB = 1.0f;
        p.bDraw = 1; p.dwTexRow = 1;
        D3DXMatrixIdentity(&p.InitMatrix);
        p.uvstep.x = p.uvstep.y = 0.0f;
        const DWORD* w = reinterpret_cast<const DWORD*>(&p);
        for (int i = 0; i < 11; i++) Assert::AreEqual<DWORD>(0, w[i]);
        Assert::AreEqual<DWORD>(0xFFFFFFFF, w[0x2C / 4]);
        for (int i = 0x30 / 4; i <= 0x48 / 4; i++) Assert::AreEqual<DWORD>(0, w[i]);
        for (int i = 0x4C / 4; i <= 0x58 / 4; i++) Assert::AreEqual<DWORD>(0x3F800000, w[i]);
        for (int i = 0x5C / 4; i <= 0x70 / 4; i++) Assert::AreEqual<DWORD>(0xCDCDCDCD, w[i]);
        Assert::AreEqual<DWORD>(1, w[0x74 / 4]);
        Assert::AreEqual<DWORD>(1, w[0x78 / 4]);
        for (int i = 0; i < 16; i++) Assert::AreEqual<DWORD>(i % 5 == 0 ? 0x3F800000 : 0, w[0x7C / 4 + i]);
        Assert::AreEqual<DWORD>(0, w[0xBC / 4]);
        Assert::AreEqual<DWORD>(0, w[0xC0 / 4]);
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
    struct PhyDevice
    {
        LPDIRECT3D9 d3d;
        LPDIRECT3DDEVICE9 dev;
        LPDIRECT3DDEVICE9* slot;
        D3DCAPS9* caps;
        PhyDevice() : d3d(0), dev(0), slot(0), caps(0)
        {
            HMODULE h = GetModuleHandleA("C3_CORE_DLL.dll");
            slot = h ? (LPDIRECT3DDEVICE9*) GetProcAddress(h, "?g_D3DDevice@@3PAUIDirect3DDevice8@@A") : 0;
            caps = h ? (D3DCAPS9*) GetProcAddress(h, "?g_D3DCaps@@3U_D3DCAPS8@@A") : 0;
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
        ~PhyDevice()
        {
            DeleteCriticalSection(&g_CriticalSection);
            if (slot) *slot = 0;
            if (dev) dev->Release();
            if (d3d) d3d->Release();
        }
    };

    struct Blob
    {
        std::vector<BYTE> v;
        void Raw(const void* p, size_t n) { const BYTE* b = (const BYTE*) p; v.insert(v.end(), b, b + n); }
        void U32(DWORD d) { Raw(&d, 4); }
        void U16(WORD w) { Raw(&w, 2); }
        void F32(float f) { Raw(&f, 4); }
        void Str(const char* s) { U32((DWORD) strlen(s)); Raw(s, strlen(s)); }
        void Mat(const D3DXMATRIX& m) { Raw(&m, 64); }
        void Vertex(float x, float y, float z, float u, float v)
        {
            F32(x); F32(y); F32(z);
            for (int i = 0; i < 9; i++) F32(0.0f);
            F32(u); F32(v); U32(0);
            U32(0); U32(0);
            F32(1.0f); F32(0.0f);
        }
        void Frame(int nFrame, float f, BOOL b, int n) { U32((DWORD) nFrame); F32(f); U32((DWORD) b); U32((DWORD) n); }
        void Write(const std::string& path, bool header)
        {
            std::vector<BYTE> out;
            if (header) { const char* h = "MAXFILE C3 00001"; out.insert(out.end(), h, h + 16); }
            out.insert(out.end(), v.begin(), v.end());
            ShinkouFixtures::WriteBlob(path, out.empty() ? "" : (const void*) &out[0], (DWORD) out.size());
        }
    };

    D3DXMATRIX Translation(float x, float y, float z)
    {
        D3DXMATRIX m;
        D3DXMatrixIdentity(&m);
        m._41 = x; m._42 = y; m._43 = z;
        return m;
    }

    void BuildPhyFixtures(const std::string& dir)
    {
        CreateDirectoryA(dir.c_str(), 0);
        C3DataFileHeader hdr; hdr.id = 0; hdr.number = 0; hdr.offset = sizeof(hdr);
        ShinkouFixtures::WriteBlob(dir + "\\phy.wdf", &hdr, sizeof(hdr));
        std::string sub = dir + "\\phy";
        CreateDirectoryA(sub.c_str(), 0);

        D3DXMATRIX id; D3DXMatrixIdentity(&id);
        Blob mo;
        mo.U32(1); mo.U32(4); mo.Raw("KKEY", 4); mo.U32(2);
        mo.U32(0); mo.Mat(id);
        mo.U32(2); mo.Mat(Translation(2, 4, 6));
        mo.U32(0);
        mo.Write(sub + "\\motion.c3", true);

        Blob mp;
        mp.U32(1); mp.U32(2); mp.Mat(id); mp.Mat(Translation(5, 0, 0)); mp.U32(0);
        mp.Write(sub + "\\motion.pack", false);

        Blob ph;
        ph.Str("shinkou"); ph.U32(0); ph.U32(3); ph.U32(3);
        ph.Vertex(0, 0, 0, 0.0f, 0.0f); ph.Vertex(1, 0, 0, 0.25f, 0.0f); ph.Vertex(0, 1, 0, 0.0f, 0.25f);
        ph.Vertex(0, 0, 1, 0.5f, 0.5f); ph.Vertex(1, 0, 1, 0.75f, 0.5f); ph.Vertex(0, 1, 1, 0.5f, 0.75f);
        ph.U32(1); ph.U32(1);
        for (WORD i = 0; i < 6; i++) ph.U16(i);
        ph.Str("none.bmp");
        ph.F32(-1); ph.F32(-1); ph.F32(-1); ph.F32(1); ph.F32(1); ph.F32(1);
        ph.Mat(id);
        ph.U32(2);
        ph.U32(0);
        ph.U32(0);
        ph.U32(1); ph.Frame(3, 0, 0, 3);
        ph.Raw("STEP", 4); ph.F32(0.25f); ph.F32(0.5f);
        ph.Write(sub + "\\phy.c3", true);

        Blob empty;
        empty.Write(sub + "\\phy_save.c3", true);
        empty.Write(sub + "\\motion_save.c3", true);
    }
}

TEST_CLASS(C3PhyFunctions)
{
public:
    TEST_METHOD(FrameArithmeticAndMatrices)
    {
        C3Motion m;
        Motion_Clear(&m);
        Assert::AreEqual<DWORD>(0, m.dwBoneCount); Assert::IsNull(m.lpKeyFrame); Assert::IsNull(m.lpMorph);
        D3DXMATRIXA16 bone[2];
        D3DXMatrixIdentity(&bone[0]); D3DXMatrixIdentity(&bone[1]);
        m.dwBoneCount = 2; m.dwFrames = 5; m.matrix = bone;
        C3Phy p;
        Phy_Clear(&p);
        p.lpMotion = &m;

        Phy_NextFrame(&p, 3); Assert::AreEqual(3, m.nFrame);
        Phy_NextFrame(&p, 3); Assert::AreEqual(1, m.nFrame);
        Phy_SetFrame(&p, 12); Assert::AreEqual(2, m.nFrame);
        Phy_SetFrame(NULL, 3); Phy_ClearMatrix(NULL); Phy_Muliply(NULL, -1, NULL);
        C3Phy q; Phy_Clear(&q);
        Phy_SetFrame(&q, 3); Phy_ClearMatrix(&q); Phy_Muliply(&q, -1, NULL);
        m.dwFrames = 0; Phy_SetFrame(&p, 12); Assert::AreEqual(0, m.nFrame);
        m.dwFrames = 5; Phy_SetFrame(&p, 12);

        D3DXMATRIXA16 t; D3DXMatrixIdentity(&t); t._41 = 7;
        Phy_Muliply(&p, 1, &t);
        Assert::AreEqual(0.0f, bone[0]._41); Assert::AreEqual(7.0f, bone[1]._41);
        Phy_Muliply(&p, -1, &t);
        Assert::AreEqual(7.0f, bone[0]._41); Assert::AreEqual(14.0f, bone[1]._41);
        Phy_ClearMatrix(&p);
        Assert::AreEqual(0.0f, bone[0]._41); Assert::AreEqual(0.0f, bone[1]._41); Assert::AreEqual(1.0f, bone[1]._44);

        Phy_SetColor(&p, 0.5f, 0.25f, 0.125f, 1.0f);
        Assert::AreEqual(0.5f, p.fA); Assert::AreEqual(0.25f, p.fR); Assert::AreEqual(0.125f, p.fG); Assert::AreEqual(1.0f, p.fB);
        Phy_ChangeTexture(&p, 9);
        Assert::AreEqual(9, p.nTex);
    }

    TEST_METHOD(LoadCalculateDrawSave)
    {
        PhyDevice dd;
        if (!dd.dev) { Logger::WriteMessage("no NULLREF device; skipped"); return; }
        std::string dir = ShinkouFixtures::Dir();
        BuildPhyFixtures(dir);
        ShinkouFixtures::CwdGuard cwd(dir);
        Assert::IsTrue(MyDataFileOpen("phy.wdf"));

        FILE* f = Common_OpenRes("phy/motion.c3");
        Assert::IsNotNull(f);
        C3Motion* m = 0;
        Assert::IsTrue(Motion_Load(&m, f));
        Common_ClearRes(f);
        Assert::AreEqual<DWORD>(1, m->dwBoneCount); Assert::AreEqual<DWORD>(4, m->dwFrames);
        Assert::AreEqual<DWORD>(2, m->dwKeyFrames); Assert::AreEqual<DWORD>(0, m->dwMorphCount);
        Assert::AreEqual<DWORD>(0, m->lpKeyFrame[0].pos); Assert::AreEqual<DWORD>(2, m->lpKeyFrame[1].pos);
        Assert::AreEqual(6.0f, m->lpKeyFrame[1].matrix[0]._43);
        Assert::AreEqual(1.0f, m->matrix[0]._11);
        D3DXMATRIXA16 mm;
        m->nFrame = 1; Motion_GetMatrix(m, 0, &mm);
        Assert::AreEqual(1.0f, mm._41); Assert::AreEqual(2.0f, mm._42); Assert::AreEqual(3.0f, mm._43); Assert::AreEqual(1.0f, mm._11);
        m->nFrame = 3; Motion_GetMatrix(m, 0, &mm);
        Assert::AreEqual(2.0f, mm._41);
        m->nFrame = 0; Motion_GetMatrix(m, 0, &mm);
        Assert::AreEqual(0.0f, mm._41); Assert::AreEqual(1.0f, mm._22);

        HANDLE h = CreateFileA("phy\\motion.pack", GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
        Assert::IsTrue(h != INVALID_HANDLE_VALUE);
        C3Motion* mp = 0;
        Assert::IsTrue(Motion_LoadPack(&mp, h));
        CloseHandle(h);
        Assert::AreEqual<DWORD>(2, mp->dwKeyFrames); Assert::AreEqual<DWORD>(1, mp->lpKeyFrame[1].pos);
        Assert::AreEqual(5.0f, mp->lpKeyFrame[1].matrix[0]._41); Assert::AreEqual(0.0f, mp->lpKeyFrame[0].matrix[0]._41);
        Motion_Unload(&mp);
        Assert::IsNull(mp);

        f = Common_OpenRes("phy/phy.c3");
        Assert::IsNotNull(f);
        C3Phy* p = 0;
        Assert::IsTrue(Phy_Load(&p, f, FALSE));
        Common_ClearRes(f);
        Assert::AreEqual("shinkou", p->lpName); Assert::AreEqual("none.bmp", p->lpTexName);
        Assert::AreEqual<DWORD>(3, p->dwNVecCount); Assert::AreEqual<DWORD>(3, p->dwAVecCount);
        Assert::AreEqual<DWORD>(1, p->dwNTriCount); Assert::AreEqual<DWORD>(1, p->dwATriCount);
        Assert::AreEqual(-1, p->nTex); Assert::IsNotNull(p->vb); Assert::IsNotNull(p->ib); Assert::IsNull(p->lpIB);
        Assert::AreEqual(1.0f, p->bboxMax.y); Assert::AreEqual(-1.0f, p->bboxMin.z);
        Assert::AreEqual<DWORD>(2, p->dwTexRow); Assert::AreEqual<DWORD>(1, p->Key.dwChangeTexs);
        Assert::AreEqual(3, p->Key.lpChangeTexs[0].nFrame); Assert::AreEqual(3, p->Key.lpChangeTexs[0].nParam[0]);
        Assert::AreEqual(0.25f, p->uvstep.x); Assert::AreEqual(0.5f, p->uvstep.y);
        Assert::AreEqual(1.0f, p->fA); Assert::IsTrue(p->bDraw == TRUE);
        Assert::AreEqual(0.75f, p->lpVB[4].u);
        PhyOutVertex* ov = 0;
        Assert::IsTrue(SUCCEEDED(p->vb->Lock(0, 0, (void**) &ov, 0)));
        Assert::AreEqual<DWORD>(0xFFFFFFFF, ov[0].color); Assert::AreEqual(0.25f, ov[1].u); Assert::AreEqual(0.75f, ov[5].v);
        p->vb->Unlock();

        p->lpMotion = m;
        m->nFrame = 1;
        Assert::IsTrue(Phy_Calculate(p));
        Assert::IsTrue(SUCCEEDED(p->vb->Lock(0, 0, (void**) &ov, 0)));
        Assert::AreEqual(1.0f + 1.0f + 0.25f, ov[1].x, 2e-6f); Assert::AreEqual(2.0f + 0.5f, ov[1].y, 2e-6f); Assert::AreEqual(3.0f, ov[1].z, 2e-6f);
        Assert::AreEqual(0.25f, ov[1].u); Assert::AreEqual(0.0f, ov[1].v);
        Assert::AreEqual(0.0f + 1.0f + 0.25f, ov[5].x, 2e-6f); Assert::AreEqual(1.0f + 2.0f + 0.5f, ov[5].y, 2e-6f); Assert::AreEqual(1.0f + 3.0f, ov[5].z, 2e-6f);
        p->vb->Unlock();
        m->nFrame = 3;
        Assert::IsTrue(Phy_Calculate(p));
        Assert::IsTrue(SUCCEEDED(p->vb->Lock(0, 0, (void**) &ov, 0)));
        Assert::AreEqual(1.0f + 2.0f + 0.25f, ov[1].x, 2e-6f);
        Assert::AreEqual(0.25f + 0.5f, ov[1].u, 2e-6f); Assert::AreEqual(0.0f + 0.5f, ov[1].v, 2e-6f);
        p->vb->Unlock();
        p->bDraw = FALSE;
        Assert::IsTrue(Phy_Calculate(p));
        p->bDraw = TRUE;

        dd.dev->SetRenderState(D3DRS_DITHERENABLE, FALSE);
        if (dd.caps) dd.caps->MaxAnisotropy = 4;
        Phy_Prepare();
        DWORD st = 1;
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_DITHERENABLE, &st))); Assert::AreEqual<DWORD>(TRUE, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetSamplerState(0, D3DSAMP_MINFILTER, &st))); Assert::AreEqual<DWORD>(D3DTEXF_LINEAR, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetSamplerState(0, D3DSAMP_MAGFILTER, &st))); Assert::AreEqual<DWORD>(D3DTEXF_LINEAR, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetSamplerState(0, D3DSAMP_MIPFILTER, &st))); Assert::AreEqual<DWORD>(D3DTEXF_NONE, st);
        if (dd.caps) dd.caps->MaxAnisotropy = 0;

        Assert::IsTrue(Begin3D());
        Assert::IsTrue(Phy_DrawNormal(p));
        Assert::IsTrue(Phy_DrawAlpha(p, TRUE));
        Phy_SetColor(p, 0.5f, 1, 1, 1);
        Assert::IsTrue(Phy_DrawNormal(p));
        Assert::IsTrue(Phy_DrawAlpha(p, FALSE));
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_SRCBLEND, &st))); Assert::AreEqual<DWORD>(D3DBLEND_SRCALPHA, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_DESTBLEND, &st))); Assert::AreEqual<DWORD>(D3DBLEND_INVSRCALPHA, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_ZWRITEENABLE, &st))); Assert::AreEqual<DWORD>(FALSE, st);
        Phy_SetColor(p, 1, 1, 1, 1);
        p->bDraw = FALSE;
        Assert::IsTrue(Phy_DrawNormal(p)); Assert::IsTrue(Phy_DrawAlpha(p, TRUE));
        p->bDraw = TRUE;
        End3D();

        Assert::IsTrue(Phy_Save((char*) "phy\\phy_save.c3", p, FALSE));
        f = Common_OpenRes("phy/phy_save.c3");
        Assert::IsNotNull(f);
        Common_SeekRes(f, 8);
        C3Phy* p2 = 0;
        Assert::IsTrue(Phy_Load(&p2, f, FALSE));
        Common_ClearRes(f);
        Assert::AreEqual("shinkou", p2->lpName); Assert::AreEqual<DWORD>(3, p2->dwAVecCount); Assert::AreEqual<DWORD>(1, p2->dwATriCount);
        Assert::AreEqual(0.75f, p2->lpVB[4].u); Assert::AreEqual(0.5f, p2->uvstep.y); Assert::AreEqual(3, p2->Key.lpChangeTexs[0].nParam[0]);
        WORD* tri = 0;
        Assert::IsTrue(SUCCEEDED(p2->ib->Lock(0, 0, (void**) &tri, 0)));
        Assert::AreEqual<WORD>(5, tri[5]);
        p2->ib->Unlock();
        Phy_Unload(&p2);
        Assert::IsNull(p2);

        Assert::IsTrue(Motion_Save((char*) "phy\\motion_save.c3", m, FALSE));
        f = Common_OpenRes("phy/motion_save.c3");
        Assert::IsNotNull(f);
        Common_SeekRes(f, 8);
        C3Motion* m2 = 0;
        Assert::IsTrue(Motion_Load(&m2, f));
        Common_ClearRes(f);
        Assert::AreEqual<DWORD>(2, m2->dwKeyFrames); Assert::AreEqual<DWORD>(2, m2->lpKeyFrame[1].pos); Assert::AreEqual(4.0f, m2->lpKeyFrame[1].matrix[0]._42);
        Motion_Unload(&m2);

        p->lpMotion = 0;
        Phy_Unload(&p);
        Assert::IsNull(p);
        Motion_Unload(&m);
        Assert::IsNull(m);
    }
};
