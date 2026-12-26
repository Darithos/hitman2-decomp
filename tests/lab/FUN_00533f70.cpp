// Differential test: FUN_00533f70 (0x00533F70, plain RET) against the original code. Slot 0 of the object's vtable is a NAKED mock (no stack argument) that logs ECX and returns either a
// node block or its ENTRY EAX unchanged (= the vtable pointer: the vtable's dword at +0x50 = slot 20 then acts as the first-child pointer, which the test sets to a child chain or 0, so
// the preload of EAX is observable). The children chain is built from mock blocks (+0x54 value, +0x60 next); IsDerivedFrom 0x005BDB40 (__thiscall, 1 stack argument, AL result only) is mocked
// with MockBool (random junk in EAX bits 8..31) and logs ECX and the class id. The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00533f70.cpp"

namespace {
alignas(16) uint8_t g_nodeBlk[0x80];                       // the node returned by slot 0 (children list head at +0x50)
uint32_t __cdecl M0_H(void* self, uint32_t eaxIn) {
    lab::rec(0, self);
    return (lab::ret32() & 1) ? eaxIn : (uint32_t)(uintptr_t)g_nodeBlk;
}
__declspec(naked) void M0() { __asm push eax __asm push ecx __asm call M0_H __asm add esp, 8 __asm ret }
} // namespace

LAB_TEST(0x00533F70, 48, FUN_00533f70) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00533F70;
    lab::CallMocks cm;
    cm.mock(0x005BDB40, (void*)&lab::MockBool<0x005BDB40, uint32_t>::fn);
    cm.sites({0x00533F87});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(0, (void*)&M0);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t kid[4][0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_nodeBlk, sizeof g_nodeBlk);
    for (auto& k : kid) sc.add(k, sizeof k);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_nodeBlk, sizeof g_nodeBlk);
        for (auto& k : kid) lab::fill(c.rng, k, sizeof k);
        lab::putp(self, 0, vt.slot);
        const unsigned n = c.rng.below(5);                                     // 0..4 children in the chain
        for (unsigned j = 0; j < 4; ++j) lab::putp(kid[j], 0x60, j + 1 < n ? (void*)kid[j + 1] : nullptr);
        void* const head = n ? (void*)kid[0] : nullptr;
        lab::putp(g_nodeBlk, 0x50, head);
        lab::putp((void*)vt.slot, 0x50, head);                                 // the vtable's slot 20 doubles as the child list head when slot 0 returns its entry EAX
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00533f70(self, nullptr); });
    }
}
