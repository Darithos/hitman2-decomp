// Differential test: CLevelControl23_GetCharacterType (0x004FB930) against the original code. __thiscall, one stack argument, RET 4. The id is made equal to each of the three
// (unaligned) dwords at this+0x265 / 0x269 / 0x26D in turn, also with two or three of them equal, and a random value; the full EAX (0, 1 or 2) is compared.
#include "lab.h"
#include "../../src/engine/CLevelControl23_GetCharacterType.cpp"

LAB_TEST(0x004FB930, 46, CLevelControl23_GetCharacterType) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004FB930;
    alignas(16) uint8_t self[0x280];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t v[3];
        std::memcpy(&v[0], self + 0x265, 4);
        std::memcpy(&v[1], self + 0x269, 4);
        std::memcpy(&v[2], self + 0x26D, 4);
        if (c.rng.below(5) == 0) { v[1] = v[0]; std::memcpy(self + 0x269, &v[1], 4); }      // fields equal to each other: first match wins
        if (c.rng.below(5) == 0) { v[2] = v[1]; std::memcpy(self + 0x26D, &v[2], 4); }
        uint32_t id;
        switch (c.rng.below(5)) {
            case 0: id = v[0]; break;
            case 1: id = v[1]; break;
            case 2: id = v[2]; break;
            case 3: id = v[c.rng.below(3)] ^ (1u << c.rng.below(32)); break;
            default: id = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id); }, [&] { return h2::impl::CLevelControl23_GetCharacterType(self, nullptr, id); });
    }
}
