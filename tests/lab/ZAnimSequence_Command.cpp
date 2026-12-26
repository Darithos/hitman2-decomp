// Differential test: ZAnimSequence::Command (0x004B2630) against the original code. The word at this+0x72 is compared with the low word of the first argument
// (equal / differing in the high word only / differing in the low word); the callee 0x004B25D0 (__thiscall, no argument) is mocked at its call site 0x004B263B.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZAnimSequence_Command.cpp"

LAB_TEST(0x004B2630, 24, ZAnimSequence_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004B2630;
    lab::CallMocks cm;
    cm.mock(0x004B25D0, (void*)&lab::MockU32<0x004B25D0>::fn);
    cm.sites({0x004B263B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t w = lab::get32(self, 0x72) & 0xFFFFu;
        uint32_t id = c.rng.u32(), data = c.rng.u32();
        switch (c.rng.below(4)) {
            case 0: id = (id & 0xFFFF0000u) | w; break;           // equal low word, random high word
            case 1: id = w; break;                                 // exactly equal
            case 2: id = (id & 0xFFFF0000u) | ((w + 1u) & 0xFFFFu); break;   // low word differs by one
            default: break;                                        // random
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id, data); }, [&] { return h2::impl::ZAnimSequence_Command(self, nullptr, id, data); });
    }
}
