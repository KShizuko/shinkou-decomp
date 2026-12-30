#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgTime.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgTimeProbe : CMsgTime
{
    typedef CMsgTime::MSG_Info Info;
};

static_assert(sizeof(MsgTimeProbe::Info) == 0x6, "");
static_assert(offsetof(MsgTimeProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgTimeProbe::Info, ucHour) == 0x4, "");
