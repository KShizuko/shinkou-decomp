#include "CppUnitTest.h"
#include "Common_tests.h"
#include "NetStringPacker.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(NetStringPackerTests)
{
public:
	TEST_METHOD(LayoutOfTwoStrings)
	{
		char	buf[32];
		memset(buf, 0x55, sizeof(buf));
		CNetStringPacker	packer;
		packer.SetBuf(buf, 16);
		Assert::AreEqual(0, (int)(unsigned char)buf[15]);
		Assert::AreEqual(0x55, (int)(unsigned char)buf[16]);
		Assert::IsTrue(packer.AddString("ab") != FALSE);
		Assert::IsTrue(packer.AddString("xyz") != FALSE);
		const unsigned char	expected[] = { 2, 2, 'a', 'b', 3, 'x', 'y', 'z', 0 };
		Assert::AreEqual(0, memcmp(buf, expected, sizeof(expected)));
		Assert::AreEqual(2u, packer.GetStrAmount());
		Assert::AreEqual(8u, packer.GetSize());
	}

	TEST_METHOD(NullAddsAnEmptyString)
	{
		char	buf[16];
		CNetStringPacker	packer;
		packer.SetBuf(buf, sizeof(buf));
		Assert::IsTrue(packer.AddString(NULL) != FALSE);
		Assert::IsTrue(packer.AddString("q") != FALSE);
		char	out[8];
		Assert::IsTrue(packer.GetString(0, out, sizeof(out)) != FALSE);
		Assert::AreEqual("", out);
		Assert::IsTrue(packer.GetString(1, out, sizeof(out)) != FALSE);
		Assert::AreEqual("q", out);
		Assert::AreEqual(4u, packer.GetSize());
	}

	TEST_METHOD(GetStringRefusals)
	{
		char	buf[16];
		CNetStringPacker	packer;
		packer.SetBuf(buf, sizeof(buf));
		packer.AddString("ab");
		char	out[8];
		Assert::IsFalse(packer.GetString(1, out, sizeof(out)) != FALSE);
		Assert::IsFalse(packer.GetString(0, out, 2) != FALSE);
		Assert::IsTrue(packer.GetString(0, out, 3) != FALSE);
		Assert::AreEqual("ab", out);
	}

	TEST_METHOD(AddStringRefusals)
	{
		CNetStringPacker	packer;
		Assert::IsFalse(packer.AddString("a") != FALSE);
		char	buf[300];
		packer.SetBuf(buf, 4);
		Assert::IsFalse(packer.AddString("abcd") != FALSE);
		packer.SetBuf(buf, sizeof(buf));
		char	sz256[257];
		memset(sz256, 'a', 256);
		sz256[256]	= 0;
		Assert::IsFalse(packer.AddString(sz256) != FALSE);
		Assert::AreEqual(0u, packer.GetStrAmount());
	}
};
