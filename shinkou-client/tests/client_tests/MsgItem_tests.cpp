#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgItem.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgItemProbe : CMsgItem
{
    typedef CMsgItem::MSG_Info Info;
};

static_assert(sizeof(MsgItemProbe::Info) == 0x10, "");
static_assert(offsetof(MsgItemProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgItemProbe::Info, id) == 0x4, "");
static_assert(offsetof(MsgItemProbe::Info, dwData) == 0x8, "");
static_assert(offsetof(MsgItemProbe::Info, usPosY) == 0x8 && offsetof(MsgItemProbe::Info, usPosX) == 0xA, "");
static_assert(offsetof(MsgItemProbe::Info, usAction) == 0xC, "");
