#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MagicEffect.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(MagicEffectRoleInfo) == 8, "");
