#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgWeather.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(MSG_WeatherInfo) == 0x14, "");
static_assert(offsetof(MSG_WeatherInfo, unMsgType) == 0x2, "");
static_assert(offsetof(MSG_WeatherInfo, nType) == 0x4, "");
static_assert(offsetof(MSG_WeatherInfo, nIntensity) == 0x8, "");
static_assert(offsetof(MSG_WeatherInfo, nDir) == 0xC, "");
static_assert(offsetof(MSG_WeatherInfo, dwColor) == 0x10, "");
