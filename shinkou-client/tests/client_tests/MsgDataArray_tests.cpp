#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgDataArray.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgDataArrayProbe : CMsgDataArray
{
    typedef CMsgDataArray::MSG_Info Info;
};

static_assert(sizeof(MsgDataArrayProbe::Info) == 0xC, "");
static_assert(offsetof(MsgDataArrayProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgDataArrayProbe::Info, ucAction) == 0x4, "");
static_assert(offsetof(MsgDataArrayProbe::Info, ucAmount) == 0x5, "");
static_assert(offsetof(MsgDataArrayProbe::Info, dwLong) == 0x8 && offsetof(MsgDataArrayProbe::Info, ucChar) == 0x8 && offsetof(MsgDataArrayProbe::Info, usShort) == 0x8, "");
