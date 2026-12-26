// Differential test: ZLoadGame_SetBufferRange (0x0042B9B0) against the original code. EAX is compared in full (the original returns its first argument).
#include "lab.h"
#include "../../src/game/ZLoadGame_SetBufferRange.cpp"

LAB_TEST(0x0042B9B0, 17, ZLoadGame_SetBufferRange) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);   // EAX = arg1
    const Fn original = (Fn)0x0042B9B0;
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, a, b); }, [&] { return h2::impl::ZLoadGame_SetBufferRange(obj, nullptr, a, b); });
    }
}
