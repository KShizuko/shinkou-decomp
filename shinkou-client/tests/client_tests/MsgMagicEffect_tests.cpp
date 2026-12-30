#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgMagicEffect.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgMagicEffectProbe : CMsgMagicEffect
{
    typedef CMsgMagicEffect::MSG_Info Info;
};

static_assert(sizeof(MagicEffectRoleInfo) == 0x8, "");
static_assert(offsetof(MagicEffectRoleInfo, idRole) == 0x0, "");
static_assert(offsetof(MagicEffectRoleInfo, dwData) == 0x4, "");
static_assert(sizeof(MsgMagicEffectProbe::Info) == 0x1C, "");
static_assert(offsetof(MsgMagicEffectProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgMagicEffectProbe::Info, idUser) == 0x4, "");
static_assert(offsetof(MsgMagicEffectProbe::Info, idTarget) == 0x8, "");
static_assert(offsetof(MsgMagicEffectProbe::Info, usPosX) == 0x8, "");
static_assert(offsetof(MsgMagicEffectProbe::Info, usPosY) == 0xA, "");
static_assert(offsetof(MsgMagicEffectProbe::Info, usType) == 0xC, "");
static_assert(offsetof(MsgMagicEffectProbe::Info, usLevel) == 0xE, "");
static_assert(offsetof(MsgMagicEffectProbe::Info, ucEffectNum) == 0x10, "");
static_assert(offsetof(MsgMagicEffectProbe::Info, setEffectRole) == 0x14, "");
