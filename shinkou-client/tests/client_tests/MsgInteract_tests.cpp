#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgInteract.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgInteractProbe : CMsgInteract
{
    typedef CMsgInteract::MSG_Info Info;
};

static_assert(sizeof(MsgInteractProbe::Info) == 0x1C, "");
static_assert(offsetof(MsgInteractProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgInteractProbe::Info, dwTimeStamp) == 0x4, "");
static_assert(offsetof(MsgInteractProbe::Info, idSender) == 0x8, "");
static_assert(offsetof(MsgInteractProbe::Info, idTarget) == 0xC, "");
static_assert(offsetof(MsgInteractProbe::Info, unPosX) == 0x10 && offsetof(MsgInteractProbe::Info, unPosY) == 0x12, "");
static_assert(offsetof(MsgInteractProbe::Info, idBullet) == 0x10, "");
static_assert(offsetof(MsgInteractProbe::Info, unType) == 0x14, "");
static_assert(offsetof(MsgInteractProbe::Info, dwData) == 0x18, "");
static_assert(offsetof(MsgInteractProbe::Info, usData0) == 0x18 && offsetof(MsgInteractProbe::Info, usData1) == 0x1A, "");
