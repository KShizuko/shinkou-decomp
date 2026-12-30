#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgName.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgNameProbe : CMsgName
{
    typedef CMsgName::MSG_Info Info;
};

static_assert(sizeof(MsgNameProbe::Info) == 0xC, "");
static_assert(offsetof(MsgNameProbe::Info, dwData) == 0x4 && offsetof(MsgNameProbe::Info, idTarget) == 0x4, "");
static_assert(offsetof(MsgNameProbe::Info, usPosX) == 0x4 && offsetof(MsgNameProbe::Info, usPosY) == 0x6, "");
static_assert(offsetof(MsgNameProbe::Info, ucType) == 0x8, "");
static_assert(offsetof(MsgNameProbe::Info, szBuf) == 0x9, "");
