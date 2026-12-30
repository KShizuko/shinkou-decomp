#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgFlushExp.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgFlushExpProbe : CMsgFlushExp
{
    typedef CMsgFlushExp::MSG_Info Info;
};

static_assert(sizeof(MsgFlushExpProbe::Info) == 0xC, "");
static_assert(offsetof(MsgFlushExpProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgFlushExpProbe::Info, dwExp) == 0x4, "");
static_assert(offsetof(MsgFlushExpProbe::Info, usType) == 0x8, "");
static_assert(offsetof(MsgFlushExpProbe::Info, ucAction) == 0xA, "");
