#include "CppUnitTest.h"
#include <stddef.h>
#include "InternetPort.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace message_port;

static_assert(sizeof(CMessageHead) == 8, "");
static_assert(offsetof(CMessageHead, m_nPort) == 0, "");
static_assert(offsetof(CMessageHead, m_nPacket) == 2, "");
static_assert(offsetof(CMessageHead, m_nVarType) == 4, "");
static_assert(offsetof(CMessageHead, m_bufData) == 6, "");
static_assert(MSG_HEAD_SIZE == 6, "");

static_assert(FD_SETSIZE == 110, "");

TEST_CLASS(InternetPortTests)
{
public:
	TEST_METHOD(SizesAsTheHeaderFixesThem)
	{
		Assert::AreEqual(108, (int)(MAX_PORT_SIZE));
		Assert::AreEqual(16 * 1024, RECV_BUFFER_SIZE);
		Assert::AreEqual(60001, (int)SYS_PACKET_PORTID);
		Assert::AreEqual(60002, (int)SYS_PACKET_PORTSIZE);
		Assert::AreEqual(60003, (int)SYS_PACKET_LOGINKEY);
		Assert::AreEqual(60000, (int)VARTYPE_NONE);
		Assert::AreEqual(60003, (int)VARTYPE_SHORT);
		Assert::AreEqual(60010, (int)VARTYPE_DOUBLE);
	}

	TEST_METHOD(CreateNewRefusals)
	{
		Assert::IsNull(CInternetPort::CreateNew(0, 0, "127.0.0.1", 9000, ""));
		Assert::IsNull(CInternetPort::CreateNew(1, 2, "", 9000, ""));
	}
};
