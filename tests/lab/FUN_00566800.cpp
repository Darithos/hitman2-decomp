// Differential test: FUN_00566800 (0x00566800) against the original code. __thiscall, one (unread) stack argument, RET 4; EAX = [this+0x14] + 0x2C, compared in full.
// g_pSysInterface (0x006A8C64) points at a 0x80-byte arena (Scene::globalPtr); [this+0x14] is chosen so that the destination is the source itself (one case in four: the
// skip path), overlaps it partly, or lies anywhere else in the arena. The arena and `this` are compared afterwards.
#include "lab.h"
#include "../../src/engine/FUN_00566800.cpp"

LAB_TEST(0x00566800, 25, FUN_00566800) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00566800;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t arena[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.globalPtr(0x006A8C64, arena, sizeof arena);
    for (int k = 0; k < 4000; ++k) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arena, sizeof arena);
        uint32_t dstOff;
        switch (k % 4) {
            case 0: dstOff = 0x38; break;
            case 1: dstOff = 0x38 - 3 + c.rng.below(7); break;
            default: dstOff = c.rng.below(0x7C); break;
        }
        lab::putp(self, 0x14, arena + dstOff - 0x2C);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_00566800(self, nullptr, a); });
    }
}
