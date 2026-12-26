// Differential test: ZLNKWHANDS_vf311 (0x00481080) against the original code, with mock vtables for the sub-object and the object it returns.
#include "lab.h"
#include "../../src/engine/ZLNKWHANDS_vf311.cpp"

LAB_TEST(0x00481080, 47, ZLNKWHANDS_vf311) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00481080;
    lab::MockVT vtSub, vtP;
    vtSub.set(4, (void*)&lab::MockPtr<4>::fn);
    vtP.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    alignas(16) uint8_t self[0x380], p[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(p, sizeof p);
    lab::g_retPtrs = {nullptr, p};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, p, sizeof p);
        lab::putp(self, 0x374, vtSub.slot);                     // the embedded sub-object's vtable pointer
        lab::putp(p, 0, vtP.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return (uint32_t)(uintptr_t)h2::impl::ZLNKWHANDS_vf311(self, nullptr); });
    }
}
