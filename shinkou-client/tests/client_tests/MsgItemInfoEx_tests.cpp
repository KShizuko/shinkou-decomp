#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgItemInfoEx.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgItemInfoExProbe : CMsgItemInfoEx
{
    typedef CMsgItemInfoEx::MSG_Info Info;
};

static_assert(sizeof(MsgItemInfoExProbe::Info) == 0x28, "");
static_assert(offsetof(MsgItemInfoExProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgItemInfoExProbe::Info, id) == 0x4, "");
static_assert(offsetof(MsgItemInfoExProbe::Info, idOwner) == 0x8, "");
static_assert(offsetof(MsgItemInfoExProbe::Info, dwPrice) == 0xC, "");
static_assert(offsetof(MsgItemInfoExProbe::Info, dwType) == 0x10, "");
static_assert(offsetof(MsgItemInfoExProbe::Info, usAmount) == 0x14 && offsetof(MsgItemInfoExProbe::Info, usAmountLimit) == 0x16, "");
static_assert(offsetof(MsgItemInfoExProbe::Info, ucAction) == 0x18, "");
static_assert(offsetof(MsgItemInfoExProbe::Info, ucStatus) == 0x19 && offsetof(MsgItemInfoExProbe::Info, ucPosition) == 0x1A, "");
static_assert(offsetof(MsgItemInfoExProbe::Info, ucGem1) == 0x1B && offsetof(MsgItemInfoExProbe::Info, ucMagic3) == 0x1F, "");
static_assert(offsetof(MsgItemInfoExProbe::Info, nData) == 0x20 && offsetof(MsgItemInfoExProbe::Info, szBuf) == 0x24, "");
