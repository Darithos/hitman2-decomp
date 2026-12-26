// Differential test: FUN_0042c800 (0x0042C800, 63 bytes, __thiscall, no argument, plain RET) against the original code. One 0x100-byte arena holds the node
// (at +0x40) and the neighbours; prev / next are each drawn from {0, arena+0x80, arena+0xA0, the node itself, node-4, node+4}: node-4 as prev makes the first
// store (`[prev+0x14]`) overwrite the node's own prev link (node+0x10), and node+4 / node-4 as next alias the second store, so the re-reads matter.
// The list globals 0x006A8C6C (head) / 0x006A8C70 (tail) are one declared 8-byte global, random before each call, compared afterwards. EAX compared in full.
// Size 63 checked against the exe bytes with capstone: the plain RET at 0x0042C83E (end of the tail path) is the last byte.
#include "lab.h"
#include "../../src/engine/FUN_0042c800.cpp"

LAB_TEST(0x0042C800, 63, FUN_0042c800) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0042C800;
    alignas(16) uint8_t arena[0x100];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.global(0x006A8C6C, 8);
    uint8_t* const node = arena + 0x40;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        sc.randomizeGlobals(c.rng);
        uint8_t* const choice[6] = {nullptr, arena + 0x80, arena + 0xA0, node, node - 4, node + 4};
        uint8_t* const prev = choice[c.rng.below(6)];
        uint8_t* const next = choice[c.rng.below(6)];
        lab::putp(node, 0x10, prev);
        lab::putp(node, 0x14, next);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(node); },
                  [&] { return h2::impl::FUN_0042c800(node, nullptr); });
    }
}
