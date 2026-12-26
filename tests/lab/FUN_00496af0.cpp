// Differential test: FUN_00496af0 (0x00496AF0), __thiscall, RET 8 (a1, a2). Three virtual calls (slot 37 with 2 args when [this+0x7C] != 0, otherwise 0x005B2B40 / 0x005B3060 (direct, mocked,
// plain RET) and slot 36 with 3 args; then slot 72 of the object at this+0x6E with 3 args), vtable 0x0064C428 assumed for `this`. All three virtual mocks are NAKED pass-throughs that log the entry EAX
// and sometimes return it unchanged, so a missing EAX preload in the reimplementation fails the call log. The pointers the original dereferences ([r+0x54]) come from a fixed set of blocks.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00496af0.cpp"

namespace {
uint8_t g_pbA[4][0x100];                       // blocks a virtual callee may return (pointers to them are dereferenced at +0x54)
bool valid(uint32_t p) { for (auto& b : g_pbA) if ((uint32_t)(uintptr_t)b == p) return true; return false; }
uint32_t __cdecl ssf6AF0_H(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(slot, self, a, b, c, eaxIn);
    if (slot == 72) {                           // any result
        switch (lab::ret32() % 3) {
            case 0: return eaxIn;
            case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
            default: return lab::ret32();
        }
    }
    const uint32_t k = lab::ret32() % 4;        // 36 / 37: a pointer to a valid block, null, or the entry EAX when that is a valid pointer
    if (k == 0) return valid(eaxIn) ? eaxIn : 0u;
    if (k == 1) return 0u;
    return (uint32_t)(uintptr_t)g_pbA[lab::ret32() % 4];
}
__declspec(naked) void ssf6AF0_M37() { __asm { push 0
                                              push dword ptr [esp + 12]
                                              push dword ptr [esp + 12]
                                              push ecx
                                              push eax
                                              push 37
                                              call ssf6AF0_H
                                              add  esp, 24
                                              ret  8 } }
__declspec(naked) void ssf6AF0_M36() { __asm { push dword ptr [esp + 12]
                                              push dword ptr [esp + 12]
                                              push dword ptr [esp + 12]
                                              push ecx
                                              push eax
                                              push 36
                                              call ssf6AF0_H
                                              add  esp, 24
                                              ret  12 } }
__declspec(naked) void ssf6AF0_M72() { __asm { push dword ptr [esp + 12]
                                              push dword ptr [esp + 12]
                                              push dword ptr [esp + 12]
                                              push ecx
                                              push eax
                                              push 72
                                              call ssf6AF0_H
                                              add  esp, 24
                                              ret  12 } }
} // namespace

LAB_TEST(0x00496AF0, 110, FUN_00496af0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00496AF0;
    lab::CallMocks cm;
    cm.mock(0x005B2B40, (void*)&lab::MockZ<0x005B2B40>::fn);
    cm.mock(0x005B3060, (void*)&lab::MockPtr<0x005B3060>::fn);
    cm.sites({0x00496B13, 0x00496B21});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt, vt2;
    vt.set(36, (void*)&ssf6AF0_M36);
    vt.set(37, (void*)&ssf6AF0_M37);
    vt2.set(72, (void*)&ssf6AF0_M72);
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t recv[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recv, sizeof recv);
    for (auto& b : g_pbA) sc.add(b, sizeof b);
    lab::g_retPtrs = {nullptr, g_pbA[0], g_pbA[1], g_pbA[2], g_pbA[3]};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recv, sizeof recv);
        for (auto& b : g_pbA) lab::fill(c.rng, b, sizeof b);
        lab::putp(self, 0, vt.slot);
        lab::putp(recv, 0, vt2.slot);
        lab::putp(self, 0x6E, recv);                                    // [this+0x6E]: an unaligned dword
        if (c.rng.below(3) == 0) lab::put32(self, 0x7C, 0);                // the 0x005B2B40 / slot 36 path
        const uint32_t a1 = (c.rng.below(2) == 0) ? (uint32_t)(uintptr_t)g_pbA[c.rng.below(4)] : c.rng.u32();
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_00496af0(self, nullptr, a1, a2); });
    }
    lab::g_retPtrs.clear();
}
