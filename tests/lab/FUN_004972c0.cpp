// Differential test: FUN_004972C0 (0x004972C0) against the original code: `mov eax,[0x0068860C] ; ret`. The global is declared (4 bytes, randomised each iteration) and EAX is compared in full.
// The receiver (ECX) is random: neither side reads it.
#include "lab.h"
#include "../../src/engine/FUN_004972c0.cpp"

LAB_TEST(0x004972C0, 6, FUN_004972c0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004972C0;
    lab::Scene sc;
    sc.global(0x0068860C, 4);
    for (int i = 0; i < 3000; ++i) {
        sc.randomizeGlobals(c.rng);
        void* const self = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004972c0(self, nullptr); });
    }
}
