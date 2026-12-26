// Differential test: FUN_004d5cf0 (0x004D5CF0) against the original code. __thiscall, RET 8, EAX = 0 always (full EAX compared). The apply call 0x004D5D30 (__thiscall, one stack argument,
// RET 4) is mocked at both sites (0x004D5D01, 0x004D5D17). The words at +0x77 / +0x79 are made equal to the low word of the command in separate cases (first only, second only, both, none,
// off by one bit); the high word of the command slot is random. The byte written at +0x76 is part of the compared post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004d5cf0.cpp"

LAB_TEST(0x004D5CF0, 49, FUN_004d5cf0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004D5CF0;
    lab::CallMocks cm;
    cm.mock(0x004D5D30, (void*)&lab::MockU32<0x004D5D30, uint32_t>::fn);
    cm.sites({0x004D5D01, 0x004D5D17});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t cmd = c.rng.u32();
        const uint16_t w = static_cast<uint16_t>(cmd);
        const uint16_t wn = static_cast<uint16_t>(w ^ (1u << c.rng.below(16)));
        switch (c.rng.below(6)) {
            case 0: std::memcpy(self + 0x77, &w, 2); break;                                         // first word matches
            case 1: std::memcpy(self + 0x79, &w, 2); break;                                         // second word matches
            case 2: std::memcpy(self + 0x77, &w, 2); std::memcpy(self + 0x79, &w, 2); break;        // both match: the first wins
            case 3: std::memcpy(self + 0x77, &wn, 2); std::memcpy(self + 0x79, &wn, 2); break;      // one bit off: neither
            default: break;                                                                         // random: neither
        }
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, cmd, a2); }, [&] { return h2::impl::FUN_004d5cf0(self, nullptr, cmd, a2); });
    }
}
