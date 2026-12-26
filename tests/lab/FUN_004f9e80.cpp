// Differential test: FUN_004f9e80 (0x004F9E80, `mov eax,0x0068C95C ; ret`) against the original code. Nothing is read or written; the full EAX (the address) is compared for a random `this`
// and a random EDX-independent call.
#include "lab.h"
#include "../../src/engine/FUN_004f9e80.cpp"

LAB_TEST(0x004F9E80, 6, FUN_004f9e80) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004F9E80;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_004f9e80(self, nullptr); });
    }
}
