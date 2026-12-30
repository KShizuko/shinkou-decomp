#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgFuse.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgFuseProbe : CMsgFuse
{
    typedef CMsgFuse::MSG_Info Info;
};

static_assert(sizeof(MsgFuseProbe::Info) == 0x38, "");
static_assert(offsetof(MsgFuseProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgFuseProbe::Info, idStudent) == 0x4, "");
static_assert(offsetof(MsgFuseProbe::Info, dwLookFace) == 0x8, "");
static_assert(offsetof(MsgFuseProbe::Info, ucNobility) == 0xC && offsetof(MsgFuseProbe::Info, usMercenaryExp) == 0xE, "");
static_assert(offsetof(MsgFuseProbe::Info, ucMercenaryLevel) == 0x10 && offsetof(MsgFuseProbe::Info, ucOther) == 0x11, "");
static_assert(offsetof(MsgFuseProbe::Info, ucAction) == 0x12, "");
static_assert(offsetof(MsgFuseProbe::Info, ucOnline) == 0x13 && offsetof(MsgFuseProbe::Info, ucLevel) == 0x14, "");
static_assert(offsetof(MsgFuseProbe::Info, szMate) == 0x15 && offsetof(MsgFuseProbe::Info, szSyndicate) == 0x25, "");
