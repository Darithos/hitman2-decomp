// Differential test: ZEventRelay_Command (0x004D4E60) against the original code. __thiscall, RET 8, EAX = 0 always (full EAX compared). The relay call 0x004D4E80 (__thiscall, one stack
// argument, RET 4) is mocked at its site 0x004D4E70; it logs ECX and the argument. The word at +0x72 is made equal to the low word of the command in about half of the cases (the high word of
// the command slot is random: the original ignores it).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZEventRelay_Command.cpp"

LAB_TEST(0x004D4E60, 26, ZEventRelay_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004D4E60;
    lab::CallMocks cm;
    cm.mock(0x004D4E80, (void*)&lab::MockU32<0x004D4E80, uint32_t>::fn);
    cm.sites({0x004D4E70});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t cmd = c.rng.u32();
        if (c.rng.below(2) == 0) {
            const uint16_t w = static_cast<uint16_t>(cmd);
            std::memcpy(self + 0x72, &w, 2);
        } else if (c.rng.below(4) == 0) {
            const uint16_t w = static_cast<uint16_t>(cmd) ^ 1u;      // off by one bit: must not match
            std::memcpy(self + 0x72, &w, 2);
        }
        const uint32_t msg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, cmd, msg); }, [&] { return h2::impl::ZEventRelay_Command(self, nullptr, cmd, msg); });
    }
}
