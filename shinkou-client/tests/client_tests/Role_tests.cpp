#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "Role.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(ClientRoleHeader)
{
public:

    TEST_METHOD(IdRanges)
    {
        Assert::IsTrue(CALLPETID_FIRST == 700001 && CALLPETID_LAST == 799999);
        Assert::IsTrue(MONSTERID_FIRST == 400001 && MONSTERID_LAST == 499999 && PETID_FIRST == 500001 && PETID_LAST == 599999);
        Assert::IsTrue(SYSNPCID_FIRST == 1 && SYSNPCID_LAST == 99999 && DYNANPCID_FIRST == 100001 && DYNANPCID_LAST == 199999);
        Assert::IsTrue(PLAYER_ID_FIRST == 1000000 && _IDMAX_NPC == 999999);
        Assert::IsTrue(_PLAYER_ID_MONSTER == 1 && _PLAYER_ID_PET == 2 && _PLAYER_ID_SYSNPC == 3 && _PLAYER_ID_DYNNPC == 4 && _PLAYER_ID_CALLPET == 5 && _PLAYER_ID_PLAYER == 6);
    }

    TEST_METHOD(CommandTableMatchesProcessCommand)
    {
        Assert::IsTrue(_COMMAND_WALK == 3 && _COMMAND_FLOAT == 30 && _COMMAND_INTONE == 23 && _COMMAND_SPATTACK == 12 && _COMMAND_APPROACH == 34);
        Assert::IsTrue(_CMDSTATUS_BEGIN == 0 && _CMDSTATUS_CONTINUE == 3 && _CMDSTATUS_ACCOMPLISH == 9);
        Assert::IsTrue(_ROLE_BOOTH_NPC == 14 && _ROLE_PLAYER == 11 && _ROLE_MONSTER == 13);
    }
};
