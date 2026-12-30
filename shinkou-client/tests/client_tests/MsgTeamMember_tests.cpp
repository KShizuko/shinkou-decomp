#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgTeamMember.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgTeamMemberProbe : CMsgTeamMember
{
    typedef CMsgTeamMember::MSG_Info Info;
    typedef CMsgTeamMember::MsgTeamMemberInfo Member;
};

static_assert(sizeof(MsgTeamMemberProbe::Member) == 0x1C, "");
static_assert(offsetof(MsgTeamMemberProbe::Member, szName) == 0x0, "");
static_assert(offsetof(MsgTeamMemberProbe::Member, id) == 0x10, "");
static_assert(offsetof(MsgTeamMemberProbe::Member, dwFace) == 0x14, "");
static_assert(offsetof(MsgTeamMemberProbe::Member, usMaxHp) == 0x18, "");
static_assert(offsetof(MsgTeamMemberProbe::Member, usHp) == 0x1A, "");
static_assert(sizeof(MsgTeamMemberProbe::Info) == 0x94, "");
static_assert(offsetof(MsgTeamMemberProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgTeamMemberProbe::Info, ucAction) == 0x4, "");
static_assert(offsetof(MsgTeamMemberProbe::Info, ucAmount) == 0x5, "");
static_assert(offsetof(MsgTeamMemberProbe::Info, setMember) == 0x8, "");
