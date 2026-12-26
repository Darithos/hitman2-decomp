// Differential test: FUN_0041ba50 (0x0041BA50) against the original code: free every block of the list [this+0x18]: vtable slot 3 (target 0x0041B8B0, __thiscall, RET 4, one stack
//   argument = node+0x20) is called until [this+0x18] reads 0. The slot mock UNLINKS the node (it stores the node's link, dword 0 of the node = arg-0x20, into [this+0x18]), so the
//   head must be RE-READ after every call. EAX = 0 on every path. Lists of 0..8 nodes (links only go forward).
#include "lab.h"
#include "../../src/engine/FUN_0041ba50.cpp"

namespace {
uint32_t __fastcall MockSlot3(void* self, void*, uint32_t a1) {
    lab::rec(3u, self, a1);
    lab::put32(self, 0x18, lab::get32((const void*)(uintptr_t)(a1 - 0x20), 0));       // unlink: [this+0x18] = node->next
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0041BA50, 36, FUN_0041ba50) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0041BA50;
    lab::MockVT vt;
    vt.set(3, (void*)&MockSlot3);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t nodes[8 * 0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(nodes, sizeof nodes);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, nodes, sizeof nodes);
        lab::putp(self, 0, vt.slot);
        for (int n = 0; n < 8; ++n) {
            const uint32_t nx = n + 1 + c.rng.below(8);
            lab::put32(nodes, n * 0x40, (nx >= 8 || c.rng.below(4) == 0) ? 0u : (uint32_t)(uintptr_t)(nodes + nx * 0x40));
        }
        if (c.rng.below(5) == 0) lab::put32(self, 0x18, 0);
        else lab::putp(self, 0x18, nodes + c.rng.below(8) * 0x40);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0041ba50(self, nullptr); });
    }
}
