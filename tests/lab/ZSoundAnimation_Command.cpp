// Differential test: ZSoundAnimation::Command (0x004A7720) against the original code. Slot 22 (call [vt+0x58], one stack argument 0x10, RET 4) is mocked; the id's low word equals /
// differs from the word at this+0x72. EAX = 0 whatever the mock returns.
#include "lab.h"
#include "../../src/game/ZSoundAnimation_Command.cpp"

LAB_TEST(0x004A7720, 30, ZSoundAnimation_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004A7720;
    lab::MockVT vt;
    vt.set(22, (void*)&lab::MockU32<22, uint32_t>::fn);
    alignas(16) uint8_t self[0x90];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t w = lab::get32(self, 0x72) & 0xFFFFu;
        uint32_t id = c.rng.u32();
        const uint32_t data = c.rng.u32();
        switch (c.rng.below(4)) {
            case 0: id = (id & 0xFFFF0000u) | w; break;
            case 1: id = w; break;
            case 2: id = (id & 0xFFFF0000u) | ((w + 1u) & 0xFFFFu); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id, data); }, [&] { return h2::impl::ZSoundAnimation_Command(self, nullptr, id, data); });
    }
}
