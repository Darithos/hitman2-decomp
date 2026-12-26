// Differential test: FUN_005cc7f0 (0x005CC7F0, __thiscall, two stack arguments (signed key, start node), RET 8). Tree search step over nodes (+4 left, +8 right, +0xC signed key; this+4 root,
// this+8 end node) using the virtual lookup slot 3 (call [vt+0xC], two stack arguments (key, node)) of `this`. The slot-3 mock is a NAKED PASS-THROUGH returning its entry EAX (the left child, or
// the vtable pointer on the right-hand call: both are valid memory for the [+0xC] key read), 0, or a pool node (callee-EAX rule); the full EAX is compared. Keys come from a small signed pool so
// the < / == / > branches and the `key <= r.key` tests are all driven; start node null / root null / the end node cases included.
#include "lab.h"
#include "../../src/engine/FUN_005cc7f0.cpp"

namespace {
alignas(16) uint8_t sti_c7f0_nodes[5][0x20];
uint32_t __cdecl sti_c7f0_H3(uint32_t eaxIn, void* ecxIn, int32_t key, void* node) {
    lab::rec(3, ecxIn, (uint32_t)key, node);
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return 0;
        default: return (uint32_t)(uintptr_t)sti_c7f0_nodes[lab::ret32() % 5];
    }
}
__declspec(naked) void sti_c7f0_M3() { __asm { push dword ptr [esp + 8]
                                               push dword ptr [esp + 8]
                                               push ecx
                                               push eax
                                               call sti_c7f0_H3
                                               add  esp, 16
                                               ret  8 } }
} // namespace

LAB_TEST(0x005CC7F0, 118, FUN_005cc7f0) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t, void*);
    const Fn original = (Fn)0x005CC7F0;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t endNode[0x20];
    lab::MockVT vt;
    vt.set(3, (void*)&sti_c7f0_M3);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(endNode, sizeof endNode);
    for (auto& n : sti_c7f0_nodes) sc.add(n, sizeof n);
    static const int32_t pool[] = {-2, -1, 0, 1, 2};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, endNode, sizeof endNode);
        lab::putp(self, 0, vt.slot);
        for (auto& n : sti_c7f0_nodes) {
            lab::fill(c.rng, n, sizeof n);
            lab::put32(n, 0xC, (uint32_t)pool[c.rng.below(5)]);
            lab::putp(n, 4, c.rng.below(4) == 0 ? nullptr : (void*)sti_c7f0_nodes[c.rng.below(5)]);
            lab::putp(n, 8, c.rng.below(4) == 0 ? nullptr : (void*)sti_c7f0_nodes[c.rng.below(5)]);
        }
        lab::put32(endNode, 0xC, (uint32_t)pool[c.rng.below(5)]);       // the end node can be a start node / a visited node: give it sane links
        lab::putp(endNode, 4, c.rng.below(3) == 0 ? nullptr : (void*)sti_c7f0_nodes[c.rng.below(5)]);
        lab::putp(endNode, 8, c.rng.below(3) == 0 ? nullptr : (void*)sti_c7f0_nodes[c.rng.below(5)]);
        lab::putp(self, 4, c.rng.below(4) == 0 ? nullptr : (void*)sti_c7f0_nodes[c.rng.below(5)]);
        // the end node ([this+8]) is sometimes one of the nodes (so `node == end` is driven)
        lab::putp(self, 8, c.rng.coin() ? (void*)endNode : (void*)sti_c7f0_nodes[c.rng.below(5)]);
        void* start = nullptr;
        switch (c.rng.below(4)) {
            case 0: start = nullptr; break;
            case 1: start = lab::get32(self, 8) ? (void*)(uintptr_t)lab::get32(self, 8) : nullptr; break;
            default: start = sti_c7f0_nodes[c.rng.below(5)]; break;
        }
        const int32_t key = pool[c.rng.below(5)];
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self, key, start); },
                  [&] { return h2::impl::FUN_005cc7f0(self, nullptr, key, start); });
    }
}
