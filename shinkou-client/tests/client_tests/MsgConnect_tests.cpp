#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgConnect.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgConnectProbe : CMsgConnect
{
    typedef CMsgConnect::MSG_Info Info;
};

static_assert(sizeof(MsgConnectProbe::Info) == 0x1C, "");
static_assert(offsetof(MsgConnectProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgConnectProbe::Info, idAccount) == 0x4, "");
static_assert(offsetof(MsgConnectProbe::Info, dwData) == 0x8, "");
static_assert(offsetof(MsgConnectProbe::Info, szInfo) == 0xC, "");
static_assert(sizeof(MsgConnectProbe::Info::szInfo) == _MAX_NAMESIZE && _MAX_NAMESIZE == 16, "");
