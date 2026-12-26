// Differential test: FUN_005b0f60 (0x005B0F60) against the original code. __thiscall, RET 8 (two stack arguments, the second unused); virtual slot 44 (this->vf44(a1, 0), RET 8)
// is mocked and returns 0 (a quarter of the time) or a record block p whose first dword is random; EAX (0 or [p] + p + 0xC) is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005b0f60.cpp"

namespace {
uint8_t* g_p = nullptr;
uint32_t __fastcall Slot44(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(44, self, a, b);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (uint32_t)(uintptr_t)g_p;
}
} // namespace

LAB_TEST(0x005B0F60, 31, FUN_005b0f60) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005B0F60;
    lab::MockVT vt;
    vt.set(44, (void*)&Slot44);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t rec[0x40];
    g_p = rec;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::FUN_005b0f60(self, nullptr, a, b); });
    }
}
