#include "stdafx.h"
#include "MyShell.h"
#include "MyShellDlg.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(ClientMyShellDlgTip)
{
public:
    TEST_METHOD(TheJobTestTakesTheClassAndTheHerosDigit)
    {
        Assert::IsTrue(ShellTipJobFits(21, 25) == TRUE);
        Assert::IsTrue(ShellTipJobFits(21, 21) == TRUE);
        Assert::IsTrue(ShellTipJobFits(25, 21) == FALSE);
        Assert::IsTrue(ShellTipJobFits(21, 31) == FALSE);
        Assert::IsTrue(ShellTipJobFits(191, 105) == TRUE);
        Assert::IsTrue(ShellTipJobFits(191, 95) == FALSE);
        Assert::IsTrue(ShellTipJobFits(195, 101) == FALSE);
        Assert::IsTrue(ShellTipJobFits(21, 1025) == TRUE);
    }
    TEST_METHOD(TheDescriptionBreaksAtTwentyBytes)
    {
        int n[10] = { 0 };
        Assert::IsTrue(ShellTipWrapDesc("", FALSE, n) == 0);
        Assert::IsTrue(ShellTipWrapDesc("abc", FALSE, n) == 1 && n[0] == 0 && n[1] == 3);
        Assert::IsTrue(ShellTipWrapDesc("01234567890123456789", FALSE, n) == 1 && n[1] == 20);
        Assert::IsTrue(ShellTipWrapDesc("01234567890123456789012", FALSE, n) == 2 && n[1] == 20 && n[2] == 23);
    }
    TEST_METHOD(AnOddByteCountBreaksBeforeTheByte)
    {
        int n[10] = { 0 };
        Assert::IsTrue(ShellTipWrapDesc("0123456789012345678\xB0\xA1", FALSE, n) == 2 && n[1] == 19 && n[2] == 21);
        Assert::IsTrue(ShellTipWrapDesc("\xB0\xA1" "012345678901234567" "z", FALSE, n) == 2 && n[1] == 20 && n[2] == 21);
    }
    TEST_METHOD(EnglishStepsBackToTheLastTilde)
    {
        int n[10] = { 0 };
        Assert::IsTrue(ShellTipWrapDesc("0123456789~12345678901234", TRUE, n) == 2 && n[1] == 11 && n[2] == 25);
        Assert::IsTrue(ShellTipWrapDesc("0123456789~12345678901234", FALSE, n) == 2 && n[1] == 20 && n[2] == 25);
    }
};
