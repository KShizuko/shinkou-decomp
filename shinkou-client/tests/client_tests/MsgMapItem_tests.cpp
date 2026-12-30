#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgMapItem.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgMapItemProbe : CMsgMapItem
{
    typedef CMsgMapItem::MSG_Info Info;
};

static_assert(sizeof(MsgMapItemProbe::Info) == 0x14, "");
static_assert(offsetof(MsgMapItemProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgMapItemProbe::Info, id) == 0x4, "");
static_assert(offsetof(MsgMapItemProbe::Info, idType) == 0x8 && offsetof(MsgMapItemProbe::Info, usLook) == 0x8, "");
static_assert(offsetof(MsgMapItemProbe::Info, usPosX) == 0xC && offsetof(MsgMapItemProbe::Info, usPosY) == 0xE, "");
static_assert(offsetof(MsgMapItemProbe::Info, usData) == 0x10, "");
static_assert(offsetof(MsgMapItemProbe::Info, ucAction) == 0x12, "");
static_assert(offsetof(MsgMapItemProbe::Info, szBuf) == 0x13, "");
