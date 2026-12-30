#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgSyndicateAttributeInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgSynAttrProbe : CMsgSyndicateAttributeInfo
{
    typedef CMsgSyndicateAttributeInfo::MSG_Info Info;
};

static_assert(sizeof(MsgSynAttrProbe::Info) == 0x28, "");
static_assert(offsetof(MsgSynAttrProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgSynAttrProbe::Info, idSyndicate) == 0x4, "");
static_assert(offsetof(MsgSynAttrProbe::Info, nProffer) == 0x8, "");
static_assert(offsetof(MsgSynAttrProbe::Info, dwSyndicateFund) == 0xC, "");
static_assert(offsetof(MsgSynAttrProbe::Info, dwSyndicatePopulation) == 0x10, "");
static_assert(offsetof(MsgSynAttrProbe::Info, usMantle) == 0x14 && offsetof(MsgSynAttrProbe::Info, ucRank) == 0x16, "");
static_assert(offsetof(MsgSynAttrProbe::Info, szLeader) == 0x17, "");
