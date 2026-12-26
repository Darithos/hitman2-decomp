// Differential test: CCutSequence_Command (0x0048FF20, __thiscall, two arguments, RET 8) against the original code. The low word of the first argument is compared with the word at
// this+0x7B (equal in about half of the cases, with random junk in the argument's high word; off by one in others); on equality this+0x72 is stored through the second argument (a
// mock block, always valid so a wrong store shows in the post-state). EAX = 0 in full.
#include "lab.h"
#include "../../src/game/CCutSequence_Command.cpp"

LAB_TEST(0x0048FF20, 25, CCutSequence_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x0048FF20;
    alignas(16) uint8_t self[0xA0];
    alignas(16) uint8_t out[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        uint16_t w;
        memcpy(&w, self + 0x7B, 2);
        uint32_t id = c.rng.u32();
        switch (c.rng.below(4)) {
            case 0: case 1: id = (id & 0xFFFF0000u) | w; break;                         // equal low word, random high word
            case 2: id = (id & 0xFFFF0000u) | (uint16_t)(w + 1); break;                 // off by one
            default: id = (id & 0xFFFF0000u) | (uint16_t)(w ^ (1u << c.rng.below(16))); break;   // one bit different
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id, out); }, [&] { return h2::impl::CCutSequence_Command(self, nullptr, id, out); });
    }
}
