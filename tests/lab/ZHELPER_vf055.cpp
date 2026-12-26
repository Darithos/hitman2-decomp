// Differential test: ZHELPER_vf055 (0x00441DD0) against the original code, over every combination of the four gate bits; the local vector is logged by value.
// EAX: the original is called through an EaxThunk with a known entry EAX (returned when no gate bit is set); otherwise it is the scripted result of the last call made.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZHELPER_vf055.cpp"

namespace {
const void* g_vec = nullptr;
// slot 128 gets either a pointer into the owner object (this->0x8 + 0x40: logged as a pointer) or the address of the caller's local 12-byte vector (logged by value)
uint32_t __fastcall Slot128(void* self, void*, uint32_t a3, uint32_t a4, const uint32_t* p) {
    if (p == g_vec) lab::rec(128, self, a3, a4, p);
    else lab::rec(0x1128, self, a3, a4, p[0], p[1], p[2]);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00441DD0, 156, ZHELPER_vf055) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t);
    lab::EaxThunk th(0x00441DD0);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(105, (void*)&lab::MockU32<105, uint32_t, uint32_t, uint32_t>::fn);
    vt.set(107, (void*)&lab::MockU32<107, uint32_t, uint32_t, const void*>::fn);
    vt.set(128, (void*)&Slot128);
    alignas(16) uint8_t self[0x40], owner[0x60], target[0x40];
    g_vec = owner + 0x40;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(target, sizeof target);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, target, sizeof target);
        lab::putp(self, 0x8, owner);
        lab::putp(target, 0, vt.slot);
        if (c.rng.below(3) == 0) lab::put32(self, 0x34, lab::specialF32q(c.rng)); else lab::putF(self, 0x34, c.rng.f(-100.0f, 100.0f));
        lab::quietF32(self, 0x34);
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        const uint32_t k = c.rng.u32();                             // the caller's EAX at entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, target, a2, a3, a4); }, [&] { return h2::impl::ZHELPER_vf055(self, k, target, a2, a3, a4); });
    }
}
