#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgBoard.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgBoardProbe : CMsgMessageBoard
{
    typedef CMsgMessageBoard::MSG_Info Info;
};

static_assert(sizeof(MsgBoardProbe::Info) == 0xA, "");
static_assert(offsetof(MsgBoardProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgBoardProbe::Info, usIndex) == 0x4, "");
static_assert(offsetof(MsgBoardProbe::Info, usChannel) == 0x6, "");
static_assert(offsetof(MsgBoardProbe::Info, ucAction) == 0x8, "");
static_assert(offsetof(MsgBoardProbe::Info, szBuf) == 0x9, "");
