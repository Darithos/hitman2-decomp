// Differential test: ZSaveGame_SetCurOffset (0x0042B160) against the original code.
#include "lab.h"
#include "../../src/game/ZSaveGame_SetCurOffset.cpp"

LAB_TEST(0x0042B160, 13, ZSaveGame_SetCurOffset) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);                // EAX = this->0x0C (the buffer object pointer)
    const Fn original = (Fn)0x0042B160;
    alignas(16) uint8_t obj[0x40], buf[0x40];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.add(buf, sizeof buf);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, buf, sizeof buf);
        lab::putp(obj, 0x0C, buf);
        const uint32_t v = c.rng.u32();
        // both versions run on the same blocks, so the returned pointer must be exactly &buf
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, v); }, [&] { return h2::impl::ZSaveGame_SetCurOffset(obj, nullptr, v); });
    }
}
