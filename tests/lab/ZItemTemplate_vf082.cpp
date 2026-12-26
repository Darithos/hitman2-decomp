// Differential test: ZItemTemplate_vf082 (0x00472CD0) against the original code, with a mock vtable for the virtual call.
#include "lab.h"
#include "../../src/items/ZItemTemplate_vf082.cpp"

LAB_TEST(0x00472CD0, 22, ZItemTemplate_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);                       // EAX = vf127's result, or the owner pointer (this->+0x08) when flag 0x400 is set
    const Fn original = (Fn)0x00472CD0;
    lab::MockVT vt;
    vt.set(127, (void*)&lab::MockU32<127, uint32_t>::fn);
    alignas(16) uint8_t self[0x40], owner[0x50];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0x08, owner);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZItemTemplate_vf082(self, nullptr); });
    }
}
