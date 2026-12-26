// Differential test: ZScrollArea_vf209 (0x004C2010) against the original code, with a mock vtable on the object at this+0xA8.
// EAX is compared: the vf127 result when the object exists, the caller's EAX (entryEax, via EaxThunk) when this+0xA8 is null.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZScrollArea_vf209.cpp"

LAB_TEST(0x004C2010, 35, ZScrollArea_vf209) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004C2010);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(127, (void*)&lab::MockU32<127, uint32_t>::fn);
    alignas(16) uint8_t self[0xC0], obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0xA8, (c.rng.below(3) == 0) ? nullptr : obj);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZScrollArea_vf209(self, k); });
    }
}
