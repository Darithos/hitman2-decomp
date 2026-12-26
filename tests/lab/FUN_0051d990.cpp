// Differential test: FUN_0051d990 (0x0051D990) against the original code (__thiscall getter). EAX = ([this+0x1110] & ~0xFF) | ([this+0x1110] != 0): the field is driven to 0, to values whose
// low byte is 0 but higher bytes are not (AL = 1 and bits 8..31 kept), and random values. The original is entered with a random EAX (EaxThunk) to prove it does not depend on it.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0051d990.cpp"

LAB_TEST(0x0051D990, 12, FUN_0051d990) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0051D990);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x1200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        switch (c.rng.below(4)) {
            case 0: lab::put32(self, 0x1110, 0); break;
            case 1: lab::put32(self, 0x1110, c.rng.u32() & 0xFFFFFF00u); break;
            case 2: lab::put32(self, 0x1110, c.rng.u32() & 0xFFu); break;
            default: break;
        }
        th.set(c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0051d990(self, nullptr); });
    }
}
