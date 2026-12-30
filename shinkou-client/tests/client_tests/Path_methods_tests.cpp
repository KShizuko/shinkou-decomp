#include "stdafx.h"
#include "Path.h"
#include "CppUnitTest.h"
#include <cstddef>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(PathMethods)
{
public:
    TEST_METHOD(ConstructedPathIsEmptyWithTheDefaults)
    {
        CPath path;
        StepInfo info = {7, 9};
        Assert::AreEqual(0, path.GetStepAmount());
        Assert::AreEqual(-1, path.TestNextStep());
        Assert::IsFalse(path.GetNextStep(info) != 0);
        Assert::AreEqual(7, (int) info.cStepDir);
        Assert::AreEqual((int) _ASTAR_CLOSE, path.GetSearchMethod());
        Assert::AreEqual(15, path.GetData());
    }

    TEST_METHOD(StepsComeOutInOrderThenFalse)
    {
        CPath path;
        path.AddStep(3, 32);
        path.AddStep(13, 0);
        path.AddStep(-2, 1);
        Assert::AreEqual(3, path.GetStepAmount());
        Assert::AreEqual(3, path.TestNextStep());
        StepInfo info;
        Assert::IsTrue(path.GetNextStep(info) != 0);
        Assert::AreEqual(3, (int) info.cStepDir);
        Assert::AreEqual(32, (int) info.ucStepLength);
        Assert::AreEqual(2, path.GetStepAmount());
        Assert::AreEqual(5, path.TestNextStep());
        Assert::IsTrue(path.GetNextStep(info) != 0);
        Assert::AreEqual(13, (int) info.cStepDir);
        Assert::AreEqual(-2, path.TestNextStep());
        Assert::IsTrue(path.GetNextStep(info) != 0);
        Assert::AreEqual(-2, (int) info.cStepDir);
        Assert::IsFalse(path.GetNextStep(info) != 0);
        Assert::AreEqual(0, path.GetStepAmount());
    }

    TEST_METHOD(ClearStepAndTheFields)
    {
        CPath path;
        path.AddStep(1, 0); path.AddStep(2, 0);
        path.ClearStep();
        Assert::AreEqual(0, path.GetStepAmount());
        Assert::AreEqual(-1, path.TestNextStep());
        path.SetSearchMethod(_ASTAR_LEAVE);
        Assert::AreEqual((int) _ASTAR_LEAVE, path.GetSearchMethod());
        path.SetReachable(TRUE);
        Assert::IsTrue(path.IsReachable() != 0);
        path.SetPlayer(NULL);
    }
};
