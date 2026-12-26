// Differential test: FUN_004ea140 (0x004EA140). __thiscall, no stack argument, plain RET. 0x004EA330 (__thiscall, RET; site 0x004EA147) returns the fake camera; its slot 115 (ONE stack argument,
// only AL tested: MockBool) and slot 9 (no stack argument; returns the fake block p whose +8 is 0 or a random pointer) steer the path; 0x005BB0F0 (__thiscall, RET; site 0x004EA16F) returns null or
// the fake record q (byte +0x1C zero or not, dword +0 random). The owner at this+0x6E has a NAKED pass-through mock in slot 157 (ONE stack argument = the id) that logs ECX, the argument and the
// entry EAX (the owner's vtable pointer) and returns the entry EAX unchanged / only AL replaced / random. EAX compared in full.
// cov_waiver: the `xor edi,edi` at 0x004EA193 (+0x53..+0x54) is unreachable (its only jump is a `jbe` right after `test cl,cl ; jz`).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004ea140.cpp"

namespace {
alignas(16) uint8_t g_cam[0x40], g_p[0x40], g_q[0x40];
void* __fastcall f140_Cam(void* self, void*) { lab::rec(0x004EA330, self); (void)lab::ret32(); return static_cast<void*>(g_cam); }
void* __fastcall f140_Vf9(void* self, void*) { lab::rec(9, self); (void)lab::ret32(); return static_cast<void*>(g_p); }
void* __fastcall f140_Q(void* self, void*) { lab::rec(0x005BB0F0, self); return (lab::ret32() % 5 == 0) ? nullptr : static_cast<void*>(g_q); }
uint32_t __cdecl f140_H(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(157, ecxIn, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void f140_M157() { __asm { push dword ptr [esp + 4]
                                             push ecx
                                             push eax
                                             call f140_H
                                             add  esp, 12
                                             ret  4 } }
} // namespace

LAB_TEST(0x004EA140, 101, FUN_004ea140) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004EA140;
    lab::CallMocks cm;
    cm.mock(0x004EA330, (void*)&f140_Cam);
    cm.mock(0x005BB0F0, (void*)&f140_Q);
    cm.sites({0x004EA147, 0x004EA16F});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT cvt, ovt;
    cvt.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    cvt.set(9, (void*)&f140_Vf9);
    ovt.set(157, (void*)&f140_M157);
    alignas(16) uint8_t self[0x180];
    alignas(16) uint8_t owner[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(g_cam, sizeof g_cam);
    sc.add(g_p, sizeof g_p);
    sc.add(g_q, sizeof g_q);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, g_cam, sizeof g_cam);
        lab::fill(c.rng, g_p, sizeof g_p);
        lab::fill(c.rng, g_q, sizeof g_q);
        lab::putp(g_cam, 0, cvt.slot);
        lab::putp(owner, 0, ovt.slot);
        lab::putp(self, 0x6E, owner);
        if (i % 4 == 0) lab::put32(g_p, 8, 0u);
        if (i % 3 == 0) g_q[0x1C] = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004ea140(self, nullptr); });
    }
}
