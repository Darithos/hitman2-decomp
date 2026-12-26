// Differential test: FUN_004c5690 (0x004C5690, __thiscall, no argument, plain RET: unlink a node of a doubly linked list) against the original code. No calls. Blocks: the node, its owner
// (+0x72 head, +0x76 tail, +0x7A cursor), a prev node and a next node (all in the Scene, filled with random bytes). Driven: prev null / set, next null / set, cursor == node / not.
// EAX (next, or prev when next is null) and every written block are compared.
#include "lab.h"
#include "../../src/engine/FUN_004c5690.cpp"

LAB_TEST(0x004C5690, 59, FUN_004c5690) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004C5690;
    alignas(16) uint8_t node[0x40], owner[0x100], prev[0x40], next[0x40];
    lab::Scene sc;
    sc.add(node, sizeof node);
    sc.add(owner, sizeof owner);
    sc.add(prev, sizeof prev);
    sc.add(next, sizeof next);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, node, sizeof node);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, prev, sizeof prev);
        lab::fill(c.rng, next, sizeof next);
        lab::putp(node, 0x10, owner);
        lab::put32(node, 8, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)prev);
        lab::put32(node, 0xC, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)next);
        if (c.rng.below(2) == 0) lab::putp(owner, 0x7A, node);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(node); }, [&] { return h2::impl::FUN_004c5690(node, nullptr); });
    }
}
