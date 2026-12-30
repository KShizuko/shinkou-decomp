#include "CppUnitTest.h"
#include <windows.h>
#include <string.h>
#include "define.h"
#include "protocol.h"
#include <stddef.h>

static_assert(sizeof(CProtocolMsgStruct) == 6 && offsetof(CProtocolMsgStruct, pMsg) == 4, "");
static_assert(sizeof(CProtocolNpcMsgStruct) == 12 && offsetof(CProtocolNpcMsgStruct, idNpc) == 4 && offsetof(CProtocolNpcMsgStruct, pMsg) == 8, "");

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(ProtocolTests)
{
public:
	TEST_METHOD(UniteNpcThenSplit)
	{
		char	buf[64] = "";
		const char	body[] = "abcdefghij";
		int	nNet = UniteNpcPacket(buf, sizeof(buf), 1009, body, 10, 123456);
		Assert::AreEqual(18, nNet);
		OBJID	idPacket = 0, idNpc = 0;
		char*	pMsg = NULL;
		int		nMsgSize = 0;
		Assert::AreEqual(18, SplitNpcPacket(buf, nNet, &idPacket, &pMsg, &nMsgSize, &idNpc));
		Assert::AreEqual(1009ul, idPacket);
		Assert::AreEqual(123456ul, idNpc);
		Assert::AreEqual(10, nMsgSize);
		Assert::IsTrue(pMsg == buf + 8);
		Assert::AreEqual(0, memcmp(pMsg, body, 10));
	}

	TEST_METHOD(UniteThenSplit)
	{
		char	buf[64] = "";
		const char	body[] = "abcdefghij";
		int	nNet = UnitePacket(buf, sizeof(buf), 1004, body, 10);
		Assert::AreEqual(14, nNet);
		OBJID	idPacket = 0;
		char*	pMsg = NULL;
		int		nMsgSize = 0;
		Assert::AreEqual(14, SplitPacket(buf, nNet, &idPacket, &pMsg, &nMsgSize));
		Assert::AreEqual(1004ul, idPacket);
		Assert::AreEqual(10, nMsgSize);
		Assert::IsTrue(pMsg == buf + 4);
	}

	TEST_METHOD(SplitRefusesShortAndLarge)
	{
		char	buf[2048] = "";
		const char	body[16] = "";
		OBJID	idPacket = 0, idNpc = 0;
		char*	pMsg = NULL;
		int		nMsgSize = 0;
		int	nNet = UniteNpcPacket(buf, sizeof(buf), 1, body, 16, 1);
		Assert::AreEqual(0, SplitNpcPacket(buf, nNet - 1, &idPacket, &pMsg, &nMsgSize, &idNpc));
		((CProtocolNpcMsgStruct*)buf)->nMsgSize = MAX_PACKETSIZE + 1;
		Assert::AreEqual(0, SplitNpcPacket(buf, sizeof(buf), &idPacket, &pMsg, &nMsgSize, &idNpc));
		Assert::AreEqual(0, UniteNpcPacket(buf, 20, 1, body, 16, 1));
		nNet = UnitePacket(buf, sizeof(buf), 1, body, 16);
		Assert::AreEqual(0, SplitPacket(buf, nNet - 1, &idPacket, &pMsg, &nMsgSize));
		Assert::AreEqual(0, UnitePacket(buf, 19, 1, body, 16));
	}
};
