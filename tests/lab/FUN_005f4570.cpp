// Differential test: FUN_005f4570 (0x005F4570) against the original code: `mov eax,1 ; ret 4`. The result is a full EAX of exactly 1 (compared in all 32 bits against a raw uint32_t, the original
// entered with a random junk EAX through lab::EaxThunk so that a function leaving the entry EAX in place would fail); the stack argument is popped by both (a mismatch in RET n would crash the
// harness); nothing may be written.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005f4570.cpp"

LAB_TEST(0x005F4570, 8, FUN_005f4570) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005F4570);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        th.set(c.rng.u32());
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005f4570(self, nullptr, a); });
    }
}
