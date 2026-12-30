#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "Player.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(ClientPlayerHeader)
{
public:
    TEST_METHOD(SyndicateRankTable)
    {
        static const DWORD ranks[RANKAMOUNT] = { 100, 90, 0, 80, 70, 60, 50, 40, 30, 20, 10 };
        static const OBJID titles[RANKAMOUNT] = { 100079, 100080, 100021, 100120, 100122, 100121, 10593, 10594, 10595, 10596, 10597 };
        for (int i = 0; i < RANKAMOUNT; i++)
        {
            Assert::IsTrue(SYNDICATERANKINFOSET[i].dwRank == ranks[i]);
            Assert::IsTrue(SYNDICATERANKINFOSET[i].idTitle == titles[i]);
        }
    }
};
