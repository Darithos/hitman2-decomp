// The hero (ZHITMAN2) instance and its health fields. Facts read from the exe (docs/HERO_MODEL.md):
//   sizeof(ZHITMAN2) = 0x1263; hit points at +0xD72 (float), max hit points at +0xD76 (float), both 60.0 after the constructor.
#pragma once
#include <atomic>
#include <cstdint>

namespace h2 {

constexpr uint32_t kHeroSize      = 0x1263;
constexpr uintptr_t kHeroHpOff    = 0xD72;
constexpr uintptr_t kHeroMaxHpOff = 0xD76;
constexpr float kHeroDefaultMaxHp = 60.0f;

// The newest ZHITMAN2 allocation (set by the AllocEntity hook) or the `this` of the last damage call. May be null or stale
// after a level change; always touch it inside __try.
extern std::atomic<void*> g_hero;

} // namespace h2
