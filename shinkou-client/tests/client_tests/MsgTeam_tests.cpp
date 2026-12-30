#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgTeam.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgTeamProbe : CMsgTeam
{
    typedef CMsgTeam::MSG_Info Info;
};

static_assert(sizeof(MsgTeamProbe::Info) == 0xC, "");
static_assert(offsetof(MsgTeamProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgTeamProbe::Info, unAction) == 0x4, "");
static_assert(offsetof(MsgTeamProbe::Info, idPlayer) == 0x8, "");
