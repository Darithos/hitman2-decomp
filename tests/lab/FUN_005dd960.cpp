// Differential test: FUN_005dd960 (0x005DD960, __thiscall, one stack argument, RET 4): [this+4 (word)] = (uint16)arg. Only AX is written (`mov ax,[esp+4]`): EAX = (entry EAX & 0xFFFF0000) | (arg & 0xFFFF),
// so the original is called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared. The arguments carry random upper words (they must not be stored).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005dd960.cpp"

LAB_TEST(0x005DD960, 12, FUN_005dd960) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005DD960);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t v = c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::FUN_005dd960(self, k, v); });
    }
}
