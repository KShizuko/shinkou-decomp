#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgNpc.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgNpcProbe : CMsgNpc
{
    typedef CMsgNpc::MSG_Info Info;
};

static_assert(sizeof(MsgNpcProbe::Info) == 0x10, "");
static_assert(offsetof(MsgNpcProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgNpcProbe::Info, id) == 0x4, "");
static_assert(offsetof(MsgNpcProbe::Info, dwData) == 0x8 && offsetof(MsgNpcProbe::Info, usPosX) == 0x8 && offsetof(MsgNpcProbe::Info, usPosY) == 0xA, "");
static_assert(offsetof(MsgNpcProbe::Info, usAction) == 0xC, "");
static_assert(offsetof(MsgNpcProbe::Info, usType) == 0xE, "");
