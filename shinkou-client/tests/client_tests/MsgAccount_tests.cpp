#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgAccount.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgAccountProbe : CMsgAccount
{
    typedef CMsgAccount::MSG_Info Info;
};

static_assert(sizeof(MsgAccountProbe::Info) == 0x34, "");
static_assert(offsetof(MsgAccountProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgAccountProbe::Info, szAccount) == 0x4, "");
static_assert(offsetof(MsgAccountProbe::Info, szPassword) == 0x14, "");
static_assert(offsetof(MsgAccountProbe::Info, szServer) == 0x24, "");
