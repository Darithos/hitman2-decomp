// Differential test: ZItemAmmo_vf192_SetRounds (0x00478470) against the original code. EAX = the argument; the unaligned dword at +0x82 is the only write.
#include "lab.h"
#include "../../src/weapons/ZItemAmmo_vf192_SetRounds.cpp"

LAB_TEST(0x00478470, 13, ZItemAmmo_vf192_SetRounds) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00478470;
    alignas(16) uint8_t obj[0xA0];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        const uint32_t rounds = (i & 7) == 0 ? 0u : ((i & 7) == 1 ? 0xFFFFFFFFu : c.rng.u32());
        lab::Both(c, sc, 0, [&] { return original(obj, rounds); }, [&] { return h2::impl::ZItemAmmo_vf192_SetRounds(obj, nullptr, rounds); });
    }
}
