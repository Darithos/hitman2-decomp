// Differential test: CLevelControl71_Command (0x00501F50, thiscall, RET 8) against the original code. The tail jump 0x005063E0 (thiscall, two stack arguments, RET 8, returns 0 in the
// real code; the mock returns a random full EAX so a wrong return path shows) is mocked at its jmp site 0x00501F66; it logs ECX and both arguments. The 16-bit compare of the command with
// this+0x266 is driven equal / equal in the low word only / one bit apart / random.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CLevelControl71_Command.cpp"

LAB_TEST(0x00501F50, 27, CLevelControl71_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00501F50;
    lab::CallMocks cm;
    cm.mock(0x005063E0, (void*)&lab::MockU32<0x005063E0, uint32_t, uint32_t>::fn);
    cm.sites({0x00501F66});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint16_t w = static_cast<uint16_t>(lab::get32(self, 0x266));
        uint32_t cmd = c.rng.u32();
        switch (c.rng.below(4)) {
            case 0: cmd = w; break;
            case 1: cmd = (cmd & 0xFFFF0000u) | w; break;
            case 2: cmd = static_cast<uint32_t>(w ^ (1u << c.rng.below(16))); break;
            default: break;
        }
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, cmd, arg); }, [&] { return h2::impl::CLevelControl71_Command(self, nullptr, cmd, arg); });
    }
}
