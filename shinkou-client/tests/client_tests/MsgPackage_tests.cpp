#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgPackage.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgPackageProbe : CMsgPackage
{
    typedef CMsgPackage::MSG_Info Info;
};

static_assert(sizeof(MsgPackageItemInfo) == 0x11, "");
static_assert(offsetof(MsgPackageItemInfo, idItemType) == 0x4 && offsetof(MsgPackageItemInfo, usAmount) == 0x8 && offsetof(MsgPackageItemInfo, ucStatus) == 0xA && offsetof(MsgPackageItemInfo, ucMagic3) == 0xF, "");
static_assert(sizeof(MsgPackageProbe::Info) == 0x20, "");
static_assert(offsetof(MsgPackageProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgPackageProbe::Info, id) == 0x4, "");
static_assert(offsetof(MsgPackageProbe::Info, ucAction) == 0x8, "");
static_assert(offsetof(MsgPackageProbe::Info, ucType) == 0x9, "");
static_assert(offsetof(MsgPackageProbe::Info, idItem) == 0xC, "");
static_assert(offsetof(MsgPackageProbe::Info, usItemAmount) == 0xC && offsetof(MsgPackageProbe::Info, setItemInfo) == 0xE && offsetof(MsgPackageProbe::Info, ucData) == 0x10, "");
