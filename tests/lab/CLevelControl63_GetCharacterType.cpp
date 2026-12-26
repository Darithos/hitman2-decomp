// Differential test: CLevelControl63_GetCharacterType (0x00501890, thiscall, RET 4) against the original code. No call. The id is driven equal to the dword at this+0x275, one bit away
// and random; EAX (0 or 2) is compared in full.
#include "lab.h"
#include "../../src/engine/CLevelControl63_GetCharacterType.cpp"

LAB_TEST(0x00501890, 26, CLevelControl63_GetCharacterType) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00501890;
    alignas(16) uint8_t self[0x300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t id = c.rng.u32();
        switch (c.rng.below(3)) {
            case 0: id = lab::get32(self, 0x275); break;
            case 1: id = lab::get32(self, 0x275) ^ (1u << c.rng.below(32)); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id); }, [&] { return h2::impl::CLevelControl63_GetCharacterType(self, nullptr, id); });
    }
}
