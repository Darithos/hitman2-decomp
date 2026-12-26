// Differential test: FUN_005dd250 (0x005DD250, __thiscall, no stack argument, plain RET): AL = ([this+4] >= [[this]+8]) unsigned. EAX bits 8..31 are the owner pointer loaded by `mov eax,[ecx]`
// (only AL is written afterwards), so the full EAX is compared (no entry-EAX dependence: the original is called plainly, with a random EAX behind it by the compiler). position below / equal to / above
// the end, plus extreme values for the unsigned compare.
#include "lab.h"
#include "../../src/engine/FUN_005dd250.cpp"

LAB_TEST(0x005DD250, 15, FUN_005dd250) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005DD250;
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t own[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(own, sizeof own);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, own, sizeof own);
        lab::putp(self, 0, own);
        const uint32_t end = c.rng.below(6) == 0 ? c.rng.u32() : c.rng.below(50);
        lab::put32(own, 8, end);
        uint32_t pos;
        switch (c.rng.below(6)) {
            case 0: pos = end; break;
            case 1: pos = end + 1; break;
            case 2: pos = end - 1; break;
            case 3: pos = c.rng.u32(); break;
            case 4: pos = 0x80000000u; break;
            default: pos = c.rng.below(50); break;
        }
        lab::put32(self, 4, pos);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005dd250(self, nullptr); });
    }
}
