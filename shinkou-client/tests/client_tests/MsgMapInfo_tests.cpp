#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgMapInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgMapInfoProbe : CMsgMapInfo
{
    typedef CMsgMapInfo::MSG_Info Info;
};

static_assert(sizeof(MsgMapInfoProbe::Info) == 0x10, "");
static_assert(offsetof(MsgMapInfoProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgMapInfoProbe::Info, idMap) == 0x4, "");
static_assert(offsetof(MsgMapInfoProbe::Info, idDoc) == 0x8, "");
static_assert(offsetof(MsgMapInfoProbe::Info, dwType) == 0xC, "");
