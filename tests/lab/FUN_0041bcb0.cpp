// Differential test: FUN_0041bcb0 (0x0041BCB0) against the original code (__thiscall, one argument, RET 4): doubly linked list unlink, EAX = the node (no next) or the node's prev field.
// No calls. The node's prev / next fields point into a small arena: null, two other blocks, and ALIASING choices (prev = node-4 makes the store prev->0x10 hit node->0xC, next = node+4 makes
// next->0xC hit node->0x10, ...) so the order of the reads and writes is checked as well. The head pointer field this+0xA04 is written on the no-prev path.
#include "lab.h"
#include "../../src/engine/FUN_0041bcb0.cpp"

LAB_TEST(0x0041BCB0, 44, FUN_0041bcb0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0041BCB0;
    alignas(16) uint8_t self[0xB00];
    alignas(16) uint8_t arena[0x400];
    uint8_t* const node = arena + 0x100;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arena, sizeof arena);
        uint8_t* const cand[] = {nullptr, arena + 0x200, arena + 0x300, node - 4, node - 0x10, node + 4, node - 0xC, node, arena + 0x20};
        uint8_t* prev = cand[c.rng.below(sizeof cand / sizeof cand[0])];
        uint8_t* next = cand[c.rng.below(sizeof cand / sizeof cand[0])];
        if (c.rng.below(3) == 0) prev = nullptr;
        if (c.rng.below(3) == 0) next = nullptr;
        lab::putp(node, 0xC, prev);
        lab::putp(node, 0x10, next);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, node); }, [&] { return h2::impl::FUN_0041bcb0(self, nullptr, node); });
    }
}
