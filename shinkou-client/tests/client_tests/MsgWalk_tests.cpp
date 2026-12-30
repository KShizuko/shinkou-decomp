#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgWalk.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgWalkProbe : CMsgWalk
{
    typedef CMsgWalk::MSG_Info Info;
};

static_assert(sizeof(MsgWalkProbe::Info) == 0xC, "");
static_assert(offsetof(MsgWalkProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgWalkProbe::Info, idUser) == 0x4, "");
static_assert(offsetof(MsgWalkProbe::Info, ucDir) == 0x8, "");
static_assert(offsetof(MsgWalkProbe::Info, ucRun) == 0x9, "");
