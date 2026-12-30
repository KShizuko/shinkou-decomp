#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgItemInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgItemInfoProbe : CMsgItemInfo
{
    typedef CMsgItemInfo::MSG_Info Info;
};

static_assert(offsetof(MsgItemInfoProbe::Info, nData) == 0x18, "");
static_assert(offsetof(MsgItemInfoProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgItemInfoProbe::Info, id) == 0x4, "");
static_assert(offsetof(MsgItemInfoProbe::Info, dwType) == 0x8, "");
static_assert(offsetof(MsgItemInfoProbe::Info, usAmount) == 0xC, "");
static_assert(offsetof(MsgItemInfoProbe::Info, usAmountLimit) == 0xE, "");
static_assert(offsetof(MsgItemInfoProbe::Info, ucAction) == 0x10, "");
static_assert(offsetof(MsgItemInfoProbe::Info, ucStatus) == 0x11, "");
static_assert(offsetof(MsgItemInfoProbe::Info, ucPosition) == 0x12, "");
static_assert(offsetof(MsgItemInfoProbe::Info, ucGem1) == 0x13 && offsetof(MsgItemInfoProbe::Info, ucGem2) == 0x14, "");
static_assert(offsetof(MsgItemInfoProbe::Info, ucMagic1) == 0x15 && offsetof(MsgItemInfoProbe::Info, ucMagic2) == 0x16 && offsetof(MsgItemInfoProbe::Info, ucMagic3) == 0x17, "");
