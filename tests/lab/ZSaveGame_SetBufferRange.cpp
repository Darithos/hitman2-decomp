// Differential test: ZSaveGame_SetBufferRange (0x0042AD60) against the original code.
#include "lab.h"
#include "../../src/game/ZSaveGame_SetBufferRange.cpp"

LAB_TEST(0x0042AD60, 17, ZSaveGame_SetBufferRange) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);   // EAX = the first argument (compared in full)
    const Fn original = (Fn)0x0042AD60;
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, a, b); }, [&] { return h2::impl::ZSaveGame_SetBufferRange(obj, nullptr, a, b); });
    }
}
