#include "CppUnitTest.h"
#include <cstddef>
#include "d3dx8compat.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static const float EPS = 1e-5f;
static void Near(float expected, float actual, const wchar_t* what)
{
    Assert::IsTrue(fabsf(expected - actual) <= EPS, what);
}
static void NearV(float x, float y, float z, const D3DXVECTOR3& v, const wchar_t* what)
{
    Near(x, v.x, what); Near(y, v.y, what); Near(z, v.z, what);
}

TEST_CLASS(D3DXMatrices)
{
public:
    TEST_METHOD(IdentityAndIsIdentity)
    {
        D3DXMATRIX m;
        Assert::IsTrue(D3DXMatrixIdentity(&m) == &m);
        Assert::IsTrue(D3DXMatrixIsIdentity(&m));
        Near(1.0f, m._11, L"_11"); Near(0.0f, m._12, L"_12"); Near(1.0f, m._44, L"_44"); Near(0.0f, m._41, L"_41");
        m._43 = 2.0f;
        Assert::IsFalse(D3DXMatrixIsIdentity(&m));
    }

    TEST_METHOD(MultiplyIsRowVectorOrder)
    {
        D3DXMATRIX t, s, ts, st;
        D3DXMatrixTranslation(&t, 1.0f, 2.0f, 3.0f);
        D3DXMatrixScaling(&s, 2.0f, 2.0f, 2.0f);
        D3DXMatrixMultiply(&ts, &t, &s);
        D3DXMatrixMultiply(&st, &s, &t);
        Near(2.0f, ts._41, L"T*S _41"); Near(4.0f, ts._42, L"T*S _42"); Near(6.0f, ts._43, L"T*S _43"); Near(2.0f, ts._11, L"T*S _11");
        Near(1.0f, st._41, L"S*T _41"); Near(2.0f, st._11, L"S*T _11");
        D3DXMATRIX op = t * s;
        Assert::IsTrue(op == ts);
        t *= s;
        Assert::IsTrue(t == ts);
    }

    TEST_METHOD(MultiplyMayAliasItsOutput)
    {
        D3DXMATRIX a, b;
        D3DXMatrixTranslation(&a, 1.0f, 0.0f, 0.0f);
        D3DXMatrixTranslation(&b, 0.0f, 5.0f, 0.0f);
        D3DXMatrixMultiply(&a, &a, &b);
        Near(1.0f, a._41, L"_41"); Near(5.0f, a._42, L"_42");
    }

    TEST_METHOD(InverseOfTranslationAndSingular)
    {
        D3DXMATRIX t, inv;
        float det = 0.0f;
        D3DXMatrixTranslation(&t, 3.0f, -4.0f, 5.0f);
        Assert::IsTrue(D3DXMatrixInverse(&inv, &det, &t) == &inv);
        Near(1.0f, det, L"det");
        Near(-3.0f, inv._41, L"_41"); Near(4.0f, inv._42, L"_42"); Near(-5.0f, inv._43, L"_43"); Near(1.0f, inv._33, L"_33");
        D3DXMATRIX z; ZeroMemory(&z, sizeof(z));
        D3DXMATRIX untouched; D3DXMatrixIdentity(&untouched);
        Assert::IsNull(D3DXMatrixInverse(&untouched, NULL, &z));
        Assert::IsTrue(D3DXMatrixIsIdentity(&untouched));
        D3DXMatrixInverse(&t, NULL, &t);
        Near(-3.0f, t._41, L"in place");
    }

    TEST_METHOD(RotationsFollowD3DConventions)
    {
        D3DXMATRIX m; D3DXVECTOR3 v;
        const float q = D3DXToRadian(90.0f);
        D3DXMatrixRotationZ(&m, q); D3DXVec3TransformCoord(&v, &D3DXVECTOR3(1, 0, 0), &m);
        NearV(0, 1, 0, v, L"RotZ 90: x -> y");
        D3DXMatrixRotationX(&m, q); D3DXVec3TransformCoord(&v, &D3DXVECTOR3(0, 1, 0), &m);
        NearV(0, 0, 1, v, L"RotX 90: y -> z");
        D3DXMatrixRotationY(&m, q); D3DXVec3TransformCoord(&v, &D3DXVECTOR3(0, 0, 1), &m);
        NearV(1, 0, 0, v, L"RotY 90: z -> x");
        D3DXMATRIX a; D3DXMatrixRotationAxis(&a, &D3DXVECTOR3(0, 0, 2), q);
        D3DXMatrixRotationZ(&m, q);
        for (int i = 0; i < 16; i++) Near((&m._11)[i], (&a._11)[i], L"RotationAxis == RotationZ");
        D3DXQUATERNION qz(0.0f, 0.0f, sinf(q / 2), cosf(q / 2));
        D3DXMatrixRotationQuaternion(&a, &qz);
        for (int i = 0; i < 16; i++) Near((&m._11)[i], (&a._11)[i], L"RotationQuaternion == RotationZ");
    }

    TEST_METHOD(TranslationScalingFields)
    {
        D3DXMATRIX m;
        D3DXMatrixTranslation(&m, 1.0f, 2.0f, 3.0f);
        Near(1.0f, m._41, L""); Near(2.0f, m._42, L""); Near(3.0f, m._43, L""); Near(1.0f, m._11, L""); Near(1.0f, m._44, L"");
        D3DXMatrixScaling(&m, 2.0f, 3.0f, 4.0f);
        Near(2.0f, m._11, L""); Near(3.0f, m._22, L""); Near(4.0f, m._33, L""); Near(0.0f, m._41, L""); Near(1.0f, m._44, L"");
    }

    TEST_METHOD(LookAtLH)
    {
        D3DXMATRIX view; D3DXVECTOR3 v;
        D3DXVECTOR3 eye(0, 0, -5), at(0, 0, 0), up(0, 1, 0);
        D3DXMatrixLookAtLH(&view, &eye, &at, &up);
        D3DXVec3TransformCoord(&v, &eye, &view); NearV(0, 0, 0, v, L"eye -> origin");
        D3DXVec3TransformCoord(&v, &at, &view);  NearV(0, 0, 5, v, L"at -> +z (left-handed)");
        D3DXVec3TransformCoord(&v, &D3DXVECTOR3(1, 0, -5), &view); NearV(1, 0, 0, v, L"right stays right");
    }

    TEST_METHOD(PerspectiveFovLH)
    {
        D3DXMATRIX p;
        D3DXMatrixPerspectiveFovLH(&p, D3DXToRadian(90.0f), 1.0f, 1.0f, 100.0f);
        Near(1.0f, p._11, L"_11"); Near(1.0f, p._22, L"_22");
        Near(100.0f / 99.0f, p._33, L"_33"); Near(-100.0f / 99.0f, p._43, L"_43");
        Near(1.0f, p._34, L"_34"); Near(0.0f, p._44, L"_44");
        D3DXVECTOR3 v;
        D3DXVec3TransformCoord(&v, &D3DXVECTOR3(0, 0, 100), &p); Near(1.0f, v.z, L"far -> 1");
        D3DXVec3TransformCoord(&v, &D3DXVECTOR3(0, 0, 1), &p);   Near(0.0f, v.z, L"near -> 0");
    }

    TEST_METHOD(OrthoLH)
    {
        D3DXMATRIX o;
        D3DXMatrixOrthoLH(&o, 2.0f, 4.0f, 0.0f, 10.0f);
        Near(1.0f, o._11, L"2/w"); Near(0.5f, o._22, L"2/h"); Near(0.1f, o._33, L"1/(zf-zn)"); Near(0.0f, o._43, L"-zn/(zf-zn)"); Near(1.0f, o._44, L"");
    }

    TEST_METHOD(ShadowProjectsThroughPointLight)
    {
        D3DXMATRIX s; D3DXVECTOR3 v;
        D3DXVECTOR4 light(0.0f, 10.0f, 0.0f, 1.0f);
        D3DXPLANE ground(0.0f, 1.0f, 0.0f, 0.0f);
        D3DXMatrixShadow(&s, &light, &ground);
        D3DXVec3TransformCoord(&v, &D3DXVECTOR3(1, 5, 1), &s);
        NearV(2, 0, 2, v, L"shadow");
    }

    TEST_METHOD(TransposeAndOperators)
    {
        D3DXMATRIX m(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16), t;
        D3DXMatrixTranspose(&t, &m);
        Near(5.0f, t._12, L"_12 <- _21"); Near(13.0f, t._14, L"_14 <- _41");
        Near(7.0f, m(1, 2), L"operator()(row, col)");
        D3DXMATRIX twice = m * 2.0f;
        Near(32.0f, twice._44, L"scalar multiply");
        Assert::IsTrue(m != twice);
    }
};

TEST_CLASS(D3DXVectors)
{
public:
    TEST_METHOD(LengthDotCross)
    {
        D3DXVECTOR3 a(3, 4, 0), b(1, 0, 0), c(0, 1, 0), r;
        Near(5.0f, D3DXVec3Length(&a), L"length");
        Near(25.0f, D3DXVec3LengthSq(&a), L"length sq");
        Near(3.0f, D3DXVec3Dot(&a, &b), L"dot");
        D3DXVec3Cross(&r, &b, &c);
        NearV(0, 0, 1, r, L"x cross y = z");
        D3DXVec3Cross(&b, &b, &c);
        NearV(0, 0, 1, b, L"aliased cross");
    }

    TEST_METHOD(NormalizeIncludingZero)
    {
        D3DXVECTOR3 v(0, 3, 4), r;
        D3DXVec3Normalize(&r, &v);
        NearV(0, 0.6f, 0.8f, r, L"normalize");
        D3DXVec3Normalize(&v, &v);
        NearV(0, 0.6f, 0.8f, v, L"in place");
        D3DXVECTOR3 z(0, 0, 0);
        D3DXVec3Normalize(&r, &z);
        NearV(0, 0, 0, r, L"zero stays zero");
    }

    TEST_METHOD(LerpScaleAddSubtract)
    {
        D3DXVECTOR3 a(0, 0, 0), b(10, 20, 30), r;
        D3DXVec3Lerp(&r, &a, &b, 0.25f);   NearV(2.5f, 5.0f, 7.5f, r, L"lerp");
        D3DXVec3Scale(&r, &b, 0.5f);       NearV(5, 10, 15, r, L"scale");
        D3DXVec3Add(&r, &b, &b);           NearV(20, 40, 60, r, L"add");
        D3DXVec3Subtract(&r, &b, &D3DXVECTOR3(1, 1, 1)); NearV(9, 19, 29, r, L"subtract");
        D3DXVECTOR2 p(1, 2), q(3, 4), s;
        D3DXVec2Add(&s, &p, &q);           Near(4.0f, s.x, L"vec2 add x"); Near(6.0f, s.y, L"vec2 add y");
        D3DXVECTOR3 d = b - D3DXVECTOR3(1, 2, 3);
        NearV(9, 18, 27, d, L"operator-");
        NearV(-9, -18, -27, -d, L"unary -");
        NearV(18, 36, 54, 2.0f * d, L"scalar *");
    }

    TEST_METHOD(TransformCoordDividesByW)
    {
        D3DXMATRIX m; D3DXMatrixIdentity(&m);
        m._34 = 1.0f; m._44 = 0.0f;
        D3DXVECTOR3 v;
        D3DXVec3TransformCoord(&v, &D3DXVECTOR3(2, 4, 2), &m);
        NearV(1, 2, 1, v, L"perspective divide");
        D3DXMatrixTranslation(&m, 5, 6, 7);
        D3DXVec3TransformCoord(&v, &D3DXVECTOR3(1, 1, 1), &m);  NearV(6, 7, 8, v, L"coord");
        D3DXVec3TransformNormal(&v, &D3DXVECTOR3(1, 1, 1), &m); NearV(1, 1, 1, v, L"normal");
    }

    TEST_METHOD(ProjectToViewport)
    {
        D3DVIEWPORT9 vp = { 0, 0, 800, 600, 0.0f, 1.0f };
        D3DXMATRIX id; D3DXMatrixIdentity(&id);
        D3DXVECTOR3 v;
        D3DXVec3Project(&v, &D3DXVECTOR3(0, 0, 0.5f), &vp, &id, &id, &id);
        NearV(400, 300, 0.5f, v, L"centre");
        D3DXVec3Project(&v, &D3DXVECTOR3(1, 1, 0), &vp, NULL, NULL, NULL);
        Assert::AreEqual(800.0f, v.x, 2e-4f, L"top right x"); Assert::AreEqual(0.0f, v.y, 2e-4f, L"top right y"); Near(0, v.z, L"top right z");
        D3DVIEWPORT9 off = { 10, 20, 100, 50, 0.0f, 1.0f };
        D3DXVec3Project(&v, &D3DXVECTOR3(-1, -1, 1), &off, &id, &id, &id);
        NearV(10, 70, 1, v, L"bottom left of an offset viewport");
    }
};

TEST_CLASS(D3DXPlanesColorsAngles)
{
public:
    TEST_METHOD(PlaneFromPointNormalAndDots)
    {
        D3DXPLANE p;
        D3DXPlaneFromPointNormal(&p, &D3DXVECTOR3(0, 5, 0), &D3DXVECTOR3(0, 1, 0));
        Near(0.0f, p.a, L"a"); Near(1.0f, p.b, L"b"); Near(0.0f, p.c, L"c"); Near(-5.0f, p.d, L"d = -n.p");
        Near(3.0f, D3DXPlaneDotCoord(&p, &D3DXVECTOR3(9, 8, 7)), L"signed distance");
        Near(2.0f, D3DXPlaneDotNormal(&p, &D3DXVECTOR3(0, 2, 0)), L"normal dot");
        Near(-3.0f, D3DXPlaneDot(&p, &D3DXVECTOR4(0, 2, 0, 1)), L"plane dot");
    }

    TEST_METHOD(PlaneIntersectLine)
    {
        D3DXPLANE p; D3DXVECTOR3 r;
        D3DXPlaneFromPointNormal(&p, &D3DXVECTOR3(0, 5, 0), &D3DXVECTOR3(0, 1, 0));
        Assert::IsTrue(D3DXPlaneIntersectLine(&r, &p, &D3DXVECTOR3(1, 0, 1), &D3DXVECTOR3(1, 10, 1)) == &r);
        NearV(1, 5, 1, r, L"hit");
        Assert::IsNull(D3DXPlaneIntersectLine(&r, &p, &D3DXVECTOR3(0, 0, 0), &D3DXVECTOR3(1, 0, 0)));
    }

    TEST_METHOD(ColorPacking)
    {
        D3DXCOLOR c(0x80FF0000);
        Near(1.0f, c.r, L"r"); Near(0.0f, c.g, L"g"); Near(0.0f, c.b, L"b"); Near(128.0f / 255.0f, c.a, L"a");
        Assert::AreEqual<unsigned long>(0x80FF0000, (DWORD) c);
        D3DXCOLOR over(2.0f, -1.0f, 0.5f, 1.0f);
        Assert::AreEqual<unsigned long>(0xFFFF0080, (DWORD) over);
    }

    TEST_METHOD(Angles)
    {
        Near(3.141592654f, D3DXToRadian(180.0f), L"pi");
        Near(45.0f, D3DXToDegree(D3DX_PI / 4), L"45");
        Near(3.141592654f, D3DX_PI, L"D3DX_PI");
    }

    TEST_METHOD(BoxBoundProbe)
    {
        D3DXVECTOR3 lo(-10.0f, 0.0f, -10.0f), hi(10.0f, 5.0f, 10.0f);
        D3DXVECTOR3 from(0.0f, -1000.0f, 0.0f), down(0.0f, 1.0f, 0.0f), aside(0.0f, 1.0f, 0.5f), away(0.0f, -1.0f, 0.0f);
        Assert::IsTrue(D3DXBoxBoundProbe(&lo, &hi, &from, &down) == TRUE, L"straight down");
        Assert::IsTrue(D3DXBoxBoundProbe(&lo, &hi, &from, &aside) == FALSE, L"past the box");
        Assert::IsTrue(D3DXBoxBoundProbe(&lo, &hi, &from, &away) == FALSE, L"behind the origin");
        D3DXVECTOR3 inside(0.0f, 2.0f, -50.0f), alongZ(0.0f, 0.0f, 1.0f);
        Assert::IsTrue(D3DXBoxBoundProbe(&lo, &hi, &inside, &alongZ) == TRUE, L"axis-parallel through the slab");
    }

    TEST_METHOD(BoxBoundProbeEdges)
    {
        D3DXVECTOR3 lo(-10.0f, 0.0f, -10.0f), hi(10.0f, 5.0f, 10.0f);
        D3DXVECTOR3 within(1.0f, 2.0f, 3.0f), any(0.0f, 0.0f, 0.0f), nan(std::numeric_limits<float>::quiet_NaN(), 1.0f, 0.0f);
        Assert::IsTrue(D3DXBoxBoundProbe(&lo, &hi, &within, &any) == TRUE, L"an origin within is a hit whatever the direction");
        Assert::IsTrue(D3DXBoxBoundProbe(&lo, &hi, &within, &nan) == TRUE, L"the direction is not read then");
        D3DXVECTOR3 point(3.0f, 3.0f, 3.0f), above(3.0f, 100.0f, 3.0f), down(0.0f, -1.0f, 0.0f);
        Assert::IsTrue(D3DXBoxBoundProbe(&point, &point, &above, &down) == FALSE, L"equal corners are never hit");
        Assert::IsTrue(D3DXBoxBoundProbe(&point, &point, &point, &down) == FALSE, L"not even from inside");
        D3DXVECTOR3 beside(20.0f, 2.0f, 0.0f), alongZ(0.0f, 0.0f, 1.0f), toBox(-1.0f, 0.0f, 0.0f), offBox(-1.0f, 1.0f, 0.0f);
        Assert::IsTrue(D3DXBoxBoundProbe(&lo, &hi, &beside, &alongZ) == FALSE, L"parallel beside the box");
        Assert::IsTrue(D3DXBoxBoundProbe(&lo, &hi, &beside, &toBox) == TRUE, L"onto the x = 10 face");
        Assert::IsTrue(D3DXBoxBoundProbe(&lo, &hi, &beside, &offBox) == FALSE, L"reaches x = 10 at y = 12, above the box");
        D3DXVECTOR3 edge(20.0f, 5.0f, 10.0f);
        Assert::IsTrue(D3DXBoxBoundProbe(&lo, &hi, &edge, &toBox) == TRUE, L"along the top edge");
        D3DXVECTOR3 nanDir(std::numeric_limits<float>::quiet_NaN(), 0.0f, 0.0f);
        Assert::IsTrue(D3DXBoxBoundProbe(&lo, &hi, &beside, &nanDir) == FALSE, L"t is never above -1");
    }
};

TEST_CLASS(D3DXTextureRequirements)
{
    static D3DCAPS9 Caps(DWORD textureCaps, DWORD maxW = 2048, DWORD maxH = 2048, DWORD ratio = 0)
    {
        D3DCAPS9 c;
        ZeroMemory(&c, sizeof(c));
        c.TextureCaps = textureCaps;
        c.MaxTextureWidth = maxW;
        c.MaxTextureHeight = maxH;
        c.MaxTextureAspectRatio = ratio;
        return c;
    }
    static void Check(const D3DCAPS9& c, UINT w, UINT h, UINT levels, D3DFORMAT f, D3DPOOL pool, UINT ew, UINT eh, UINT el, const wchar_t* what)
    {
        ShinkouD3DX::CheckTextureRequirements(c, &w, &h, &levels, f, pool);
        Assert::AreEqual(ew, w, what);
        Assert::AreEqual(eh, h, what);
        Assert::AreEqual(el, levels, what);
    }
public:
    TEST_METHOD(PowerOfTwoOnlyWhenTheCapsSayPow2)
    {
        Check(Caps(D3DPTEXTURECAPS_MIPMAP), 100, 60, 1, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, 100, 60, 1, L"no POW2");
        Check(Caps(D3DPTEXTURECAPS_MIPMAP | D3DPTEXTURECAPS_POW2), 100, 60, 1, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, 128, 64, 1, L"POW2");
        Check(Caps(D3DPTEXTURECAPS_POW2 | D3DPTEXTURECAPS_NONPOW2CONDITIONAL), 100, 60, 1, D3DFMT_X8R8G8B8, D3DPOOL_MANAGED, 128, 64, 1,
              L"POW2 with NONPOW2CONDITIONAL still rounds");
    }

    TEST_METHOD(MaxSizeAndAspectRatio)
    {
        Check(Caps(D3DPTEXTURECAPS_MIPMAP, 256, 256), 300, 100, 1, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, 256, 100, 1, L"max width");
        Check(Caps(D3DPTEXTURECAPS_SQUAREONLY), 64, 16, 1, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, 16, 16, 1, L"square only");
        Check(Caps(0, 2048, 2048, 2), 64, 16, 1, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, 32, 16, 1, L"aspect ratio 2");
        Check(Caps(0, 256, 256), 300, 100, 1, D3DFMT_A8R8G8B8, D3DPOOL_SCRATCH, 300, 100, 1, L"scratch ignores the caps");
    }

    TEST_METHOD(DxtToMultiplesOfFour)
    {
        Check(Caps(D3DPTEXTURECAPS_MIPMAP), 6, 2, 1, D3DFMT_DXT3, D3DPOOL_MANAGED, 8, 4, 1, L"managed");
        Check(Caps(0), 6, 2, 1, D3DFMT_DXT1, D3DPOOL_SCRATCH, 8, 4, 1, L"scratch");
        Check(Caps(D3DPTEXTURECAPS_MIPMAP), 6, 2, 1, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, 6, 2, 1, L"not DXT");
    }

    TEST_METHOD(MipLevels)
    {
        Check(Caps(D3DPTEXTURECAPS_MIPMAP), 128, 64, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, 128, 64, 8, L"0 is the full chain");
        Check(Caps(D3DPTEXTURECAPS_MIPMAP), 128, 64, D3DX_DEFAULT, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, 128, 64, 8, L"DEFAULT too");
        Check(Caps(D3DPTEXTURECAPS_MIPMAP), 128, 64, 3, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, 128, 64, 3, L"as asked");
        Check(Caps(0), 128, 64, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, 128, 64, 1, L"no MIPMAP cap");
        Check(Caps(D3DPTEXTURECAPS_MIPMAP | D3DPTEXTURECAPS_NONPOW2CONDITIONAL), 100, 64, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, 100, 64, 1,
              L"conditional, not a power of two");
        Check(Caps(D3DPTEXTURECAPS_MIPMAP | D3DPTEXTURECAPS_NONPOW2CONDITIONAL), 128, 64, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, 128, 64, 8,
              L"conditional, powers of two");
        Check(Caps(0), 100, 64, 0, D3DFMT_A8R8G8B8, D3DPOOL_SCRATCH, 100, 64, 7, L"scratch builds the chain regardless");
    }

    TEST_METHOD(DefaultSizes)
    {
        Check(Caps(D3DPTEXTURECAPS_MIPMAP), D3DX_DEFAULT, D3DX_DEFAULT, 1, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, 256, 256, 1, L"both");
        Check(Caps(D3DPTEXTURECAPS_MIPMAP), D3DX_DEFAULT, 32, 1, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, 32, 32, 1, L"width");
        Check(Caps(D3DPTEXTURECAPS_MIPMAP), 0, 0, 1, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, 1, 1, 1, L"zero");
    }
};

TEST_CLASS(D3DXAwkwardInputs)
{
public:
    TEST_METHOD(NormalizeZeroesBelowTwoToTheMinus46)
    {
        D3DXVECTOR3 v(7, 7, 7);
        D3DXVec3Normalize(&v, &D3DXVECTOR3(0, 0, 0));
        Assert::AreEqual(0.0f, v.x); Assert::AreEqual(0.0f, v.y); Assert::AreEqual(0.0f, v.z);
        D3DXVec3Normalize(&v, &D3DXVECTOR3(1e-8f, 0, 0));
        Assert::AreEqual(0.0f, v.x); Assert::AreEqual(0.0f, v.y); Assert::AreEqual(0.0f, v.z);
        D3DXVec3Normalize(&v, &D3DXVECTOR3(1e-7f, 1e-7f, 0));
        Assert::AreEqual(0.70710678f, v.x, 2e-6f); Assert::AreEqual(0.70710678f, v.y, 2e-6f); Assert::AreEqual(0.0f, v.z);
    }

    TEST_METHOD(NormalizeGivesUnitLength)
    {
        D3DXVECTOR3 v;
        Assert::IsTrue(D3DXVec3Normalize(&v, &D3DXVECTOR3(3.0f, -4.0f, 12.0f)) == &v);
        Assert::AreEqual(3.0f / 13.0f, v.x, 2e-6f); Assert::AreEqual(-4.0f / 13.0f, v.y, 2e-6f); Assert::AreEqual(12.0f / 13.0f, v.z, 2e-6f);
        D3DXVECTOR3 a(0, 5, 0);
        D3DXVec3Normalize(&a, &a);
        Assert::AreEqual(1.0f, a.y, 2e-6f); Assert::AreEqual(0.0f, a.x);
        volatile float zero = 0.0f;
        D3DXVec3Normalize(&v, &D3DXVECTOR3(zero / zero, 0, 0));
        Assert::IsTrue(v.x != v.x);
    }

    TEST_METHOD(InverseOfASingularOrNaNMatrixWritesNothing)
    {
        D3DXMATRIX m, out;
        memset(&m, 0, sizeof(m));
        for (int i = 0; i < 16; i++) (&out._11)[i] = 9.0f;
        float det = 123.0f;
        Assert::IsNull(D3DXMatrixInverse(&out, &det, &m));
        Assert::AreEqual(123.0f, det, L"the determinant is stored after the branch");
        for (int i = 0; i < 16; i++) Assert::AreEqual(9.0f, (&out._11)[i]);
        volatile float zero = 0.0f;
        D3DXMatrixIdentity(&m);
        m._22 = zero / zero;
        Assert::IsNull(D3DXMatrixInverse(&out, &det, &m), L"unordered leaves too");
        Assert::AreEqual(123.0f, det);
        for (int i = 0; i < 16; i++) Assert::AreEqual(9.0f, (&out._11)[i]);
        D3DXMatrixIdentity(&m); m._11 = 2.0f;
        Assert::IsTrue(D3DXMatrixInverse(&out, &det, &m) == &out);
        Assert::AreEqual(2.0f, det, 1e-6f); Assert::AreEqual(0.5f, out._11, 1e-6f);
    }

    TEST_METHOD(InverseOfAGeneralMatrix)
    {
        D3DXMATRIX m, inv, prod;
        const float v[16] = { 2, 0.5f, -1, 0,  1, 3, 0.25f, 0,  -0.5f, 1, 4, 0,  10, -20, 30, 1 };
        for (int i = 0; i < 16; i++) (&m._11)[i] = v[i];
        float det = 0;
        Assert::IsTrue(D3DXMatrixInverse(&inv, &det, &m) == &inv);
        Assert::AreEqual(18.9375f, det, 1e-4f);
        D3DXMatrixMultiply(&prod, &m, &inv);
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 4; c++)
                Assert::AreEqual(r == c ? 1.0f : 0.0f, (&prod._11)[r * 4 + c], 2e-5f);
        D3DXMATRIX same = m;
        D3DXMatrixInverse(&same, NULL, &same);
        for (int i = 0; i < 16; i++) Assert::AreEqual((&inv._11)[i], (&same._11)[i]);
        D3DXMATRIX d; D3DXMatrixScaling(&d, 2, 4, 8);
        D3DXMatrixInverse(&inv, &det, &d);
        Assert::AreEqual(64.0f, det, 1e-4f);
        Assert::AreEqual(0.5f, inv._11, 1e-6f); Assert::AreEqual(0.125f, inv._33, 1e-6f); Assert::AreEqual(1.0f, inv._44, 1e-6f);
    }

    TEST_METHOD(ShadowNormalisesThePlaneAndSkipsAZeroNormal)
    {
        D3DXPLANE p; p.a = 0; p.b = 2; p.c = 0; p.d = 0;
        D3DXVECTOR4 l(1, 2, 0, 0);
        D3DXMATRIX m;
        Assert::IsTrue(D3DXMatrixShadow(&m, &l, &p) == &m);
        const float e[16] = { 2, 0, 0, 0,  -1, 0, 0, 0,  0, 0, 2, 0,  0, 0, 0, 2 };
        for (int i = 0; i < 16; i++) Assert::AreEqual(e[i], (&m._11)[i], 4e-6f);
        D3DXVECTOR3 v;
        D3DXVec3TransformCoord(&v, &D3DXVECTOR3(3, 5, 7), &m);
        Assert::AreEqual(0.5f, v.x, 1e-5f); Assert::AreEqual(0.0f, v.y, 1e-5f); Assert::AreEqual(7.0f, v.z, 1e-5f);
        D3DXPLANE z; z.a = 0; z.b = 0; z.c = 0; z.d = 5;
        for (int i = 0; i < 16; i++) (&m._11)[i] = 9.0f;
        D3DXMatrixShadow(&m, &l, &z);
        for (int i = 0; i < 16; i++) Assert::AreEqual(0.0f, (&m._11)[i]);
    }

    TEST_METHOD(RotationXAndYOverEveryQuadrant)
    {
        for (int d = -720; d <= 720; d += 7)
        {
            const float a = (float) d * 0.0174532925f;
            const float c = (float) cos((double) a), s = (float) sin((double) a);
            D3DXMATRIX m;
            Assert::IsTrue(D3DXMatrixRotationX(&m, a) == &m);
            const float ex[16] = { 1, 0, 0, 0,  0, c, s, 0,  0, -s, c, 0,  0, 0, 0, 1 };
            for (int i = 0; i < 16; i++) Assert::AreEqual(ex[i], (&m._11)[i], 2e-6f);
            Assert::IsTrue(D3DXMatrixRotationY(&m, a) == &m);
            const float ey[16] = { c, 0, -s, 0,  0, 1, 0, 0,  s, 0, c, 0,  0, 0, 0, 1 };
            for (int i = 0; i < 16; i++) Assert::AreEqual(ey[i], (&m._11)[i], 2e-6f);
        }
    }

    TEST_METHOD(RotationZAndAxis)
    {
        const float a = 0.7f;
        const float c = (float) cos((double) a), s = (float) sin((double) a);
        D3DXMATRIX m;
        Assert::IsTrue(D3DXMatrixRotationZ(&m, a) == &m);
        const float ez[16] = { c, s, 0, 0,  -s, c, 0, 0,  0, 0, 1, 0,  0, 0, 0, 1 };
        for (int i = 0; i < 16; i++) Assert::AreEqual(ez[i], (&m._11)[i], 1e-6f);
        D3DXVECTOR3 axis(2, -4, 4);
        const float x = 1.0f / 3, y = -2.0f / 3, z = 2.0f / 3, t = 1 - c;
        Assert::IsTrue(D3DXMatrixRotationAxis(&m, &axis, a) == &m);
        const float ea[16] = { x * x * t + c, x * y * t + z * s, x * z * t - y * s, 0,
                               x * y * t - z * s, y * y * t + c, y * z * t + x * s, 0,
                               x * z * t + y * s, y * z * t - x * s, z * z * t + c, 0,
                               0, 0, 0, 1 };
        for (int i = 0; i < 16; i++) Assert::AreEqual(ea[i], (&m._11)[i], 2e-6f);
        D3DXMATRIX r;
        D3DXMatrixRotationAxis(&m, &D3DXVECTOR3(0, 0, 1), a); D3DXMatrixRotationZ(&r, a);
        for (int i = 0; i < 16; i++) Assert::AreEqual((&r._11)[i], (&m._11)[i], 2e-6f);
        D3DXMatrixRotationAxis(&m, &D3DXVECTOR3(1, 0, 0), a); D3DXMatrixRotationX(&r, a);
        for (int i = 0; i < 16; i++) Assert::AreEqual((&r._11)[i], (&m._11)[i], 2e-6f);
        D3DXMatrixRotationAxis(&m, &D3DXVECTOR3(0, 1, 0), a); D3DXMatrixRotationY(&r, a);
        for (int i = 0; i < 16; i++) Assert::AreEqual((&r._11)[i], (&m._11)[i], 2e-6f);
        D3DXMatrixRotationAxis(&m, &D3DXVECTOR3(0, 0, 0), a);
        const float e0[16] = { c, 0, 0, 0,  0, c, 0, 0,  0, 0, c, 0,  0, 0, 0, 1 };
        for (int i = 0; i < 16; i++) Assert::AreEqual(e0[i], (&m._11)[i], 1e-6f);
        D3DXMatrixRotationAxis(&m, &D3DXVECTOR3(1e-7f, 0, 0), a);
        for (int i = 0; i < 16; i++) Assert::AreEqual(e0[i], (&m._11)[i], 1e-6f);
    }

    TEST_METHOD(LookAtPerspectiveAndPlane)
    {
        D3DXVECTOR3 eye(1, 2, 3), at(4, 6, 15), up(0, 1, 0);
        D3DXMATRIX m;
        Assert::IsTrue(D3DXMatrixLookAtLH(&m, &eye, &at, &up) == &m);
        const float zx = 3.0f / 13, zy = 4.0f / 13, zz = 12.0f / 13;
        const float l = (float) sqrt(153.0);
        const float xx = 12 / l, xz = -3 / l;
        const float yx = zy * xz, yy = zz * xx - zx * xz, yz = -zy * xx;
        const float e[16] = { xx, yx, zx, 0,   0, yy, zy, 0,   xz, yz, zz, 0,
                              -(xx * 1 + xz * 3), -(yx * 1 + yy * 2 + yz * 3), -(zx * 1 + zy * 2 + zz * 3), 1 };
        for (int i = 0; i < 16; i++) Assert::AreEqual(e[i], (&m._11)[i], 4e-6f);
        D3DXVECTOR3 v;
        D3DXVec3TransformCoord(&v, &at, &m);
        Assert::AreEqual(0.0f, v.x, 1e-5f); Assert::AreEqual(0.0f, v.y, 1e-5f); Assert::AreEqual(13.0f, v.z, 2e-5f);
#ifdef NDEBUG
        D3DXMatrixLookAtLH(&m, &eye, &eye, &up);
        for (int i = 0; i < 15; i++) Assert::AreEqual(0.0f, (&m._11)[i]);
        Assert::AreEqual(1.0f, m._44);
#endif

        const float fov = 0.9f, asp = 4.0f / 3, zn = 10, zf = 10000;
        Assert::IsTrue(D3DXMatrixPerspectiveFovLH(&m, fov, asp, zn, zf) == &m);
        const double cot = cos(0.45) / sin(0.45), q = 10000.0 / 9990.0;
        const float p[16] = { (float) (cot / asp), 0, 0, 0,  0, (float) cot, 0, 0,  0, 0, (float) q, 1,  0, 0, (float) (-q * zn), 0 };
        for (int i = 0; i < 16; i++) Assert::AreEqual(p[i], (&m._11)[i], 2e-6f);

        D3DXPLANE pl;
        Assert::IsTrue(D3DXPlaneFromPointNormal(&pl, &D3DXVECTOR3(1, 2, 3), &D3DXVECTOR3(4, -5, 6)) == &pl);
        Assert::AreEqual(4.0f, pl.a); Assert::AreEqual(-5.0f, pl.b); Assert::AreEqual(6.0f, pl.c); Assert::AreEqual(-12.0f, pl.d);
    }

    TEST_METHOD(OrthoFields)
    {
        D3DXMATRIX o;
        Assert::IsTrue(D3DXMatrixOrthoLH(&o, 800.0f, 600.0f, 10.0f, 10010.0f) == &o);
        const float e[16] = { 2.0f / 800, 0, 0, 0,  0, 2.0f / 600, 0, 0,  0, 0, 1.0f / 10000, 0,  0, 0, -10.0f / 10000, 1 };
        for (int i = 0; i < 16; i++) Assert::AreEqual(e[i], (&o._11)[i], 1e-9f);
    }

    TEST_METHOD(TransformCoordDividesInPlaceToo)
    {
        D3DXMATRIX m; D3DXMatrixIdentity(&m);
        m._41 = 10.0f; m._42 = 20.0f; m._43 = 30.0f;
        D3DXVECTOR3 v;
        D3DXVec3TransformCoord(&v, &D3DXVECTOR3(1, 2, 3), &m);
        Assert::AreEqual(11.0f, v.x, 2e-6f); Assert::AreEqual(22.0f, v.y, 4e-6f); Assert::AreEqual(33.0f, v.z, 4e-6f);
        m._44 = 0.0f;
        D3DXVec3TransformCoord(&v, &D3DXVECTOR3(1, 2, 3), &m);
        Assert::IsTrue(!_finite(v.x) && !_finite(v.y) && !_finite(v.z));
        m._44 = 2.0f;
        D3DXVECTOR3 a(1, 2, 3);
        D3DXVec3TransformCoord(&a, &a, &m);
        Assert::AreEqual(5.5f, a.x, 2e-6f); Assert::AreEqual(16.5f, a.z, 4e-6f);
    }

    TEST_METHOD(MultiplyOfGeneralMatrices)
    {
        D3DXMATRIX a, b, out;
        for (int i = 0; i < 16; i++) { (&a._11)[i] = 1.0f + i * 0.37f; (&b._11)[i] = 5.0f / (i + 3) - i * 1.1f; }
        Assert::IsTrue(D3DXMatrixMultiply(&out, &a, &b) == &out);
        for (int row = 0; row < 4; row++)
            for (int c = 0; c < 4; c++)
            {
                double e = 0;
                for (int k = 0; k < 4; k++) e += (double) (&a._11)[row * 4 + k] * (&b._11)[k * 4 + c];
                Assert::AreEqual((float) e, (&out._11)[row * 4 + c], 1e-4f);
            }
        D3DXMATRIX keep = a;
        D3DXMatrixMultiply(&a, &a, &b);
        for (int i = 0; i < 16; i++) Assert::AreEqual((&out._11)[i], (&a._11)[i]);
        D3DXMatrixMultiply(&b, &keep, &b);
        for (int i = 0; i < 16; i++) Assert::AreEqual((&out._11)[i], (&b._11)[i]);
    }

    TEST_METHOD(PlaneIntersectLineTestsTheDifferenceOfTwoDots)
    {
        D3DXPLANE p; p.a = 0; p.b = 1; p.c = 0; p.d = -2;
        D3DXVECTOR3 out(9, 9, 9);
        Assert::IsTrue(D3DXPlaneIntersectLine(&out, &p, &D3DXVECTOR3(1, 0, 3), &D3DXVECTOR3(1, 4, 3)) == &out);
        Assert::AreEqual(1.0f, out.x, 2e-6f); Assert::AreEqual(2.0f, out.y, 4e-6f); Assert::AreEqual(3.0f, out.z, 4e-6f);
        out = D3DXVECTOR3(9, 9, 9);
        Assert::IsNull(D3DXPlaneIntersectLine(&out, &p, &D3DXVECTOR3(0, 1, 0), &D3DXVECTOR3(5, 1, 7)));
        Assert::AreEqual(9.0f, out.x);
        D3DXPLANE q; q.a = 1; q.b = 1; q.c = 0; q.d = 0;
        Assert::IsNull(D3DXPlaneIntersectLine(&out, &q, &D3DXVECTOR3(1e8f, 1, 0), &D3DXVECTOR3(1e8f, 2, 0)));
        Assert::AreEqual(9.0f, out.x);
        volatile float zero = 0.0f;
        q.a = zero / zero;
        Assert::IsNull(D3DXPlaneIntersectLine(&out, &q, &D3DXVECTOR3(0, 0, 0), &D3DXVECTOR3(1, 1, 1)));
        Assert::AreEqual(9.0f, out.x);
    }

    TEST_METHOD(ProjectWithoutAViewportReturnsTheTransformedPoint)
    {
        D3DXMATRIX t; D3DXMatrixTranslation(&t, 1, 2, 3);
        D3DXVECTOR3 v;
        Assert::IsTrue(D3DXVec3Project(&v, &D3DXVECTOR3(1, 1, 1), NULL, NULL, NULL, &t) == &v);
        Assert::AreEqual(2.0f, v.x, 2e-6f); Assert::AreEqual(3.0f, v.y, 2e-6f); Assert::AreEqual(4.0f, v.z, 2e-6f);
        D3DXMATRIX s; D3DXMatrixScaling(&s, 2, 2, 2);
        D3DXVec3Project(&v, &D3DXVECTOR3(1, 1, 1), NULL, &s, NULL, &t);
        Assert::AreEqual(4.0f, v.x, 4e-6f); Assert::AreEqual(8.0f, v.z, 8e-6f);
    }
};