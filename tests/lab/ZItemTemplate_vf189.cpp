// Differential test: ZItemTemplate_vf189 (0x00473170) against the original code, with a mock vtable for the virtual call.
#include "lab.h"
#include "../../src/items/ZItemTemplate_vf189.cpp"

LAB_TEST(0x00473170, 26, ZItemTemplate_vf189) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00473170;
    lab::MockVT vt;
    vt.set(144, (void*)&lab::MockPtr<144, const void*, uint32_t>::fn);
    alignas(16) uint8_t self[0x40], other[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    lab::g_retPtrs = {nullptr, other, nullptr};                     // null: the function returns this
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return (uint32_t)(uintptr_t)h2::impl::ZItemTemplate_vf189(self, nullptr); });
    }
}
