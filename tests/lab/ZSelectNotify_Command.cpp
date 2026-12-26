// Differential test: ZSelectNotify::Command (0x004A1ED0) against the original code. The low word of the id equals / differs from the word at this+0x7C (also with differing high words);
// EAX = 0, the dword at this+0x78 is written only on a match.
#include "lab.h"
#include "../../src/game/ZSelectNotify_Command.cpp"

LAB_TEST(0x004A1ED0, 23, ZSelectNotify_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004A1ED0;
    alignas(16) uint8_t self[0x90];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t w = lab::get32(self, 0x7C) & 0xFFFFu;
        uint32_t id = c.rng.u32();
        const uint32_t data = c.rng.u32();
        switch (c.rng.below(4)) {
            case 0: id = (id & 0xFFFF0000u) | w; break;
            case 1: id = w; break;
            case 2: id = (id & 0xFFFF0000u) | ((w + 1u) & 0xFFFFu); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id, data); }, [&] { return h2::impl::ZSelectNotify_Command(self, nullptr, id, data); });
    }
}
