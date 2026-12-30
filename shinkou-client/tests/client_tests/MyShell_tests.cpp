#include "stdafx.h"
#include "MyShell.h"
#include "CppUnitTest.h"
#include <cstddef>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(ClientMyShellHeaders)
{
public:
    TEST_METHOD(TheShellConstants)
    {
        Assert::IsTrue(_T("ini/GameSetup.Ini") == CString(g_strSetupIni));
        Assert::AreEqual(1003, (int) ON_MSG_1003);
    }
};
