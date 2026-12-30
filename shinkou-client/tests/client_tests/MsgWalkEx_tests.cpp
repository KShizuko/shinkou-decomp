#include "CppUnitTest.h"
#include <cstddef>
#include "MsgWalkEx.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgWalkExProbe : CMsgWalkEx
{
    typedef CMsgWalkEx::MSG_Info Info;
};

static_assert(offsetof(MsgWalkExProbe::Info, idUser) == 0x4, "");
static_assert(offsetof(MsgWalkExProbe::Info, usPosX) == 0x8 && offsetof(MsgWalkExProbe::Info, usPosY) == 0xA, "");
