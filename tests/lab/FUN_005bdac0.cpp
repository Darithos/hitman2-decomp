// Differential test: FUN_005bdac0 (0x005BDAC0, __thiscall without stack arguments, plain RET): walk a node chain ([this+0x54] child, flags dword at [[node+0xC]+0x23] / 0x200002 when
// there is no child, parent [this+0x50] -> its [+0x54]); the loop calls vtable slots 115 (0x1CC, one stack argument 0x100020), 188 (0x2F0), 189 (0x2F4) and 9 (0x24) of each node; slots
// 115/188/189 are mocked with random AL results (junk in the upper bits), slot 9 is a NAKED PASS-THROUGH mock that returns its entry EAX (= the node's vtable pointer; the vtable's dword 0
// points at the vtable itself, so that value is a usable "node"), zero, or one of four nodes (callee-EAX rule). EAX compared in full. Alignment filler lea ebx,[ebx] at 0x005BDAEA (6 bytes)
// is executed by the original and skipped by ours (reported).
#include "lab.h"
#include "../../src/engine/FUN_005bdac0.cpp"

namespace {
alignas(16) uint8_t sti_dac0_nodes[4][0x40];
uint32_t __cdecl sti_dac0_H9(uint32_t eaxIn, void* ecxIn) {
    lab::rec(9, ecxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return 0;
        default: return (uint32_t)(uintptr_t)sti_dac0_nodes[lab::ret32() % 4];
    }
}
__declspec(naked) void sti_dac0_M9() { __asm { push ecx
                                               push eax
                                               call sti_dac0_H9
                                               add  esp, 8
                                               ret } }
} // namespace

LAB_TEST(0x005BDAC0, 116, FUN_005bdac0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005BDAC0;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t parent[0x80];
    alignas(16) uint8_t info[4][0x40];
    lab::MockVT vt;
    vt.set(0, vt.slot);   // dword 0 of the vtable = the vtable itself: a passed-through vtable pointer is a valid node
    vt.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    vt.set(188, (void*)&lab::MockBool<188>::fn);
    vt.set(189, (void*)&lab::MockBool<189>::fn);
    vt.set(9, (void*)&sti_dac0_M9);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(parent, sizeof parent);
    for (auto& n : sti_dac0_nodes) sc.add(n, sizeof n);
    for (auto& n : info) sc.add(n, sizeof n);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, parent, sizeof parent);
        for (int n = 0; n < 4; ++n) {
            lab::fill(c.rng, sti_dac0_nodes[n], sizeof sti_dac0_nodes[n]);
            lab::fill(c.rng, info[n], sizeof info[n]);
            lab::putp(sti_dac0_nodes[n], 0, vt.slot);
            lab::putp(sti_dac0_nodes[n], 0xC, info[n]);
            if (c.rng.coin()) info[n][0x25] |= 0x10; else info[n][0x25] &= (uint8_t)~0x10;      // flag 0x100000 of the dword at +0x23
        }
        const uint32_t pc = c.rng.below(8);
        lab::putp(self, 0x54, pc < 5 ? (void*)sti_dac0_nodes[c.rng.below(4)] : nullptr);
        lab::putp(self, 0x50, pc == 5 ? nullptr : (void*)parent);
        lab::putp(parent, 0x54, c.rng.below(5) == 0 ? nullptr : (void*)sti_dac0_nodes[c.rng.below(4)]);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_005bdac0(self, nullptr); });
    }
}
