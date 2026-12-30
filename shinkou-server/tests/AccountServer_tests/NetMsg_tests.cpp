#include "CppUnitTest.h"
#include "AllHeads.h"
#include <stddef.h>
#include "MsgAccount.h"
#include "MsgConnect.h"
#include "MsgLogin.h"
#include "MsgFee.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

#define	BODY(C)		C::MSG_Info

static_assert(FD_SETSIZE == 600, "");

static_assert(sizeof(BODY(CMsgAccount)) == 52 && offsetof(BODY(CMsgAccount), szAccount) == 4 && offsetof(BODY(CMsgAccount), szPassword) == 20 && offsetof(BODY(CMsgAccount), szServer) == 36, "");
static_assert(sizeof(BODY(CMsgConnect)) == 28 && offsetof(BODY(CMsgConnect), idAccount) == 4 && offsetof(BODY(CMsgConnect), dwData) == 8 && offsetof(BODY(CMsgConnect), szInfo) == 12, "");
static_assert(sizeof(BODY(CMsgLogin)) == 32 && offsetof(BODY(CMsgLogin), idAccount) == 4 && offsetof(BODY(CMsgLogin), dwCheckData) == 8 && offsetof(BODY(CMsgLogin), usVersion) == 12 && offsetof(BODY(CMsgLogin), szUserName) == 14, "");
static_assert(sizeof(BODY(CMsgFee)) == 12 && offsetof(BODY(CMsgFee), idAccount) == 4 && offsetof(BODY(CMsgFee), ucType) == 8, "");

TEST_CLASS(LoginMessageTests)
{
public:
	TEST_METHOD(AnswerAsTheClientReadsIt)
	{
		CMsgConnect	msg;
		Assert::IsTrue(msg.Create(0x01020304, 0x11121314, "127.0.0.1") != FALSE);
		const unsigned char	expected[28] = { 0x1C, 0, 0x1C, 0x04, 4, 3, 2, 1, 0x14, 0x13, 0x12, 0x11, '1', '2', '7', '.', '0', '.', '0', '.', '1' };
		Assert::AreEqual(28, (int)msg.GetSize());
		Assert::AreEqual(0, memcmp(msg.GetBuf(), expected, 28));
	}

	TEST_METHOD(AnswerRefusesALongText)
	{
		CMsgConnect	msg;
		Assert::IsFalse(msg.Create(0, 1, "1234567890123456") != FALSE);
		Assert::IsTrue(msg.Create(0, 1, "123456789012345") != FALSE);
	}

	TEST_METHOD(LoginAsTheClientSendsIt)
	{
		unsigned char	buf[52] = { 0x34, 0, 0x1B, 0x04 };
		strcpy((char*)buf + 0x04, "player");
		memset(buf + 0x14, 0xAB, 16);
		strcpy((char*)buf + 0x24, "server1");
		CMsgAccount	msg;
		Assert::IsTrue(msg.Create((char*)buf, sizeof(buf)) != FALSE);
		Assert::AreEqual("player", msg.m_pInfo->szAccount);
		Assert::AreEqual(0xAB, (int)(unsigned char)msg.m_pInfo->szPassword[15]);
		Assert::AreEqual("server1", msg.m_pInfo->szServer);
		buf[2] = 0x1E;
		Assert::IsFalse(msg.Create((char*)buf, sizeof(buf)) != FALSE);
	}
};
