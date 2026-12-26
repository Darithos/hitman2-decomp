// Differential test: FUN_00576290 (0x00576290, `mov eax,[ecx+0x1C] ; or byte ptr [eax+0x7A3],0x20 ; ret 4`) against the original code. `this` holds at +0x1C a
// pointer to a random 0x800-byte object; the byte +0x7A3 takes random values and the boundaries 0x00 / 0x20 / 0xDF / 0xFF; the post-state of both blocks and the full
// EAX (= the object pointer) are compared.
#include "lab.h"
#include "../../src/engine/FUN_00576290.cpp"

LAB_TEST(0x00576290, 13, FUN_00576290) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00576290;
    alignas(16) uint8_t self[0x40];
    alignas(16) static uint8_t obj[0x800];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    static const uint8_t special[] = {0x00, 0x20, 0xDF, 0xFF};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0x1C, obj);
        if (i % 2 == 0) obj[0x7A3] = special[(i / 2) % 4];
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_00576290(self, nullptr, a); });
    }
}
