#include "stdafx.h"
#include "AlphaMask.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <cstring>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(AlphaMaskMethods)
{
public:
    TEST_METHOD(LoadedBitsAnswerOpaqueAndTransparent)
    {
        BYTE data[3] = { 0x05, 0x01, 0x00 };
        CMySize size; size.iWidth = 8; size.iHeight = 2;
        CAlphaMask mask;
        Assert::IsTrue(mask.Load(size, data) != FALSE);
        CMyPos p;
        p.x = 0; p.y = 0; Assert::IsFalse(mask.IsTransparent(p) != FALSE);
        p.x = 1; p.y = 0; Assert::IsTrue(mask.IsTransparent(p) != FALSE);
        p.x = 2; p.y = 0; Assert::IsFalse(mask.IsTransparent(p) != FALSE);
        p.x = 7; p.y = 0; Assert::IsTrue(mask.IsTransparent(p) != FALSE);
        p.x = 0; p.y = 1; Assert::IsFalse(mask.IsTransparent(p) != FALSE);
        p.x = 1; p.y = 1; Assert::IsTrue(mask.IsTransparent(p) != FALSE);
    }

    TEST_METHOD(OutOfBoundsIsTransparent)
    {
        BYTE data[9]; memset(data, 0xFF, sizeof(data));
        CMySize size; size.iWidth = 8; size.iHeight = 8;
        CAlphaMask mask;
        Assert::IsTrue(mask.Load(size, data) != FALSE);
        CMyPos p;
        p.x = 3; p.y = 3; Assert::IsFalse(mask.IsTransparent(p) != FALSE);
        p.x = -1; p.y = 3; Assert::IsTrue(mask.IsTransparent(p) != FALSE);
        p.x = 3; p.y = -1; Assert::IsTrue(mask.IsTransparent(p) != FALSE);
        p.x = 8; p.y = 3; Assert::IsTrue(mask.IsTransparent(p) != FALSE);
        p.x = 3; p.y = 8; Assert::IsTrue(mask.IsTransparent(p) != FALSE);
    }

    TEST_METHOD(NullDataRefusedAndReloadReplaces)
    {
        CMySize size; size.iWidth = 4; size.iHeight = 1;
        CAlphaMask mask;
        Assert::IsFalse(mask.Load(size, (void*) NULL) != FALSE);
        BYTE a[1] = { 0x0F };
        Assert::IsTrue(mask.Load(size, a) != FALSE);
        CMyPos p; p.x = 3; p.y = 0;
        Assert::IsFalse(mask.IsTransparent(p) != FALSE);
        BYTE b[1] = { 0x00 };
        Assert::IsTrue(mask.Load(size, b) != FALSE);
        Assert::IsTrue(mask.IsTransparent(p) != FALSE);
    }
};
