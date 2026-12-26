// Differential test: ZRelayMessage_Command (0x004A1340, RET 8) against the original code. The target object at this+0x6E has a mock vtable: slot 71 (RET 12, three stack arguments:
// the dword at +0x76, the zero-extended word at +0x74, the second argument) logs this and all arguments. The id argument is driven equal to the stored word in its low 16 bits
// (with random high bits: only the low 16 are compared), off by one, and random. EAX = 0 is compared in full.
#include "lab.h"
#include "../../src/game/ZRelayMessage_Command.cpp"

LAB_TEST(0x004A1340, 47, ZRelayMessage_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004A1340;
    lab::MockVT vt;
    vt.set(71, (void*)&lab::MockU32<71, uint32_t, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x90];
    alignas(16) uint8_t target[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(target, sizeof target);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, target, sizeof target);
        lab::putp(target, 0, vt.slot);
        lab::putp(self, 0x6E, target);
        const uint16_t stored = static_cast<uint16_t>(lab::get32(self, 0x72));
        uint32_t id = c.rng.u32();
        switch (i % 4) {
            case 0: id = (id & 0xFFFF0000u) | stored; break;             // equal low word, random high word
            case 1: id = stored; break;
            case 2: id = (id & 0xFFFF0000u) | static_cast<uint16_t>(stored + 1); break;
            default: break;
        }
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id, a2); }, [&] { return h2::impl::ZRelayMessage_Command(self, nullptr, id, a2); });
    }
}
