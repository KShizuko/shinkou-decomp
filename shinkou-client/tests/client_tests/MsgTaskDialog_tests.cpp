#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgTaskDialog.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgTaskDialogProbe : CMsgTaskDialog
{
    typedef CMsgTaskDialog::MSG_Info Info;
};

static_assert(sizeof(MsgTaskDialogProbe::Info) == 0x10, "");
static_assert(offsetof(MsgTaskDialogProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgTaskDialogProbe::Info, idTask) == 0x4 && offsetof(MsgTaskDialogProbe::Info, usPosX) == 0x4 && offsetof(MsgTaskDialogProbe::Info, usPosY) == 0x6, "");
static_assert(offsetof(MsgTaskDialogProbe::Info, usData) == 0x8, "");
static_assert(offsetof(MsgTaskDialogProbe::Info, idxTask) == 0xA, "");
static_assert(offsetof(MsgTaskDialogProbe::Info, ucAction) == 0xB, "");
static_assert(offsetof(MsgTaskDialogProbe::Info, szBuf) == 0xC, "");
