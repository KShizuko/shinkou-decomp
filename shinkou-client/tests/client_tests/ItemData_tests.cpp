#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "ItemData.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(ItemTypeInfo) == 0xCC, "");
static_assert(offsetof(ItemTypeInfo, uID) == 0x00, "");
static_assert(offsetof(ItemTypeInfo, szName) == 0x04, "");
static_assert(offsetof(ItemTypeInfo, ucRequiredLevel) == 0x16, "");
static_assert(offsetof(ItemTypeInfo, ucMonopoly) == 0x20, "");
static_assert(offsetof(ItemTypeInfo, usWeight) == 0x22, "");
static_assert(offsetof(ItemTypeInfo, uPrice) == 0x24, "");
static_assert(offsetof(ItemTypeInfo, uLuck) == 0x28, "");
static_assert(offsetof(ItemTypeInfo, usMaxAttack) == 0x2C, "");
static_assert(offsetof(ItemTypeInfo, usAmount) == 0x3A, "");
static_assert(offsetof(ItemTypeInfo, ucMagic3) == 0x43, "");
static_assert(offsetof(ItemTypeInfo, usMagicAttack) == 0x44, "");
static_assert(offsetof(ItemTypeInfo, usAttackSpeed) == 0x4A, "");
static_assert(offsetof(ItemTypeInfo, szDesc) == 0x4C, "");
