// Differential test: FUN_00567410 (0x00567410): `mov [ecx],0x0065D648 ; ret`. EAX is never written: the original runs through lab::EaxThunk with a random entry EAX, the same value is passed as entryEax.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00567410.cpp"

LAB_TEST(0x00567410, 7, FUN_00567410) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00567410);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t obj[2][0x20];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00567410(self, k); });
    }
}
