// Differential test: ZActionMap_dtor_ZActionMap (0x00409C70, plain RET, __thiscall) against the original. Two direct calls are mocked: 0x004029D0 (__cdecl, one argument) and 0x0040A220
// (__thiscall, no stack argument); one virtual call on the sub-object at this+0x1D (slot 0, one stack argument, result ignored). The owner at this+0x15 gets a block big enough for +0x133C and
// its back-pointer field equals `this` about half of the time (the alias path). EAX = [this+0x15]. The sub-object's mock vtable is shared by both runs.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZActionMap_dtor_ZActionMap.cpp"

namespace {
uint32_t __cdecl ZAMd_M4029D0(uint32_t a) { lab::rec(0x004029D0, nullptr, a); return lab::ret32(); }
}

LAB_TEST(0x00409C70, 68, ZActionMap_dtor_ZActionMap) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00409C70;
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&ZAMd_M4029D0);
    cm.mock(0x0040A220, (void*)&lab::MockU32<0x0040A220>::fn);
    cm.sites({0x00409C81, 0x00409C8B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t sub[0x20];
    alignas(16) uint8_t owner[0x1400];
    lab::MockVT vt;
    vt.set(0, (void*)&lab::MockU32<0, uint32_t>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sub, sizeof sub);
    sc.add(owner, sizeof owner);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sub, sizeof sub);
        lab::fill(c.rng, owner, sizeof owner);
        lab::putp(sub, 0, vt.slot);
        lab::put32(self, 0x0C, c.rng.below(3) == 0 ? 0u : c.rng.u32() | 1u);
        lab::putp(self, 0x1D, c.rng.below(3) == 0 ? nullptr : (void*)sub);
        lab::putp(self, 0x15, owner);
        lab::put32(owner, 0x133C, c.rng.coin() ? (uint32_t)(uintptr_t)self : c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZActionMap_dtor_ZActionMap(self, nullptr); });
    }
}
