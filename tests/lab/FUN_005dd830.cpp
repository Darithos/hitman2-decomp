// Differential test: FUN_005dd830 (0x005DD830, __thiscall(out, key), RET 8): lower-bound walk of a binary tree. Nodes are acyclic (children point to later nodes or 0), key ranges are random
// numbers (memcmp 0x006191A0 is a __cdecl 3-argument mock at site 0x005DD871, 0 one time in three), so the walk goes left / right / ends in every combination. EAX = out.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005dd830.cpp"

namespace {
uint32_t __cdecl T5DD830Cmp(uint32_t a, uint32_t b, uint32_t n) {
    lab::rec(0x006191A0, nullptr, a, b, n);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : r;
}
} // namespace

LAB_TEST(0x005DD830, 126, FUN_005dd830) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005DD830;
    lab::CallMocks cm;
    cm.mock(0x006191A0, (void*)&T5DD830Cmp);
    cm.sites({0x005DD871});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t hold[8];       // [this] = header
    alignas(16) uint8_t hdr[0x10];
    alignas(16) uint8_t nodes[6][0x20];
    alignas(16) uint8_t key[8];
    alignas(16) uint8_t out[8];
    lab::Scene sc;
    sc.add(hold, sizeof hold);
    sc.add(hdr, sizeof hdr);
    sc.add(nodes, sizeof nodes);
    sc.add(key, sizeof key);
    sc.add(out, sizeof out);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, hold, sizeof hold);
        lab::fill(c.rng, hdr, sizeof hdr);
        lab::fill(c.rng, nodes, sizeof nodes);
        lab::fill(c.rng, key, sizeof key);
        lab::fill(c.rng, out, sizeof out);
        h2::wr<uint32_t>(hold, 0, (uint32_t)(uintptr_t)hdr);
        h2::wr<uint32_t>(hdr, 1, c.rng.below(5) == 0 ? 0u : (uint32_t)(uintptr_t)nodes[0]);
        for (int n = 0; n < 6; ++n) {
            for (int side = 5; side <= 9; side += 4) {
                const uint32_t j = c.rng.below(8);
                h2::wr<uint32_t>(nodes[n], side, (j > (uint32_t)n && j < 6) ? (uint32_t)(uintptr_t)nodes[j] : 0u);
            }
            const uint32_t nb = c.rng.u32();
            h2::wr<uint32_t>(nodes[n], 0xd, nb);
            h2::wr<uint32_t>(nodes[n], 0x11, nb + c.rng.below(6));
        }
        const uint32_t kb = c.rng.u32();
        h2::wr<uint32_t>(key, 0, kb);
        h2::wr<uint32_t>(key, 4, kb + c.rng.below(6));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(hold, (uint32_t)(uintptr_t)out, (uint32_t)(uintptr_t)key); },
                  [&] { return h2::impl::FUN_005dd830(hold, nullptr, (uint32_t)(uintptr_t)out, (uint32_t)(uintptr_t)key); });
    }
}
