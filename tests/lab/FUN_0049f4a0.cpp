// Differential test: FUN_0049f4a0 (0x0049F4A0) against the original code (__thiscall, two stack arguments, RET 8). The LOW WORD of a1 is compared with the word this->0x86 (the high
// word of a1 is random: a dword compare would fail); on equality, a non-null this->0x6E gets vf127(1) (slot 0x1FC, one stack argument). EAX is 0 (`xor eax,eax`) whatever the call returns.
#include "lab.h"
#include "../../src/engine/FUN_0049f4a0.cpp"

LAB_TEST(0x0049F4A0, 36, FUN_0049f4a0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0049F4A0;
    lab::MockVT vt;
    vt.set(127, (void*)&lab::MockU32<127, uint32_t>::fn);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0x6E, c.rng.below(4) == 0 ? nullptr : (void*)obj);
        uint32_t a1 = c.rng.u32();
        uint16_t w;
        memcpy(&w, self + 0x86, 2);
        const uint32_t sel = c.rng.below(4);
        if (sel < 2) a1 = (a1 & 0xFFFF0000u) | w;               // equal words, random high word
        else if (sel == 2) a1 = (a1 & 0xFFFF0000u) | ((w + 1u) & 0xFFFFu);   // differ by one
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_0049f4a0(self, nullptr, a1, a2); });
    }
}
