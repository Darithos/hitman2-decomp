// Differential test: ZLoadGame_SetCurOffset (0x0042BA30) against the original code. EAX is compared in full (the original returns the buffer pointer this->0x0C,
// which points into the test block `buf` for both runs, so the raw pointer values are equal).
#include "lab.h"
#include "../../src/game/ZLoadGame_SetCurOffset.cpp"

LAB_TEST(0x0042BA30, 13, ZLoadGame_SetCurOffset) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);                // EAX = this->0x0C
    const Fn original = (Fn)0x0042BA30;
    alignas(16) uint8_t obj[0x40], buf[0x40];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.add(buf, sizeof buf);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, buf, sizeof buf);
        lab::putp(obj, 0x0C, buf);
        const uint32_t v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, v); }, [&] { return h2::impl::ZLoadGame_SetCurOffset(obj, nullptr, v); });
    }
}
