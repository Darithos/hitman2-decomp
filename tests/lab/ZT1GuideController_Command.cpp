// Differential test: ZT1GuideController_Command (0x0049B8B0) against the original code. Word compare of the command with this+0x72 (zero, equal, equal in the low word only, different),
// the out pointer null or a real block; the result is a full 0 and the block written through `out` is part of the post-state.
#include "lab.h"
#include "../../src/game/ZT1GuideController_Command.cpp"

LAB_TEST(0x0049B8B0, 34, ZT1GuideController_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x0049B8B0;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t out[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        const uint32_t sel = c.rng.below(8);
        uint16_t id = (uint16_t)c.rng.u32();
        if (sel == 0) id = 0;                                           // id == 0: no answer
        lab::put32(self, 0x72, (lab::get32(self, 0x72) & 0xFFFF0000u) | id);
        uint32_t cmd = c.rng.u32();
        switch (c.rng.below(4)) {
            case 0: cmd = (cmd & 0xFFFF0000u) | id; break;              // equal low word, random high word
            case 1: cmd = id; break;                                    // exactly equal
            case 2: cmd = (cmd & 0xFFFF0000u) | (uint16_t)(id + 1u); break;   // differs by one
            default: break;                                             // random
        }
        void* o = (c.rng.below(4) == 0) ? nullptr : (void*)out;         // null out pointer on some cases
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, cmd, o); }, [&] { return h2::impl::ZT1GuideController_Command(self, nullptr, cmd, o); });
    }
}
