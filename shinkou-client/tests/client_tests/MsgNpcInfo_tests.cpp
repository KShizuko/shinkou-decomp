#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgNpcInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgNpcInfoProbe : CMsgNpcInfo
{
    typedef CMsgNpcInfo::MSG_Info Info;
};

static_assert(sizeof(MsgNpcInfoProbe::Info) == 0x14, "");
static_assert(offsetof(MsgNpcInfoProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgNpcInfoProbe::Info, id) == 0x4, "");
static_assert(offsetof(MsgNpcInfoProbe::Info, usCellX) == 0x8 && offsetof(MsgNpcInfoProbe::Info, usCellY) == 0xA, "");
static_assert(offsetof(MsgNpcInfoProbe::Info, usLook) == 0xC, "");
static_assert(offsetof(MsgNpcInfoProbe::Info, usType) == 0xE, "");
static_assert(offsetof(MsgNpcInfoProbe::Info, usSort) == 0x10, "");
static_assert(offsetof(MsgNpcInfoProbe::Info, szName) == 0x12, "");
