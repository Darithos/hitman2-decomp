// Differential test: FUN_00593df0 (0x00593DF0, __thiscall(a1, a2), RET 8) against the original code. this (a 0x180-byte block) receives the two 3-vectors a1 / a2; [this+0x84] -> an object with a MockVT: slot 32 (two
// stack arguments ebx = this+0xC and this, 3 calls). Direct callees (mocked, sites 0x00593E42 0x00593E59 0x00593E60 0x00593E67 0x00593E78 0x00593E8F): 0x005C4090 (TRUE register convention: ECX = this+0xC, EDX =
// this+0x4C are INPUTS, one stack argument 0, RET 4: the mock logs ECX, EDX and the argument, so a clobbered EDX shows at once), 0x00593EC0 / 0x005949F0 / 0x00594C80 / 0x00594480 (plain-RET thiscalls),
// 0x00594FC0 (RET 16, four stack arguments). g_pSysInterface points either at a separate block (the clock copy path) or at this+0x10 so that sys+0x38 == this+0x48 (the `je` self-copy skip). EAX = sys+0x38.
// LIMIT: the real callees are not run; slot 32's receiver class and pop count (2) are assumed from the pushes.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00593df0.cpp"

namespace {
uint32_t __fastcall k3df0_Setup(uint32_t ecx, uint32_t edx, uint32_t a) { lab::rec(0x005C4090, nullptr, ecx, edx, a); return lab::ret32(); }
uint32_t __fastcall k3df0_P(void* self, void*) { lab::rec(0x00593EC0, self); return lab::ret32(); }
uint32_t __fastcall k3df0_Q(void* self, void*) { lab::rec(0x005949F0, self); return lab::ret32(); }
uint32_t __fastcall k3df0_R(void* self, void*) { lab::rec(0x00594C80, self); return lab::ret32(); }
uint32_t __fastcall k3df0_S(void* self, void*) { lab::rec(0x00594480, self); return lab::ret32(); }
}

LAB_TEST(0x00593DF0, 206, FUN_00593df0) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, const void*, const void*);
    const Fn original = (Fn)0x00593DF0;
    lab::CallMocks cm;
    cm.mock(0x005C4090, (void*)&k3df0_Setup);
    cm.mock(0x00593EC0, (void*)&k3df0_P);
    cm.mock(0x005949F0, (void*)&k3df0_Q);
    cm.mock(0x00594C80, (void*)&k3df0_R);
    cm.mock(0x00594FC0, (void*)&lab::MockU32<0x00594FC0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x00594480, (void*)&k3df0_S);
    cm.sites({0x00593E42, 0x00593E59, 0x00593E60, 0x00593E67, 0x00593E78, 0x00593E8F});
    if (!cm.ok()) c.fail("call mocks not set up");
    alignas(16) uint8_t self[0x180], Ob[0x20], A1[0x10], A2[0x10], Sysb[0x80];
    lab::MockVT vtO;
    vtO.set(32, (void*)&lab::MockU32<32, uint32_t, uint32_t>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(Ob, sizeof Ob); sc.add(A1, sizeof A1); sc.add(A2, sizeof A2); sc.add(Sysb, sizeof Sysb);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, Ob, sizeof Ob); lab::fill(c.rng, A1, sizeof A1); lab::fill(c.rng, A2, sizeof A2); lab::fill(c.rng, Sysb, sizeof Sysb);
        lab::putp(Ob, 0, vtO.slot);
        lab::putp(self, 0x84, Ob);
        if (c.rng.below(3) == 0) sc.globalPtr(0x006A8C64, self + 0x10, 0); else sc.globalPtr(0x006A8C64, Sysb, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, A1, A2); }, [&] { return h2::impl::FUN_00593df0(self, nullptr, A1, A2); });
    }
}
