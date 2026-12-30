#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgFriend.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgFriendProbe : CMsgFriend
{
    typedef CMsgFriend::MSG_Info Info;
};

static_assert(sizeof(MsgFriendProbe::Info) == 0x20, "");
static_assert(offsetof(MsgFriendProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgFriendProbe::Info, idFriend) == 0x4, "");
static_assert(offsetof(MsgFriendProbe::Info, dwLookFace) == 0x8, "");
static_assert(offsetof(MsgFriendProbe::Info, ucAction) == 0xC, "");
static_assert(offsetof(MsgFriendProbe::Info, ucOnlineFlag) == 0xD, "");
static_assert(offsetof(MsgFriendProbe::Info, ucLevel) == 0xE, "");
static_assert(offsetof(MsgFriendProbe::Info, szName) == 0x10 && offsetof(MsgFriendProbe::Info, idData) == 0x10, "");
