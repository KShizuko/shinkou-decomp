#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgTick.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgTickProbe : CMsgTick
{
    typedef CMsgTick::MSG_Info Info;
};

static_assert(sizeof(MsgTickProbe::Info) == 0x10, "");
static_assert(offsetof(MsgTickProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgTickProbe::Info, idPlayer) == 0x4, "");
static_assert(offsetof(MsgTickProbe::Info, dwData) == 0x8, "");
static_assert(offsetof(MsgTickProbe::Info, dwChkData) == 0xC, "");
