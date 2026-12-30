#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgWeaponSkill.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgWeaponSkillProbe : CMsgWeaponSkill
{
    typedef CMsgWeaponSkill::MSG_Info Info;
};

static_assert(sizeof(MsgWeaponSkillProbe::Info) == 0x10, "");
static_assert(offsetof(MsgWeaponSkillProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgWeaponSkillProbe::Info, unType) == 0x4, "");
static_assert(offsetof(MsgWeaponSkillProbe::Info, usLevel) == 0x8, "");
static_assert(offsetof(MsgWeaponSkillProbe::Info, unExp) == 0xC, "");
