// Differential test: ZGEOM_vf078 (0x0043DDC0) against the original code, with a mock vtable for slots 58 and 79.
#include "lab.h"
#include "../../src/engine/ZGEOM_vf078.cpp"

LAB_TEST(0x0043DDC0, 37, ZGEOM_vf078) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                         // EAX = the vf79 result (or 0 when vf58 returned 0)
    const Fn original = (Fn)0x0043DDC0;
    lab::MockVT vt;
    vt.set(58, (void*)&lab::MockZ<58, uint32_t>::fn);
    vt.set(79, (void*)&lab::MockU32<79, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZGEOM_vf078(self, nullptr, a); });
    }
}
