// Differential test: ZGATE_vf131 (0x0043A920) against the original code, with a mock vtable on the helper at this->0x49.
// EAX is compared in full: the caller's EAX (EaxThunk) when this->0x49 is null, the vf5 result when non-zero, else the vf0(1) result (or 0 if the field
// was cleared during vf5, which a custom vf5 mock does some of the time).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZGATE_vf131.cpp"

namespace {
uint8_t* g_gate = nullptr;
// slot 5: like MockZ (zero about half of the time), but when it returns zero it sometimes also clears the gate's helper field (so the second null test is reached)
uint32_t __fastcall Slot5(void* self, void*) {
    lab::rec(5, self);
    const uint32_t r = lab::ret32();
    const uint32_t z = (r & 1) ? (r | 2) : 0u;
    if (z == 0 && (lab::ret32() & 3) == 0) lab::put32(g_gate, 0x49, 0);
    return z;
}
} // namespace

LAB_TEST(0x0043A920, 56, ZGATE_vf131) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0043A920);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(0, (void*)&lab::MockU32<0, uint32_t>::fn);
    vt.set(5, (void*)&Slot5);
    vt.set(15, (void*)&lab::MockVoid<15, uint32_t>::fn);
    alignas(16) uint8_t self[0x60], helper[0x40];
    g_gate = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(helper, sizeof helper);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, helper, sizeof helper);
        lab::putp(helper, 0, vt.slot);
        lab::putp(self, 0x49, (c.rng.below(5) == 0) ? nullptr : helper);       // unaligned field
        const uint32_t a = c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZGATE_vf131(self, k, a); });
    }
}
