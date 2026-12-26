// Differential test: ZCONTROL_vf185 (0x004BFB40) against the original code, with a mock vtable for slot 180.
// EAX is compared: the vf180 result on the call path, the caller's EAX (entryEax, via EaxThunk) on the early-return path.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/ui/ZCONTROL_vf185.cpp"

LAB_TEST(0x004BFB40, 17, ZCONTROL_vf185) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004BFB40);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(180, (void*)&lab::MockU32<180, uint32_t>::fn);
    alignas(16) uint8_t self[0xB0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(3) == 0) lab::put32(self, 0x70, 0x20);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZCONTROL_vf185(self, k); });
    }
}
