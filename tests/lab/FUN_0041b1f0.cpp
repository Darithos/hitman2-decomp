// Differential test: FUN_0041b1f0 (0x0041B1F0) against the original code: pop the head of the list [this+0x2C] (link at +4). Empty list (EAX = 0, the original writes EAX from the
//   null head), a head whose link is null / another node (EAX = the new head, stored back).
#include "lab.h"
#include "../../src/engine/FUN_0041b1f0.cpp"

LAB_TEST(0x0041B1F0, 14, FUN_0041b1f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0041B1F0;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t nodes[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(nodes, sizeof nodes);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, nodes, sizeof nodes);
        const uint32_t kind = c.rng.below(4);
        if (kind == 0) lab::put32(self, 0x2C, 0);
        else lab::putp(self, 0x2C, nodes + 8 * c.rng.below(4));
        if (kind == 1) lab::put32(nodes, 4 + 8 * c.rng.below(4), 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0041b1f0(self, nullptr); });
    }
}
