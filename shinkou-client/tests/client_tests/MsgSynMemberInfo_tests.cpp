#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgSynMemberInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgSynMemberInfoProbe : CMsgSynMemberInfo
{
    typedef CMsgSynMemberInfo::MSG_Info Info;
};

static_assert(sizeof(MsgSynMemberInfoProbe::Info) == 0x20, "");
static_assert(offsetof(MsgSynMemberInfoProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgSynMemberInfoProbe::Info, dwUnknown) == 0x4, "");
static_assert(offsetof(MsgSynMemberInfoProbe::Info, nProffer) == 0x8, "");
static_assert(offsetof(MsgSynMemberInfoProbe::Info, ucRank) == 0xC && offsetof(MsgSynMemberInfoProbe::Info, ucUnknown) == 0xD, "");
static_assert(offsetof(MsgSynMemberInfoProbe::Info, szName) == 0xE && sizeof(MsgSynMemberInfoProbe::Info().szName) == 16, "");
