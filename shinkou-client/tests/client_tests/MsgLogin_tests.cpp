#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgLogin.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgLoginProbe : CMsgLogin
{
    typedef CMsgLogin::MSG_Info Info;
};

static_assert(sizeof(MsgLoginProbe::Info) == 0x28, "");
static_assert(offsetof(MsgLoginProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgLoginProbe::Info, dwVersion) == 0x4 && offsetof(MsgLoginProbe::Info, szAccount) == 0x8 && offsetof(MsgLoginProbe::Info, szPassword) == 0x18, "");
