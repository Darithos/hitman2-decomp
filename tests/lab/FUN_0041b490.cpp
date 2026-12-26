// Differential test: FUN_0041b490 (0x0041B490) against the original code: walk the list [this+0x18] (link = node dword 0) calling slot 32 (target 0x0041B430, __thiscall, RET 4) per node.
//   Slot 32 is a NAKED mock that, like the real target, leaves a PARTIAL EAX (AL scripted, bits 8..31 either the EAX it was entered with = the vtable pointer that the original loads with
//   `mov eax,[edi]` before the call, or random junk). The original is entered with a random EAX K (lab::EaxThunk), ours gets K as entryEax; the empty list returns K, a non-empty
//   list the last call's EAX. The full EAX is compared, so the reimplementation must call through the preload thunk. Lists of 0..8 nodes (links only go forward: finite).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0041b490.cpp"

namespace {
uint32_t __cdecl H32(void* ecxIn, uint32_t eaxIn, uint32_t a1) {
    lab::rec(32u, ecxIn, a1);
    const uint32_t r = lab::ret32();
    uint32_t al = (r >> 8) & 0xFFu;
    if ((r & 3) == 0) al = 0; else if (al == 0) al = 1;
    const uint32_t upper = (r & 4) ? (eaxIn & 0xFFFFFF00u) : (lab::ret32() & 0xFFFFFF00u);
    return upper | al;
}
__declspec(naked) void MockSlot32() {         // __thiscall, 1 stack argument, RET 4; passes the entry EAX to H32
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H32
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0041B490, 36, FUN_0041b490) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0041B490);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(32, (void*)&MockSlot32);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t nodes[8 * 0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(nodes, sizeof nodes);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, nodes, sizeof nodes);
        lab::putp(self, 0, vt.slot);
        for (int n = 0; n < 8; ++n) {                              // node n links to a later node or ends the list
            const uint32_t nx = n + 1 + c.rng.below(8);
            lab::put32(nodes, n * 0x20, (nx >= 8 || c.rng.below(4) == 0) ? 0u : (uint32_t)(uintptr_t)(nodes + nx * 0x20));
        }
        if (c.rng.below(5) == 0) lab::put32(self, 0x18, 0);
        else lab::putp(self, 0x18, nodes + c.rng.below(8) * 0x20);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0041b490(self, k); });
    }
}
