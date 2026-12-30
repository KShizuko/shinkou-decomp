#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgPlayer.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgPlayerProbe : CMsgPlayer
{
    typedef CMsgPlayer::MSG_Info Info;
};

static_assert(sizeof(MsgPlayerProbe::Info) == 0x34, "");
static_assert(offsetof(MsgPlayerProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgPlayerProbe::Info, id) == 0x4, "");
static_assert(offsetof(MsgPlayerProbe::Info, dwLookFace) == 0x8, "");
static_assert(offsetof(MsgPlayerProbe::Info, dwStatus) == 0xC && offsetof(MsgPlayerProbe::Info, usStatuaryLife) == 0xC && offsetof(MsgPlayerProbe::Info, usStatuaryFrame) == 0xE, "");
static_assert(offsetof(MsgPlayerProbe::Info, dwSynID_Rank) == 0x10 && offsetof(MsgPlayerProbe::Info, idOwner) == 0x10, "");
static_assert(offsetof(MsgPlayerProbe::Info, dwArmorType) == 0x14 && offsetof(MsgPlayerProbe::Info, dwWeaponRType) == 0x18 && offsetof(MsgPlayerProbe::Info, dwWeaponLType) == 0x1C, "");
static_assert(offsetof(MsgPlayerProbe::Info, dwMountType) == 0x20 && offsetof(MsgPlayerProbe::Info, usLife) == 0x20 && offsetof(MsgPlayerProbe::Info, usLevel) == 0x22, "");
static_assert(offsetof(MsgPlayerProbe::Info, usMantle) == 0x24, "");
static_assert(offsetof(MsgPlayerProbe::Info, usPosX) == 0x26 && offsetof(MsgPlayerProbe::Info, usPosY) == 0x28, "");
static_assert(offsetof(MsgPlayerProbe::Info, usHair) == 0x2A, "");
static_assert(offsetof(MsgPlayerProbe::Info, ucMedalSelect) == 0x2C && offsetof(MsgPlayerProbe::Info, ucHonorTitleSelected) == 0x2D, "");
static_assert(offsetof(MsgPlayerProbe::Info, ucDir) == 0x2E && offsetof(MsgPlayerProbe::Info, ucPose) == 0x2F, "");
static_assert(offsetof(MsgPlayerProbe::Info, ucSprite) == 0x30, "");
static_assert(offsetof(MsgPlayerProbe::Info, szBuf) == 0x31, "");
