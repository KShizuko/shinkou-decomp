#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgNpcInfoEx.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgNpcInfoExProbe : CMsgNpcInfoEX
{
    typedef CMsgNpcInfoEX::MSG_Info Info;
};

static_assert(sizeof(MsgNpcInfoExProbe::Info) == 0x1C, "");
static_assert(offsetof(MsgNpcInfoExProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgNpcInfoExProbe::Info, id) == 0x4, "");
static_assert(offsetof(MsgNpcInfoExProbe::Info, dwMaxLife) == 0x8 && offsetof(MsgNpcInfoExProbe::Info, dwLife) == 0xC, "");
static_assert(offsetof(MsgNpcInfoExProbe::Info, usCellX) == 0x10 && offsetof(MsgNpcInfoExProbe::Info, usCellY) == 0x12, "");
static_assert(offsetof(MsgNpcInfoExProbe::Info, usLook) == 0x14, "");
static_assert(offsetof(MsgNpcInfoExProbe::Info, usType) == 0x16, "");
static_assert(offsetof(MsgNpcInfoExProbe::Info, usSort) == 0x18, "");
static_assert(offsetof(MsgNpcInfoExProbe::Info, szName) == 0x1A, "");
