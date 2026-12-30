#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgSyndicate.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgSyndicateProbe : CMsgSyndicate
{
    typedef CMsgSyndicate::MSG_Info Info;
};

static_assert(sizeof(MsgSyndicateProbe::Info) == 0xC, "");
static_assert(offsetof(MsgSyndicateProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgSyndicateProbe::Info, usAction) == 0x4, "");
static_assert(offsetof(MsgSyndicateProbe::Info, usMantle) == 0x6, "");
static_assert(offsetof(MsgSyndicateProbe::Info, idTarget) == 0x8 && offsetof(MsgSyndicateProbe::Info, dwData) == 0x8, "");
