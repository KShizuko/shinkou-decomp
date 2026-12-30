#include "CppUnitTest.h"
#include <windows.h>
#include "define.h"
#include "AllMsg.h"
#include "I_Role.h"
#include "AINpc.h"
#include "BattleSystem.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(LevelTests)
{
public:
	TEST_METHOD(TheNamesAreTheClients)
	{
		const int	aBand[][2] = { { 1, 3 }, { 19, 3 }, { 20, 5 }, { 49, 5 }, { 50, 4 }, { 85, 4 }, { 86, 3 }, { 112, 3 }, { 113, 2 }, { 120, 2 } };
		for(int i = 0; i < sizeof(aBand)/sizeof(aBand[0]); i++)
		{
			const int	nLev = aBand[i][0], nBand = aBand[i][1];
			Assert::AreEqual((int)NAME_WHITE, CMonster::GetNameType(nLev, nLev));
			Assert::AreEqual((int)NAME_WHITE, CMonster::GetNameType(nLev, nLev - nBand + 1));
			Assert::AreEqual((int)NAME_GREEN, CMonster::GetNameType(nLev, nLev - nBand));
			Assert::AreEqual((int)NAME_WHITE, CMonster::GetNameType(nLev, nLev + nBand - 1));
			Assert::AreEqual((int)NAME_RED, CMonster::GetNameType(nLev, nLev + nBand));
			Assert::AreEqual((int)NAME_RED, CMonster::GetNameType(nLev, nLev + 2*nBand - 1));
			Assert::AreEqual((int)NAME_BLACK, CMonster::GetNameType(nLev, nLev + 2*nBand));
		}
	}

	TEST_METHOD(TheHarmFollowsThem)
	{
		Assert::AreEqual(90, CBattleSystem::CalcDamageUser2Monster(100, 10, 30, 26));
		Assert::AreEqual(110, CBattleSystem::CalcDamageUser2Monster(100, 10, 30, 25));
		Assert::AreEqual(140, CBattleSystem::CalcDamageUser2Monster(100, 10, 30, 20));
		Assert::AreEqual(90, CBattleSystem::CalcDamageMonster2User(100, 10, 30, 26));
		Assert::AreEqual(140, CBattleSystem::CalcDamageMonster2User(100, 10, 30, 25));
		Assert::AreEqual(190, CBattleSystem::CalcDamageMonster2User(100, 10, 30, 20));
	}
};
