#include "CppUnitTest.h"
#include <windows.h>
#include <string.h>
#include "rc5_321216.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	void	Check(const unsigned char key[16], const unsigned char plain[8], const unsigned char cipher[8])
	{
		CRc5_321216	rc5;
		rc5.Rc5InitKey(key);
		unsigned char	buf[8];
		memcpy(buf, plain, 8);
		rc5.Rc5Encrypt(buf, 8);
		Assert::AreEqual(0, memcmp(buf, cipher, 8), L"encrypted");
		rc5.Rc5Decrypt(buf, 8);
		Assert::AreEqual(0, memcmp(buf, plain, 8), L"decrypted back");
	}
}

TEST_CLASS(Rc5Tests)
{
public:
	TEST_METHOD(PublishedVectorOne)
	{
		const unsigned char	key[16] = { 0 };
		const unsigned char	plain[8] = { 0 };
		const unsigned char	cipher[8] = { 0x21, 0xA5, 0xDB, 0xEE, 0x15, 0x4B, 0x8F, 0x6D };
		Check(key, plain, cipher);
	}

	TEST_METHOD(PublishedVectorTwo)
	{
		const unsigned char	key[16] = { 0x91, 0x5F, 0x46, 0x19, 0xBE, 0x41, 0xB2, 0x51, 0x63, 0x55, 0xA5, 0x01, 0x10, 0xA9, 0xCE, 0x91 };
		const unsigned char	plain[8] = { 0x21, 0xA5, 0xDB, 0xEE, 0x15, 0x4B, 0x8F, 0x6D };
		const unsigned char	cipher[8] = { 0xF7, 0xC0, 0x13, 0xAC, 0x5B, 0x2B, 0x89, 0x52 };
		Check(key, plain, cipher);
	}

	TEST_METHOD(SeveralBlocksRoundTrip)
	{
		const unsigned char	key[16] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 };
		CRc5_321216	rc5;
		rc5.Rc5InitKey(key);
		unsigned char	buf[32], orig[32];
		for(int i = 0; i < 32; i++)
			orig[i] = buf[i] = (unsigned char)(i * 37 + 11);
		rc5.Rc5Encrypt(buf, 32);
		Assert::AreNotEqual(0, memcmp(buf, orig, 32));
		Assert::AreEqual(0, memcmp(buf + 8, orig + 8, 8) == 0 ? 1 : 0, L"each block changes");
		rc5.Rc5Decrypt(buf, 32);
		Assert::AreEqual(0, memcmp(buf, orig, 32));
	}
};
