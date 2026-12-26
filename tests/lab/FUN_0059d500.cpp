// Differential test: FUN_0059d500 (0x0059D500) against the original code. __thiscall, 2 stack arguments (flag, unused), RET 8; EAX = the pointer after the last element (or the array pointer when
// the count is 0). No calls, no globals. The array is a mock block; both counts (+0x91 / +0x4F) are driven, 0 about a quarter of the time; the "already 100000.0f" skip is driven.
#include "lab.h"
#include "../../src/engine/FUN_0059d500.cpp"

LAB_TEST(0x0059D500, 90, FUN_0059d500) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0059D500;
    alignas(16) uint8_t self[0xC0];
    alignas(16) uint8_t arr[0x15 * 10 + 0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arr, sizeof arr);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arr, sizeof arr);
        lab::putp(self, 0x93, arr);
        const uint16_t n1 = (c.rng.u32() & 3) == 0 ? 0 : static_cast<uint16_t>(1 + c.rng.below(9));
        const uint16_t n2 = (c.rng.u32() & 3) == 0 ? 0 : static_cast<uint16_t>(1 + c.rng.below(9));
        std::memcpy(self + 0x91, &n1, 2);
        std::memcpy(self + 0x4F, &n2, 2);
        for (int k = 0; k < 10; ++k) if (c.rng.coin()) lab::put32(arr, 0x15 * k + 0x0A, 0x47C35000u);
        const uint32_t a1 = (c.rng.u32() & 1) ? 0u : (c.rng.u32() | 1u);   // flag byte: zero or non-zero (other bytes random)
        const uint32_t flagged = (i & 1) ? (a1 & ~0xFFu) : a1;              // zero low byte with random upper bytes too
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flagged, a2); }, [&] { return h2::impl::FUN_0059d500(self, nullptr, flagged, a2); });
    }
}
