// Differential test: ZFRAME_vf082 (0x004C1020) against the original code. Lab v2: its three direct calls (0x004B9850, 0x004C1120: __thiscall, no stack arguments; 0x005BBFA0:
// __thiscall, RET 8) and the virtual call `this.vf138()` are mocked. The mocks rewrite the sub-object pointer at this+8 and the vtable pointer at this+0 in some cases, so a
// version that reads either too early (before the calls that the original makes first) is caught: the original reads the vtable after 0x004B9850 and the pointer at +8 after 0x004C1120.
// The result of the last call (0x005BBFA0) must come back as the full EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZFRAME_vf082.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_sub[2] = {nullptr, nullptr};
lab::MockVT* g_vt2 = nullptr;
void perturb() {                                                                   // sometimes move the sub-object pointer at +8 / the vtable pointer at +0
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) lab::putp(g_self, 8, g_sub[(r >> 3) & 1]);
    if ((r & 0x700) == 0x100) lab::putp(g_self, 0, g_vt2->slot);
}
uint32_t __fastcall M4B9850(void* self, void*) { lab::rec(0x004B9850, self); perturb(); return lab::ret32(); }
uint32_t __fastcall M4C1120(void* self, void*) { lab::rec(0x004C1120, self); perturb(); return lab::ret32(); }
uint32_t __fastcall V138(void* self, void*) { lab::rec(138, self); perturb(); return lab::ret32(); }
uint32_t __fastcall V138b(void* self, void*) { lab::rec(0xB138, self); return lab::ret32(); }              // slot 138 of the second vtable (only reached if the vtable pointer moved)
}

LAB_TEST(0x004C1020, 42, ZFRAME_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004C1020;
    lab::MockVT vt, vt2;
    vt.set(138, (void*)&V138);
    vt2.set(138, (void*)&V138b);
    g_vt2 = &vt2;
    lab::CallMocks cm;
    cm.mock(0x004B9850, (void*)&M4B9850);
    cm.mock(0x004C1120, (void*)&M4C1120);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.sites({0x004C1023, 0x004C1034, 0x004C1043});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t sub[2][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sub[0], sizeof sub[0]);
    sc.add(sub[1], sizeof sub[1]);
    g_self = self;
    g_sub[0] = sub[0];
    g_sub[1] = sub[1];
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sub[0], sizeof sub[0]);
        lab::fill(c.rng, sub[1], sizeof sub[1]);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 8, sub[c.rng.u32() & 1]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZFRAME_vf082(self, nullptr); });
    }
}
