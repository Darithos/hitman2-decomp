// Differential test: FUN_0048f970 (0x0048F970, __thiscall, two stack arguments, RET 8) against the original code. Slots 33 (+0x84) and 34 (+0x88) of this's own vtable are mocked (ECX = this,
// no stack argument); they return random EAX (the original discards it and returns 0). The words at this+0x7E / this+0x80 and the low word of the first argument are driven equal
// / unequal (also with different high words in the argument, which must not matter). EAX = 0 compared in full; the second argument is random and unused.
#include "lab.h"
#include "../../src/engine/FUN_0048f970.cpp"

LAB_TEST(0x0048F970, 46, FUN_0048f970) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0048F970;
    lab::MockVT vt;
    vt.set(33, (void*)&lab::MockU32<33>::fn);
    vt.set(34, (void*)&lab::MockU32<34>::fn);
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        uint32_t id = c.rng.u32();
        switch (c.rng.below(5)) {
            case 0: id = (id & 0xFFFF0000u) | lab::get32(self, 0x7E) % 0x10000u; break;             // equals word 0x7E (high word random)
            case 1: id = (id & 0xFFFF0000u) | (lab::get32(self, 0x80) & 0xFFFFu); break;             // equals word 0x80
            case 2: lab::put32(self, 0x80, lab::get32(self, 0x7E)); id = (id & 0xFFFF0000u) | (lab::get32(self, 0x7E) & 0xFFFFu); break;   // both equal: the first wins
            default: break;                                                                          // usually neither
        }
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id, a2); }, [&] { return h2::impl::FUN_0048f970(self, nullptr, id, a2); });
    }
}
