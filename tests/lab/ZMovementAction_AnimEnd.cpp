// Differential test: ZMovementAction_AnimEnd (0x0045B0C0, __thiscall, no argument, plain RET): `mov byte ptr [ecx+0x20],0 ; ret`. EAX is never written, so the original returns the caller's EAX
// unchanged: it is called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared; the byte +0x20 must be cleared and its neighbours untouched.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZMovementAction_AnimEnd.cpp"

LAB_TEST(0x0045B0C0, 5, ZMovementAction_AnimEnd) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0045B0C0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZMovementAction_AnimEnd(self, k); });
    }
}
