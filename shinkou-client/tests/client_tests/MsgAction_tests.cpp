#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgAction.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgActionProbe : CMsgAction
{
    typedef CMsgAction::MSG_Info Info;
};

static_assert(sizeof(MsgActionProbe::Info) == 0x1C, "");
static_assert(offsetof(MsgActionProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgActionProbe::Info, dwTimeStamp) == 0x4, "");
static_assert(offsetof(MsgActionProbe::Info, idUser) == 0x8, "");
static_assert(offsetof(MsgActionProbe::Info, unPosX) == 0xC, "");
static_assert(offsetof(MsgActionProbe::Info, unPosY) == 0xE, "");
static_assert(offsetof(MsgActionProbe::Info, unDir) == 0x10, "");
static_assert(offsetof(MsgActionProbe::Info, dwData) == 0x14, "");
static_assert(offsetof(MsgActionProbe::Info, usAction) == 0x18, "");
