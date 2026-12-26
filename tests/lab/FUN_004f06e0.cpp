// Differential test: FUN_004f06e0 (0x004F06E0, __thiscall, no stack argument, plain RET; entryEax). The original runs through lab::EaxThunk with a random entry EAX.
// g_pSysInterface (0x006A8C64) points at the SysIf block; [blk+0x1704] = the mock object K with slots 14 (2 args), 27 (1 arg) and 5 (1 arg).
//   K slot 14 and slot 5: naked pass-throughs that log ECX, their ENTRY EAX (the original's is g_pSysInterface) and their arguments and return their entry EAX, a scripted
//   EAX with AL = 0, or one with AL != 0 (a third each). K slot 27: a plain logging mock.
//   Direct callees mocked at their sites: 0x00409570 (thiscall RET 8; site 0x004F071A), 0x004F0300 / 0x004F0A00 / 0x004EFD40 / 0x004F21B0 (thiscall, no args; sites
//   0x004F076F / 0x004F0793 / 0x004F07A7 / 0x004F0776 0x004F079A 0x004F07AE) and the tail jumps 0x004F0640 (sites 0x004F077E 0x004F07A2 0x004F07B6) / 0x004F08C0
//   (site 0x004F0789), all logging ECX and returning a scripted EAX.
// [this+0x1AF] / [this+0x1A9] are 0 or not, [this+0x15A] is 1, 3, 4 or another value (random dword, 0 and 2 now and then). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/FUN_004f06e0.cpp"

namespace {
uint32_t F4F06E0_Res(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return r & 0xFFFFFF00u;
        default: return r | 1u;
    }
}
uint32_t __cdecl H4F06E0_Vf14(void* ecxv, uint32_t eaxIn, uint32_t a, uint32_t b) {
    lab::rec(14, ecxv, eaxIn, a, b);
    return F4F06E0_Res(eaxIn);
}
__declspec(naked) void M4F06E0_Vf14() {            // __thiscall, two stack arguments, RET 8; EAX passes through
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H4F06E0_Vf14
        add  esp, 16
        ret  8
    }
}
uint32_t __cdecl H4F06E0_Vf5(void* ecxv, uint32_t eaxIn, uint32_t a) {
    lab::rec(5, ecxv, eaxIn, a);
    return F4F06E0_Res(eaxIn);
}
__declspec(naked) void M4F06E0_Vf5() {             // __thiscall, one stack argument, RET 4; EAX passes through
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H4F06E0_Vf5
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004F06E0, 221, FUN_004f06e0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004F06E0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00409570, (void*)&lab::MockU32<0x00409570, uint32_t, uint32_t>::fn);
    cm.mock(0x004F0300, (void*)&lab::MockU32<0x004F0300>::fn);
    cm.mock(0x004F0A00, (void*)&lab::MockU32<0x004F0A00>::fn);
    cm.mock(0x004EFD40, (void*)&lab::MockU32<0x004EFD40>::fn);
    cm.mock(0x004F21B0, (void*)&lab::MockU32<0x004F21B0>::fn);
    cm.mock(0x004F0640, (void*)&lab::MockU32<0x004F0640>::fn);
    cm.mock(0x004F08C0, (void*)&lab::MockU32<0x004F08C0>::fn);
    cm.sites({0x004F071A, 0x004F076F, 0x004F0776, 0x004F077E, 0x004F0789, 0x004F0793, 0x004F079A, 0x004F07A2, 0x004F07A7, 0x004F07AE, 0x004F07B6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t K[0x20];
    lab::MockVT vtK;
    vtK.set(14, (void*)&M4F06E0_Vf14);
    vtK.set(27, (void*)&lab::MockU32<27, uint32_t>::fn);
    vtK.set(5, (void*)&M4F06E0_Vf5);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(K, sizeof K);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, K, sizeof K);
        sys.fill(c.rng);
        lab::putp(K, 0, vtK.slot);
        lab::putp(sys.blk, 0x1704, K);
        if (c.rng.below(2) == 0) self[0x1AF] = 0; else if (self[0x1AF] == 0) self[0x1AF] = 1;
        if (c.rng.below(3) == 0) self[0x1A9] = 0; else if (self[0x1A9] == 0) self[0x1A9] = 0x80;
        const uint32_t m = c.rng.below(6);
        if (m == 0) lab::put32(self, 0x15A, 1);
        else if (m == 1) lab::put32(self, 0x15A, 3);
        else if (m == 2) lab::put32(self, 0x15A, 4);
        else if (m == 3) lab::put32(self, 0x15A, c.rng.below(6));
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004f06e0(self, k); });
    }
}
