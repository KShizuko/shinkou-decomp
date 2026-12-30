#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgGemEmbed.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgGemEmbedProbe : CMsgGemEmbed
{
    typedef CMsgGemEmbed::MSG_Info Info;
};

static_assert(sizeof(MsgGemEmbedProbe::Info) == 0x14, "");
static_assert(offsetof(MsgGemEmbedProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgGemEmbedProbe::Info, idUser) == 0x4, "");
static_assert(offsetof(MsgGemEmbedProbe::Info, idItem) == 0x8, "");
static_assert(offsetof(MsgGemEmbedProbe::Info, idGem) == 0xC, "");
static_assert(offsetof(MsgGemEmbedProbe::Info, usPos) == 0x10, "");
static_assert(offsetof(MsgGemEmbedProbe::Info, usAction) == 0x12, "");
