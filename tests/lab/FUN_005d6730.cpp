// Differential test: FUN_005d6730 (0x005D6730, __thiscall with an unused `this`, two stack arguments, RET 8) against the original code.
//  * a1 (the pointer) == 0: returns the CALLER's EAX unchanged (the original is entered through lab::EaxThunk with a random EAX, the same value is passed as `entryEax`; all 32 bits compared).
//  * a2 (the length) == 0: EAX = 0.
//  * otherwise the original tail-jumps (jmp site 0x005D6748) to 0x005C93B0, a __stdcall(a1, a2) function that loads its own EAX/ECX first: a __stdcall mock logs both arguments and returns a
//    scripted value, which must come back in full as EAX.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005d6730.cpp"

namespace {
uint32_t __stdcall MFree(uint32_t a, uint32_t b) {
    lab::rec(0x005C93B0, nullptr, a, b);
    return lab::ret32();
}
}

LAB_TEST(0x005D6730, 32, FUN_005d6730) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    lab::EaxThunk th(0x005D6730);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005C93B0, (void*)&MFree);
    cm.sites({0x005D6748});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = (c.rng.below(4) == 0) ? 0u : c.rng.u32();
        const uint32_t a2 = (c.rng.below(4) == 0) ? 0u : ((c.rng.below(2) == 0) ? c.rng.below(0x100) : c.rng.u32());
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_005d6730(self, k, a1, a2); });
    }
}
