#include "stdafx.h"
#include "MyShell.h"
#include "DlgConfirm.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(ClientDlgConfirmHeader)
{
public:

    TEST_METHOD(AnEmptyTextTakesNoLine)
    {
        BOOL bLine[10] = { 0 };
        Assert::AreEqual(0, ConfirmSplitLines("", 0, bLine));
        Assert::AreEqual(3, ConfirmSplitLines("", 3, bLine));
    }
    TEST_METHOD(ATailUnderFiftyTakesALineAndNoMark)
    {
        BOOL bLine[10] = { 7, 7, 7, 7, 7, 7, 7, 7, 7, 7 };
        Assert::AreEqual(1, ConfirmSplitLines("short", 0, bLine));
        Assert::AreEqual(7, (int)bLine[1]);
    }
    TEST_METHOD(ExactlyFiftySingleBytesAreOneMarkedLineAndNoTail)
    {
        char sz[51];
        memset(sz, 'a', 50);
        sz[50] = 0;
        BOOL bLine[10] = { 0 };
        Assert::AreEqual(1, ConfirmSplitLines(sz, 0, bLine));
        Assert::AreEqual(1, (int)bLine[1]);
    }
    TEST_METHOD(AnOddDoubleByteCountMarksTheShortLine)
    {
        char sz[61];
        memset(sz, 'a', 60);
        sz[49] = (char)0xB0;
        sz[60] = 0;
        BOOL bLine[10] = { 7, 7, 7, 7, 7, 7, 7, 7, 7, 7 };
        Assert::AreEqual(2, ConfirmSplitLines(sz, 0, bLine));
        Assert::AreEqual(0, (int)bLine[1]);
        Assert::AreEqual(7, (int)bLine[2]);
    }
    TEST_METHOD(TheLinesGoOnFromTheCount)
    {
        BOOL bLine[10] = { 0 };
        Assert::AreEqual(3, ConfirmSplitLines("a", 2, bLine));
    }
};
