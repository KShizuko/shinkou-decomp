#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgMagicInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgMagicInfoProbe : CMsgMagicInfo
{
    typedef CMsgMagicInfo::MSG_Info Info;
};

static_assert(sizeof(MsgMagicInfoProbe::Info) == 0xC, "");
static_assert(offsetof(MsgMagicInfoProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgMagicInfoProbe::Info, dwExp) == 0x4, "");
static_assert(offsetof(MsgMagicInfoProbe::Info, usType) == 0x8, "");
static_assert(offsetof(MsgMagicInfoProbe::Info, usLevel) == 0xA, "");
