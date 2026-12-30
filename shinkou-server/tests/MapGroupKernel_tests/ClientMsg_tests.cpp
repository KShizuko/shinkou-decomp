#include "CppUnitTest.h"
#include <windows.h>
#include <string.h>
#include "define.h"
#include "AllMsg.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static const unsigned char* Wire(CNetMsg& msg)		{ return (const unsigned char*)msg.GetBuf() - 4; }
static WORD		W(CNetMsg& msg, int nOffset)		{ return *(const WORD*)(Wire(msg) + nOffset); }
static DWORD	D(CNetMsg& msg, int nOffset)		{ return *(const DWORD*)(Wire(msg) + nOffset); }
static BYTE		B(CNetMsg& msg, int nOffset)		{ return *(Wire(msg) + nOffset); }
static int		WireSize(CNetMsg& msg)				{ return msg.GetSize() + 4; }

TEST_CLASS(ClientMsgTests)
{
public:
	TEST_METHOD(Syndicate1107)
	{
		CMsgSyndicate msg;
		Assert::IsTrue(FALSE != msg.Create(SET_SYN, 12345));
		Assert::AreEqual((OBJID)1107, msg.GetType());
		Assert::AreEqual(0x0C, WireSize(msg));
		Assert::AreEqual((WORD)SET_SYN, W(msg, 4));
		Assert::AreEqual(12345ul, D(msg, 8));
	}

	TEST_METHOD(Friend1019)
	{
		CMsgFriend msg;
		Assert::IsTrue(FALSE != msg.Create(11, 777, "Friend", true, 2001003, 42));
		Assert::AreEqual((OBJID)1019, msg.GetType());
		Assert::AreEqual(0x20, WireSize(msg));
		Assert::AreEqual(777ul, D(msg, 4));
		Assert::AreEqual(2001003ul, D(msg, 8));
		Assert::AreEqual((BYTE)11, B(msg, 0x0C));
		Assert::AreEqual((BYTE)1, B(msg, 0x0D));
		Assert::AreEqual((BYTE)42, B(msg, 0x0E));
		Assert::AreEqual("Friend", (const char*)Wire(msg) + 0x10);
	}

	TEST_METHOD(DataArray2036)
	{
		char setMedal[] = { 3, 7, 0 };
		CMsgDataArray msg;
		Assert::IsTrue(FALSE != msg.Create(0, 2, setMedal));
		Assert::AreEqual((OBJID)2036, msg.GetType());
		Assert::AreEqual(8 + 2, WireSize(msg));
		Assert::AreEqual((BYTE)0, B(msg, 4));
		Assert::AreEqual((BYTE)2, B(msg, 5));
		Assert::AreEqual((BYTE)3, B(msg, 8));
		Assert::AreEqual((BYTE)7, B(msg, 9));
	}

	TEST_METHOD(Name1015)
	{
		CMsgName msg;
		Assert::IsTrue(FALSE != msg.Create(16, "Mate", 555));
		Assert::AreEqual((OBJID)1015, msg.GetType());
		Assert::AreEqual(555ul, D(msg, 4));
		Assert::AreEqual((BYTE)16, B(msg, 8));
		Assert::AreEqual((BYTE)1, B(msg, 9));
		Assert::AreEqual((BYTE)4, B(msg, 10));
		Assert::AreEqual(0, memcmp(Wire(msg) + 11, "Mate", 4));
		Assert::AreEqual(0xB + 1 + 1 + 4, WireSize(msg));
	}

	TEST_METHOD(MagicEffect1105)
	{
		CMsgMagicEffect msg;
		Assert::IsTrue(FALSE != msg.Create(1000001, 1000, 2, 400001, 88, 5));
		Assert::AreEqual((OBJID)1105, msg.GetType());
		Assert::AreEqual(1000001ul, D(msg, 4));
		Assert::AreEqual((BYTE)1, B(msg, 0x10));
		Assert::AreEqual(400001ul, D(msg, 0x14));
		Assert::AreEqual(88ul, D(msg, 0x18));
	}

	TEST_METHOD(UserAttrib1017)
	{
		CMsgUserAttrib msg;
		Assert::IsTrue(FALSE != msg.Create(1000001, 26, (I64)0x20));
		Assert::AreEqual((OBJID)1017, msg.GetType());
		Assert::AreEqual(1000001ul, D(msg, 4));
		const DWORD nAmount = D(msg, 8);
		Assert::IsTrue(nAmount >= 1);
		Assert::AreEqual(26ul, D(msg, 0x0C) & 0xFF);
		Assert::AreEqual(0x20ul, D(msg, 0x10));
		for (DWORD i = 0; i < nAmount; i++)
			Assert::IsTrue((D(msg, 0x0C + i*8) & 0xFF) < 100);
	}
};
