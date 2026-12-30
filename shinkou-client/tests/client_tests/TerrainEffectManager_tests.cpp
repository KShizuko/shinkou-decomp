#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "TerrainEffectManager.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(TerrainEffectUnitInfo) == 0x90, "");
static_assert(offsetof(TerrainEffectUnitInfo, dwDelay) == 0x80, "");
static_assert(offsetof(TerrainEffectUnitInfo, nOffsetY) == 0x8C, "");
