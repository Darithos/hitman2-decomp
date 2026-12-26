// Differential test: FUN_004fd1a0 (0x004FD1A0) against the original code. __thiscall, two stack arguments (RET 8). The unaligned word at this+0x263 is compared with the low word of the
// first argument (driven equal about half of the time, and different in the high word only / in the low word only); 0x004FD290 (__thiscall, no stack argument) and 0x005063E0
// (__thiscall, two stack arguments, RET 8) are mocked and log ECX and their arguments. EAX = the result of 0x005063E0 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004fd1a0.cpp"

LAB_TEST(0x004FD1A0, 40, FUN_004fd1a0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004FD1A0;
    lab::CallMocks cm;
    cm.mock(0x004FD290, (void*)&lab::MockU32<0x004FD290>::fn);
    cm.mock(0x005063E0, (void*)&lab::MockU32<0x005063E0, uint32_t, uint32_t>::fn);
    cm.sites({0x004FD1B1, 0x004FD1BE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a = c.rng.u32();
        const uint32_t b = c.rng.u32();
        const uint32_t mode = c.rng.below(4);
        const uint16_t w = static_cast<uint16_t>(a);
        if (mode == 0) { memcpy(self + 0x263, &w, 2); }                                                    // equal words
        else if (mode == 1) { memcpy(self + 0x263, &w, 2); a ^= 0x00010000u << c.rng.below(15); }          // equal low words, different high word: still equal
        else if (mode == 2) { const uint16_t d = static_cast<uint16_t>(w ^ (1u << c.rng.below(16))); memcpy(self + 0x263, &d, 2); }   // differs in one bit
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::FUN_004fd1a0(self, nullptr, a, b); });
    }
}
