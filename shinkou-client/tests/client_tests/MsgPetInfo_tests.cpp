#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgPetInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgPetInfoProbe : CMsgPetInfo
{
    typedef CMsgPetInfo::MSG_Info Info;
};

static_assert(sizeof(MsgPetInfoProbe::Info) == 0x24, "");
static_assert(offsetof(MsgPetInfoProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgPetInfoProbe::Info, id) == 0x4, "");
static_assert(offsetof(MsgPetInfoProbe::Info, dwLookFace) == 0x8, "");
static_assert(offsetof(MsgPetInfoProbe::Info, nAIType) == 0xC, "");
static_assert(offsetof(MsgPetInfoProbe::Info, usPosX) == 0x10 && offsetof(MsgPetInfoProbe::Info, usPosY) == 0x12, "");
static_assert(offsetof(MsgPetInfoProbe::Info, szName) == 0x14 && sizeof(MsgPetInfoProbe::Info().szName) == 16, "");
