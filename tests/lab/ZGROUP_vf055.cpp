// Differential test: ZGROUP_vf055 (0x00440F10) against the original code, with mock vtables for this and its first argument.
#include "lab.h"
#include "../../src/engine/ZGROUP_vf055.cpp"

namespace {
// slot 106 on arg1: the vector lives on the caller's stack, so its three floats are logged by value; its result reaches EAX of vf055
uint32_t __fastcall Slot106(void* self, void*, uint32_t a3, uint32_t a4, const float* v) { lab::rec(106, self, a3, a4, v[0], v[1], v[2]); return lab::ret32(); }
} // namespace

LAB_TEST(0x00440F10, 117, ZGROUP_vf055) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t);   // EAX: the owner (this+8) on the early return, else the vf9 result if non-zero, else the vf106 result
    const Fn original = (Fn)0x00440F10;
    lab::MockVT vtThis, vtArg;
    vtThis.set(9, (void*)&lab::MockZ<9>::fn);
    vtThis.set(56, (void*)&lab::MockVoid<56, void*, uint32_t, uint32_t, uint32_t>::fn);
    vtArg.set(106, (void*)&Slot106);
    alignas(16) uint8_t self[0x40], owner[0x80], arg[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(arg, sizeof arg);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, arg, sizeof arg);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(self, 0x8, owner);
        lab::putp(arg, 0, vtArg.slot);
        if (c.rng.below(3) == 0) lab::put32(owner, 0x68, 0);       // the "owner" dword is zero a third of the time, so the +0x14 flag decides
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg, a2, a3, a4); }, [&] { return h2::impl::ZGROUP_vf055(self, nullptr, arg, a2, a3, a4); });
    }
}
