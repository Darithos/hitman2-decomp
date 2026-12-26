// Differential test: FUN_00591dc0 (0x00591DC0, thiscall, plain RET, no stack argument): eax = [this]; [this+4] = eax; [this+0xC] = 0; EAX = [this] in full.
#include "lab.h"
#include "../../src/engine/FUN_00591dc0.cpp"

LAB_TEST(0x00591DC0, 13, FUN_00591dc0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00591DC0;
    alignas(16) uint8_t obj[2][0x20];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00591dc0(self, nullptr); });
    }
}
