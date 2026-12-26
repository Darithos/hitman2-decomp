// Differential test: FUN_00417c40 (0x00417C40, __thiscall, no stack argument, plain RET) against the original. Own slots (vtable 0x0063BEC0): 76 (pops 1),
// 7 (pops 1), 12 (pops 0), 16 (pops 1). g_pSysInterface is the SysIf fixture with slots 3 / 4 (pop 0). The object at [this+0x1E0B] (or null) has slot 4
// (pops 0); the queue embedded at this+0x1D5F has slot 5 (pops 0, zero half of the time: ends the loop) and slot 12 (pops 1, scripted result). Direct
// callees mocked: 0x00416520 (cdecl, no argument, ignores ECX; 0x00417C84, 0x00417D39), 0x00405A20 (thiscall; 0x00417CB6), operator delete 0x004029D0
// (cdecl, one argument; 0x00417CBC), 0x00417880 (thiscall, RET 4; 0x00417CDC 0x00417D28 0x00417D34 0x00417D45 0x00417D53), 0x00421C30 (thiscall;
// 0x00417CFA), 0x00417DB0 (thiscall; 0x00417D20). Globals 0x006A8C7C / 0x006A8C80 declared (8 bytes, randomised). Null / non-null for +0x194C,
// +0x98 and +0x1E0B. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00417c40.cpp"

namespace {
uint32_t __cdecl c7c40_Free() {
    lab::rec(0x00416520u, nullptr);
    return lab::ret32();
}
uint32_t __cdecl c7c40_Delete(uint32_t p) {
    lab::rec(0x004029D0u, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00417C40, 358, FUN_00417c40) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00417C40;
    lab::CallMocks cm;
    cm.mock(0x00416520, (void*)&c7c40_Free);
    cm.mock(0x00405A20, (void*)&lab::MockU32<0x00405A20>::fn);
    cm.mock(0x004029D0, (void*)&c7c40_Delete);
    cm.mock(0x00417880, (void*)&lab::MockU32<0x00417880, uint32_t>::fn);
    cm.mock(0x00421C30, (void*)&lab::MockU32<0x00421C30>::fn);
    cm.mock(0x00417DB0, (void*)&lab::MockU32<0x00417DB0>::fn);
    cm.sites({0x00417C84, 0x00417CB6, 0x00417CBC, 0x00417CDC, 0x00417CFA, 0x00417D20, 0x00417D28, 0x00417D34, 0x00417D39, 0x00417D45, 0x00417D53});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x2000];
    alignas(16) static uint8_t held[0x40];
    alignas(16) static uint8_t eng[0x40];
    alignas(16) static uint8_t obj[0x40];
    lab::MockVT vt, ovt, qvt;
    vt.set(76, (void*)&lab::MockU32<76, uint32_t>::fn);
    vt.set(7, (void*)&lab::MockU32<7, uint32_t>::fn);
    vt.set(12, (void*)&lab::MockU32<12>::fn);
    vt.set(16, (void*)&lab::MockU32<16, uint32_t>::fn);
    ovt.set(4, (void*)&lab::MockU32<4>::fn);
    qvt.set(5, (void*)&lab::MockZ<5>::fn);
    qvt.set(12, (void*)&lab::MockU32<12, uint32_t>::fn);
    lab::SysIf sys;
    sys.vt.set(3, (void*)&lab::MockU32<3>::fn);
    sys.vt.set(4, (void*)&lab::MockU32<4>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(held, sizeof held);
    sc.add(eng, sizeof eng);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    sc.global(0x006A8C7C, 8);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, held, sizeof held);
        lab::fill(c.rng, eng, sizeof eng);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        lab::putp(self, 0, vt.slot);
        lab::putp(obj, 0, ovt.slot);
        lab::putp(self, 0x1D5F, qvt.slot);
        lab::putp(self, 0x194C, c.rng.below(3) ? (void*)held : nullptr);
        lab::putp(self, 0x98, c.rng.below(3) ? (void*)eng : nullptr);
        lab::putp(self, 0x1E0B, c.rng.below(3) ? (void*)obj : nullptr);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00417c40(self, nullptr); });
    }
}
