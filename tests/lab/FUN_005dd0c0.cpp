// Differential test: FUN_005dd0c0 (0x005DD0C0, __thiscall, one stack argument, RET 4): pop *pN entries off a script-VM value stack (8-byte entries {value, tag}; this+0 = base, this+8 = count), releasing
// the tag-4 entries through vtable slot 10 (no stack argument; a mock that logs ECX and in a quarter of the calls REWRITES [this+8], which the loop must re-read). EAX = the last [this+8] loaded.
// pN lives inside the `self` block (this+0x10). Driven: n = 0, n < count, n = count, n > count (the unsigned wrap-around leaves at once), tags 4 / 0 / random, entry objects from a mock pool.
#include "lab.h"
#include "../../src/engine/FUN_005dd0c0.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t __fastcall MSlot10(void* self, void*) {
    lab::rec(10, self);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0 && g_self) lab::put32(g_self, 8, (r >> 8) % 8);          // a callee changing the count (always < 8: the array holds 8 entries)
    return r;
}
} // namespace

LAB_TEST(0x005DD0C0, 61, FUN_005dd0c0) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x005DD0C0;
    lab::MockVT vt;
    vt.set(10, (void*)&MSlot10);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t arr[8 * 8];
    alignas(16) uint8_t objs[4][0x10];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arr, sizeof arr);
    for (auto& o : objs) sc.add(o, sizeof o);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arr, sizeof arr);
        for (auto& o : objs) { lab::fill(c.rng, o, sizeof o); lab::putp(o, 0, vt.slot); }
        const uint32_t count = c.rng.below(10) == 0 ? 0u : 1 + c.rng.below(8);
        lab::putp(self, 0, arr);
        lab::put32(self, 8, count);
        uint32_t n;
        switch (c.rng.below(5)) {
            case 0: n = 0; break;
            case 1: n = count; break;
            case 2: n = count + 1 + c.rng.below(3); break;
            default: n = c.rng.below(count + 1); break;
        }
        lab::put32(self, 0x10, n);
        for (int k = 0; k < 8; ++k) {
            const uint32_t t = c.rng.below(5);
            arr[k * 8 + 4] = (t < 3) ? 4 : (t == 3 ? 0 : (uint8_t)c.rng.u32());
            if (arr[k * 8 + 4] == 4 || c.rng.coin()) lab::putp(arr, k * 8, objs[c.rng.below(4)]);
        }
        const void* pN = self + 0x10;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, pN); }, [&] { return h2::impl::FUN_005dd0c0(self, nullptr, pN); });
    }
    g_self = nullptr;
}
