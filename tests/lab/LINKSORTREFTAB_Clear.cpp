// Differential test: LINKSORTREFTAB_Clear (0x005AF8A0, __thiscall, no stack argument, plain RET) against the original code. `this` has a mock vtable (slot 25 = 0x64/4: the per-node release call,
// one argument); the owned sub-object at this+0x24 has its own mock vtable (slot 0: the deleting destructor, one argument 1). Both are NAKED pass-through mocks that log their entry EAX
// (the vtable pointer resp. the node pointer: the callee-EAX preload) and return the entry EAX / AL-patched / random, so the full EAX (the last callee's result, or the CALLER's EAX when
// nothing is called: EaxThunk / entryEax) is compared. Cases: with / without the sub-object, 0..6 nodes in the list (each node's next pointer at +4).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/LINKSORTREFTAB_Clear.cpp"

namespace {
uint32_t __cdecl PT1_H(uint32_t slot, uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(slot, ecxIn, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void MockObjVf0() { __asm { push dword ptr [esp + 4]
                                              push ecx
                                              push eax
                                              push 0x1000
                                              call PT1_H
                                              add  esp, 16
                                              ret  4 } }
__declspec(naked) void MockSelfVf25() { __asm { push dword ptr [esp + 4]
                                                push ecx
                                                push eax
                                                push 25
                                                call PT1_H
                                                add  esp, 16
                                                ret  4 } }
}

LAB_TEST(0x005AF8A0, 66, LINKSORTREFTAB_Clear) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005AF8A0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t obj[0x20];
    alignas(16) uint8_t nodes[6][0x10];
    lab::MockVT vtSelf, vtObj;
    vtSelf.set(25, (void*)&MockSelfVf25);
    vtObj.set(0, (void*)&MockObjVf0);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (auto& n : nodes) sc.add(n, sizeof n);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(obj, 0, vtObj.slot);
        const bool hasObj = c.rng.below(3) != 0;
        lab::put32(self, 0x24, hasObj ? (uint32_t)(uintptr_t)obj : 0u);
        const uint32_t cnt = (i < 7) ? (uint32_t)i % 7 : c.rng.below(7);       // 0 .. 6 nodes
        for (uint32_t n = 0; n < 6; ++n) {
            lab::fill(c.rng, nodes[n], sizeof nodes[n]);
            lab::put32(nodes[n], 4, (n + 1 < cnt) ? (uint32_t)(uintptr_t)nodes[n + 1] : 0u);
        }
        lab::put32(self, 4, cnt ? (uint32_t)(uintptr_t)nodes[0] : 0u);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::LINKSORTREFTAB_Clear(self, k); });
    }
}
