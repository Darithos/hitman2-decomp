// Differential test: FUN_005fa150 (0x005FA150, __thiscall, no stack args, plain RET) against the original. The list (count at this+0x805D, array pointer at this+0x803D) holds up to 6 mock
// items sharing one MockVT (slots 15 and 4 mocked, no arguments); the flag bytes (+0x69, +0x66, +0x68) are 0/1 mixes and the dword at +0x61 is 3 often. The count is negative, 0,
// or 1..6. The counter at this+0x8014 is compared in the post-state; EAX (the count) in full.
#include "lab.h"
#include "../../src/engine/FUN_005fa150.cpp"

LAB_TEST(0x005FA150, 101, FUN_005fa150) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FA150;
    lab::MockVT vt;
    vt.set(15, (void*)&lab::MockU32<15>::fn);
    vt.set(4, (void*)&lab::MockU32<4>::fn);
    alignas(16) uint8_t self[0x8100];
    alignas(16) uint8_t arr[8 * 4];
    alignas(16) uint8_t items[6][0x90];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arr, sizeof arr);
    for (auto& it : items) sc.add(it, sizeof it);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arr, sizeof arr);
        for (uint32_t k = 0; k < 6; ++k) {
            lab::fill(c.rng, items[k], sizeof items[k]);
            lab::putp(items[k], 0, vt.slot);
            items[k][0x69] = c.rng.below(4) ? 1 : 0;
            items[k][0x66] = c.rng.below(3) ? 0 : (uint8_t)(1 + c.rng.below(200));
            items[k][0x68] = c.rng.below(4) ? (uint8_t)(1 + c.rng.below(200)) : 0;
            lab::put32(items[k], 0x61, c.rng.below(3) ? 3u : c.rng.u32());
            lab::putp(arr, k * 4, items[k]);
        }
        lab::putp(self, 0x803D, arr);
        const uint32_t sel = c.rng.below(8);
        lab::put32(self, 0x805D, sel == 0 ? 0u : sel == 1 ? (uint32_t)-1 : sel == 2 ? 0x80000000u : 1u + c.rng.below(6));
        lab::put32(self, 0x8014, c.rng.below(4) == 0 ? 0xFFFFFFFFu : c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005fa150(self, nullptr); });
    }
}
