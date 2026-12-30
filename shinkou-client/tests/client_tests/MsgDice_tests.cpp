#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgDice.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgDiceProbe : CMsgDice
{
    typedef CMsgDice::MSG_Info Info;
};

static_assert(sizeof(MsgDiceProbe::Info) == 0x14, "");
static_assert(offsetof(MsgDiceProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgDiceProbe::Info, ucAction) == 0x4, "");
static_assert(offsetof(MsgDiceProbe::Info, ucAmount) == 0x5 && offsetof(MsgDiceProbe::Info, ucTime) == 0x5, "");
static_assert(offsetof(MsgDiceProbe::Info, idDice) == 0x8, "");
static_assert(offsetof(MsgDiceProbe::Info, Data) == 0xC && sizeof(MsgDiceProbe::Info().Data[0]) == 0x8, "");
