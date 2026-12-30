#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgRegister.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgRegisterProbe : CMsgRegister
{
    typedef CMsgRegister::MSG_Info Info;
};

static_assert(sizeof(MsgRegisterProbe::Info) == 0x40, "");
static_assert(offsetof(MsgRegisterProbe::Info, ucData0) == 0x3C && offsetof(MsgRegisterProbe::Info, ucData3) == 0x3F, "");
static_assert(offsetof(MsgRegisterProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgRegisterProbe::Info, szAccount) == 0x4, "");
static_assert(offsetof(MsgRegisterProbe::Info, szName) == 0x14, "");
static_assert(offsetof(MsgRegisterProbe::Info, szPassword) == 0x24, "");
static_assert(offsetof(MsgRegisterProbe::Info, unLook) == 0x34 && sizeof(MsgRegisterProbe::Info::unLook) == 2, "");
static_assert(offsetof(MsgRegisterProbe::Info, unData) == 0x36 && sizeof(MsgRegisterProbe::Info::unData) == 2, "");
static_assert(offsetof(MsgRegisterProbe::Info, idAccount) == 0x38, "");
