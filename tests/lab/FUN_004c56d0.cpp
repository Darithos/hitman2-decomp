// Differential test: FUN_004c56d0 (0x004C56D0, __thiscall, one stack argument `prev`, RET 4: link a node into its owner's list after prev) against the original code. No calls. Blocks: the
// node, its owner (+0x72 head, +0x76 tail), the prev node (null in a third of the cases) and a following node (prev's next is null or this block). EAX is compared in full (the next
// node, or the owner when there is none), as is every written block.
#include "lab.h"
#include "../../src/engine/FUN_004c56d0.cpp"

LAB_TEST(0x004C56D0, 56, FUN_004c56d0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004C56D0;
    alignas(16) uint8_t node[0x40], owner[0x100], prev[0x40], nx[0x40];
    lab::Scene sc;
    sc.add(node, sizeof node);
    sc.add(owner, sizeof owner);
    sc.add(prev, sizeof prev);
    sc.add(nx, sizeof nx);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, node, sizeof node);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, prev, sizeof prev);
        lab::fill(c.rng, nx, sizeof nx);
        lab::putp(node, 0x10, owner);
        lab::put32(prev, 0xC, c.rng.below(2) == 0 ? 0u : (uint32_t)(uintptr_t)nx);   // prev->next
        lab::put32(owner, 0x72, c.rng.below(2) == 0 ? 0u : (uint32_t)(uintptr_t)nx); // owner head
        void* p = c.rng.below(3) == 0 ? nullptr : prev;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(node, p); }, [&] { return h2::impl::FUN_004c56d0(node, nullptr, p); });
    }
}
