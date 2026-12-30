#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgUserInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgUserInfoProbe : CMsgUserInfo
{
    typedef CMsgUserInfo::MSG_Info Info;
};

static_assert(sizeof(MsgUserInfoProbe::Info) == 0x4C, "");
static_assert(offsetof(MsgUserInfoProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgUserInfoProbe::Info, id) == 0x4, "");
static_assert(offsetof(MsgUserInfoProbe::Info, dwLookFace) == 0x8, "");
static_assert(offsetof(MsgUserInfoProbe::Info, usHair) == 0xC, "");
static_assert(offsetof(MsgUserInfoProbe::Info, dwMoney) == 0x10 && offsetof(MsgUserInfoProbe::Info, nExp) == 0x14 && offsetof(MsgUserInfoProbe::Info, lDeed) == 0x18, "");
static_assert(offsetof(MsgUserInfoProbe::Info, dwShowSyndicate) == 0x1C, "");
static_assert(offsetof(MsgUserInfoProbe::Info, ucMedalSelect) == 0x20 && offsetof(MsgUserInfoProbe::Info, ucHonorTitleSelected) == 0x21, "");
static_assert(offsetof(MsgUserInfoProbe::Info, usMercenaryExp) == 0x22 && offsetof(MsgUserInfoProbe::Info, ucMercenaryLevel) == 0x24, "");
static_assert(offsetof(MsgUserInfoProbe::Info, dwQuestTime) == 0x28 && offsetof(MsgUserInfoProbe::Info, usQuestText) == 0x2C, "");
static_assert(offsetof(MsgUserInfoProbe::Info, dwVirtue) == 0x30, "");
static_assert(offsetof(MsgUserInfoProbe::Info, usForce) == 0x34 && offsetof(MsgUserInfoProbe::Info, usDexterity) == 0x36 && offsetof(MsgUserInfoProbe::Info, usHealth) == 0x38 && offsetof(MsgUserInfoProbe::Info, usSoul) == 0x3A, "");
static_assert(offsetof(MsgUserInfoProbe::Info, usAdditionalPoint) == 0x3C, "");
static_assert(offsetof(MsgUserInfoProbe::Info, usLife) == 0x3E, "");
static_assert(offsetof(MsgUserInfoProbe::Info, usMana) == 0x40, "");
static_assert(offsetof(MsgUserInfoProbe::Info, sPk) == 0x42, "");
static_assert(offsetof(MsgUserInfoProbe::Info, ucLevel) == 0x44 && offsetof(MsgUserInfoProbe::Info, ucProfession) == 0x45, "");
static_assert(offsetof(MsgUserInfoProbe::Info, ucNobility) == 0x46 && offsetof(MsgUserInfoProbe::Info, ucMetempsychosis) == 0x47 && offsetof(MsgUserInfoProbe::Info, ucAutoAllot) == 0x48, "");
static_assert(offsetof(MsgUserInfoProbe::Info, szBuf) == 0x49, "");
