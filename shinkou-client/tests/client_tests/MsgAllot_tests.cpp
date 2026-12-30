#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgAllot.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgAllotProbe : CMsgAllot
{
    typedef CMsgAllot::MSG_Info Info;
};

static_assert(sizeof(MsgAllotProbe::Info) == 0x8, "");
static_assert(offsetof(MsgAllotProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgAllotProbe::Info, ucForce) == 0x4, "");
static_assert(offsetof(MsgAllotProbe::Info, ucSpeed) == 0x5, "");
static_assert(offsetof(MsgAllotProbe::Info, ucHealth) == 0x6, "");
static_assert(offsetof(MsgAllotProbe::Info, ucSoul) == 0x7, "");
