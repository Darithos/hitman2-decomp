// Differential test: ZEventBase_Command (0x004CCDC0) against the original code. The message word is compared with the word at this+0x9F (equal, differing in the low word, differing only in the
// HIGH word of the argument: a word compare must still match); on a match slot 3 of the object at this+0x72 (vtable pointer stored at this+0x72, RET 4) is called with the dword the second
// argument points at. The mock logs ECX (= this+0x72) and its argument. EAX = 0 compared in full.
#include "lab.h"
#include "../../src/game/ZEventBase_Command.cpp"

LAB_TEST(0x004CCDC0, 35, ZEventBase_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004CCDC0;
    lab::MockVT vt;
    vt.set(3, (void*)&lab::MockU32<3, uint32_t>::fn);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t data[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(data, sizeof data);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, data, sizeof data);
        lab::putp(self, 0x72, vt.slot);
        uint32_t msg = c.rng.u32();
        uint16_t w;
        memcpy(&w, self + 0x9F, 2);
        switch (i & 3) {
            case 0: msg = (msg & 0xFFFF0000u) | w; break;          // equal low word, random high word
            case 1: msg = (msg & 0xFFFF0000u) | (uint16_t)(w + 1); break;
            case 2: msg = (msg & 0xFFFF0000u) | w; msg ^= 0x00010000u; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, msg, data); }, [&] { return h2::impl::ZEventBase_Command(self, nullptr, msg, data); });
    }
}
