#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgTalk.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgTalkProbe : CMsgTalk
{
    typedef CMsgTalk::MSG_Info Info;
};

static_assert(sizeof(MsgTalkProbe::Info) == 0x14, "");
static_assert(offsetof(MsgTalkProbe::Info, dwWordsColor) == 0x4, "");
static_assert(offsetof(MsgTalkProbe::Info, unTxtAttribute) == 0x8, "");
static_assert(offsetof(MsgTalkProbe::Info, unTxtStyle) == 0xA, "");
static_assert(offsetof(MsgTalkProbe::Info, dwTime) == 0xC, "");
static_assert(offsetof(MsgTalkProbe::Info, szBuf) == 0x10, "");
