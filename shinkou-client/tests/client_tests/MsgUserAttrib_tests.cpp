#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgUserAttrib.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgUserAttribProbe : CMsgUserAttrib
{
    typedef CMsgUserAttrib::MSG_Info Info;
};

static_assert(sizeof(UserAttribStruct) == 0x8, "");
static_assert(offsetof(UserAttribStruct, ucAttributeType) == 0x0 && offsetof(UserAttribStruct, dwAttributeData) == 0x4, "");
static_assert(sizeof(MsgUserAttribProbe::Info) == 0xC + 35 * 8, "");
static_assert(offsetof(MsgUserAttribProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgUserAttribProbe::Info, idUser) == 0x4, "");
static_assert(offsetof(MsgUserAttribProbe::Info, dwAttributeNum) == 0x8, "");
static_assert(offsetof(MsgUserAttribProbe::Info, aUserAttrib) == 0xC, "");
