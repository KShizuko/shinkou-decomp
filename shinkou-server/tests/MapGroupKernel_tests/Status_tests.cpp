#include "CppUnitTest.h"
#include <windows.h>
#include "define.h"
#include "AllMsg.h"
#include "I_Role.h"
#include "MagicType.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(StatusTests)
{
public:
	TEST_METHOD(TheBitsAreTheClients)
	{
		Assert::IsTrue(KEEPEFFECT_CRIME == 0x1);
		Assert::IsTrue(KEEPEFFECT_POISON == 0x2);
		Assert::IsTrue(KEEPEFFECT_HIDDEN == 0x4);
		Assert::IsTrue(KEEPEFFECT_DIE == 0x20);
		Assert::IsTrue(KEEPEFFECT_TEAMLEADER == 0x40);
		Assert::IsTrue(KEEPEFFECT_GHOST == 0x400);
		Assert::IsTrue(KEEPEFFECT_DISAPPEARING == 0x800);
		Assert::IsTrue(KEEPEFFECT_RED == 0x8000);
		Assert::IsTrue(KEEPEFFECT_DEEPRED == 0x4000);
		Assert::IsTrue(KEEPEFFECT_LURKER == 0x400000);
	}

	TEST_METHOD(NoEffectSitsOnABitThatMeansSomethingElse)
	{
		const I64 i64Kept = 0x10 | 0x80000 | 0x100000 | 0x800000 | 0x20000000;
		const I64 setEffect[] = { KEEPEFFECT_SYNCRIME, KEEPEFFECT_FREEZE, KEEPEFFECT_DEFENCE1, KEEPEFFECT_DEFENCE2, KEEPEFFECT_DEFENCE3,
			KEEPEFFECT_ATTACK, KEEPEFFECT_ATKSPEED, KEEPEFFECT_MAGICDAMAGE, KEEPEFFECT_MAGICDEFENCE, KEEPEFFECT_REFLECT,
			KEEPEFFECT_REFLECTMAGIC, KEEPEFFECT_SLOWDOWN1, KEEPEFFECT_SLOWDOWN2, KEEPEFFECT_TEAM_ALL, KEEPEFFECT_SMOKE,
			KEEPEFFECT_SUPERSOLDIER, KEEPEFFECT_DARKNESS, KEEPEFFECT_PALSY, KEEPEFFECT_XPFULL, KEEPEFFECT_ADJUST_DODGE };
		for (int i = 0; i < sizeof(setEffect)/sizeof(setEffect[0]); i++)
			Assert::IsTrue((setEffect[i] & i64Kept) == 0);
	}

	TEST_METHOD(TheItemsSorts)
	{
		Assert::IsTrue(CItem::IsBow(500001));
		Assert::IsTrue(CItem::IsShield(900001));
		Assert::IsTrue(CItem::IsEquipment(500001) && CItem::IsEquipment(900001) && CItem::IsEquipment(420001) && CItem::IsEquipment(150001));
		Assert::AreEqual((int)ITEMTYPE_RING, CItem::GetItemType(150001));
		Assert::IsFalse(CItem::IsEquipment(2020013));
		Assert::IsFalse(CItem::IsEquipment(170001));
	}

	TEST_METHOD(TheSkillsStatus)
	{
		Assert::AreEqual((int)STATUS_NORMAL,		CMagicTypeData::StatusFromClient(0));
		Assert::AreEqual((int)STATUS_DIE,			CMagicTypeData::StatusFromClient(1));
		Assert::AreEqual((int)STATUS_DETACH_BADLY,	CMagicTypeData::StatusFromClient(2));
		Assert::AreEqual((int)STATUS_POISON,		CMagicTypeData::StatusFromClient(4));
		Assert::AreEqual((int)STATUS_DETACH_ALL,	CMagicTypeData::StatusFromClient(8));
		Assert::AreEqual((int)STATUS_VAMPIRE,		CMagicTypeData::StatusFromClient(16));
		Assert::AreEqual((int)STATUS_HITRATE,		CMagicTypeData::StatusFromClient(32));
		Assert::AreEqual((int)STATUS_ATTACK,		CMagicTypeData::StatusFromClient(128));
		Assert::AreEqual((int)STATUS_SUPER_MDEF,	CMagicTypeData::StatusFromClient(1024));
		Assert::AreEqual((int)STATUS_HIDDEN,		CMagicTypeData::StatusFromClient(131072));
		Assert::AreEqual((int)STATUS_SUPER_DEF,		CMagicTypeData::StatusFromClient(2097152));
		Assert::AreEqual((int)STATUS_SUPER_ATK,		CMagicTypeData::StatusFromClient(4194304));
		Assert::AreEqual((int)STATUS_SUPER_MATK,	CMagicTypeData::StatusFromClient(8388608));
		Assert::AreEqual((int)STATUS_STOP,			CMagicTypeData::StatusFromClient(16777216));
	}
};
