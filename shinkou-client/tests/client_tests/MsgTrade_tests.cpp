#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgTrade.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgTradeProbe : CMsgTrade
{
    typedef CMsgTrade::MSG_Info Info;
};

static_assert(sizeof(MsgTradeProbe::Info) == 0xC, "");
static_assert(offsetof(MsgTradeProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgTradeProbe::Info, id) == 0x4 && offsetof(MsgTradeProbe::Info, dwData) == 0x4, "");
static_assert(offsetof(MsgTradeProbe::Info, usAction) == 0x8, "");
