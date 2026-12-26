// Differential test: ZLinkIf_addMethodDefinitions (0x00588C70, __thiscall(a1), RET 4) against the original code, called through lab::EaxThunk with a random entry EAX (the function returns it, with AL cleared,
// when the open byte a1+0xC is 0 at the first check). 0x00588C30 (registerCallMethod, __thiscall RET 4, ECX = this logged; 12 call sites) is a mock that logs the method address and, with probability 1/4,
// CLEARS a1+0xC (so the early exits after 1..11 methods are driven; a1+0xC is also 0 on entry one time in five) and returns a full random dword. 0x0058A680 (ZGeomIf::addMethodDefinitions, __thiscall RET 4,
// call site 0x00588D75) is a NAKED pass-through mock that logs its entry EAX and ECX and the argument and returns its entry EAX / AL-patched / random (so a missing EAX preload fails the test).
// Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZLinkIf_addMethodDefinitions.cpp"

namespace {
uint8_t* g_a1_88c70 = nullptr;
uint32_t __fastcall k88c70_M88C30(void* self, void*, uint32_t method) {
    lab::rec(0x00588C30, self, method);
    if (g_a1_88c70 && lab::ret32() % 4 == 0) g_a1_88c70[0xC] = 0;
    return lab::ret32();
}
uint32_t __cdecl k88c70_H(uint32_t eaxIn, uint32_t ecxIn, uint32_t a) {
    lab::rec(0x0058A680, (void*)ecxIn, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void k88c70_M58A680() { __asm { push dword ptr [esp + 4]
                                                   push ecx
                                                   push eax
                                                   call k88c70_H
                                                   add  esp, 12
                                                   ret  4 } }
} // namespace

LAB_TEST(0x00588C70, 271, ZLinkIf_addMethodDefinitions) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x00588C70);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00588C30, (void*)&k88c70_M88C30);
    cm.mock(0x0058A680, (void*)&k88c70_M58A680);
    cm.sites({0x00588C88, 0x00588C9F, 0x00588CB6, 0x00588CCD, 0x00588CE4, 0x00588CF7, 0x00588D0A, 0x00588D1D, 0x00588D30, 0x00588D43, 0x00588D56, 0x00588D69, 0x00588D75});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t a1[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a1, sizeof a1);
    g_a1_88c70 = a1;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a1, sizeof a1);
        if (c.rng.below(5) == 0) a1[0xC] = 0; else if (a1[0xC] == 0) a1[0xC] = (uint8_t)(1 + c.rng.below(255));
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); },
                  [&] { return h2::impl::ZLinkIf_addMethodDefinitions(self, k, a1); });
    }
    g_a1_88c70 = nullptr;
}
