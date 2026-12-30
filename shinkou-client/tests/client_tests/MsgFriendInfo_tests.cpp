#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgFriendInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgFriendInfoProbe : CMsgFriendInfo
{
    typedef CMsgFriendInfo::MSG_Info Info;
};

static_assert(sizeof(MsgFriendInfoProbe::Info) == 0x2C, "");
static_assert(offsetof(MsgFriendInfoProbe::Info, idFriend) == 0x4, "");
static_assert(offsetof(MsgFriendInfoProbe::Info, dwLook) == 0x8, "");
static_assert(offsetof(MsgFriendInfoProbe::Info, ucLevel) == 0xF, "");
static_assert(offsetof(MsgFriendInfoProbe::Info, ucProfession) == 0x10, "");
static_assert(offsetof(MsgFriendInfoProbe::Info, sPk) == 0x12, "");
static_assert(offsetof(MsgFriendInfoProbe::Info, dwSynID_Rank) == 0x14, "");
static_assert(offsetof(MsgFriendInfoProbe::Info, szMate) == 0x18, "");
static_assert(offsetof(MsgFriendInfoProbe::Info, ucAction) == 0x28, "");
