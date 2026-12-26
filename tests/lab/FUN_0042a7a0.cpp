// Differential test: FUN_0042a7a0 (0x0042A7A0) against the original code. __thiscall, no stack argument, plain RET; EAX = this + 0x104 (`lea eax,[ecx+0x104]`), all of EAX.
#include "lab.h"
#include "../../src/engine/FUN_0042a7a0.cpp"

LAB_TEST(0x0042A7A0, 7, FUN_0042a7a0) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0042A7A0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        // `this` is only turned into an address (nothing is dereferenced): any value works, including ones near the top of the address space.
        void* const t = (c.rng.below(3) == 0) ? (void*)(uintptr_t)c.rng.u32() : (void*)self;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(t); }, [&] { return h2::impl::FUN_0042a7a0(t, nullptr); });
    }
}
