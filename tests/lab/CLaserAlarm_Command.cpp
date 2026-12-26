// Differential test: CLaserAlarm_Command (0x004FCC50) against the original code. The command id's low WORD is compared with the word at [this+0x72] (driven equal / different, with random
// upper halves in the argument and in the neighbouring bytes so a dword compare shows); when equal and the box pointer at [this+0x6E] is non-null, slot 127 (+0x1FC) of the box's vtable
// is called with the one stack argument 1 (a mock with `ret 4`, like the real scalar-deleting-destructor targets); the null-box case is driven too. EAX is 0 in full on every path.
#include "lab.h"
#include "../../src/game/CLaserAlarm_Command.cpp"

LAB_TEST(0x004FCC50, 33, CLaserAlarm_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004FCC50;
    lab::MockVT vtBox;
    vtBox.set(127, (void*)&lab::MockU32<127, uint32_t>::fn);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t box[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(box, sizeof box);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, box, sizeof box);
        lab::putp(box, 0, vtBox.slot);
        if (c.rng.below(4) != 0) lab::putp(self, 0x6E, box); else lab::put32(self, 0x6E, 0u);
        const uint32_t word = lab::get32(self, 0x72) & 0xFFFFu;
        uint32_t a1 = c.rng.u32();
        switch (c.rng.below(3)) {
            case 0: a1 = (a1 & 0xFFFF0000u) | word; break;           // equal low word, random upper half
            case 1: a1 = (a1 & 0xFFFF0000u) | ((word + 1u) & 0xFFFFu); break;
            default: break;
        }
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::CLaserAlarm_Command(self, nullptr, a1, a2); });
    }
}
