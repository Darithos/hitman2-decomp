// Differential test: FUN_005dc580 (0x005DC580, __thiscall, one stack argument, RET 4) against the original code: [this] = *a1 (raw dword, signalling-NaN patterns included), byte [this+4] = 2,
// EAX = a1; a1 sometimes aliases this.
#include "lab.h"
#include "../../src/engine/FUN_005dc580.cpp"

LAB_TEST(0x005DC580, 15, FUN_005dc580) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x005DC580;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t arg[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        lab::put32(arg, 0, lab::specialF32(c.rng));
        const void* a1 = (c.rng.below(5) == 0) ? (const void*)self : (const void*)arg;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005dc580(self, nullptr, (uint32_t)(uintptr_t)a1); });
    }
}
