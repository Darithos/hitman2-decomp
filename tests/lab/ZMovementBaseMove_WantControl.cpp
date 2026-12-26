// Differential test: ZMovementBaseMove::WantControl (0x00458820, thiscall RET 0xC with three unused pointer arguments) against the original code. EAX = ([this+4] & 0xFFFFFF00) | AL
// (`mov eax,[ecx+4] ; test byte [eax+0x440],0x63 ; setnz al`): the full EAX is compared (a bool return would lose bits 8..31). The flag byte is driven through values with and without
// the bits 0x63 (each single bit, the neighbours 0x9C and 0x80, zero) besides random bytes.
#include "lab.h"
#include "../../src/engine/ZMovementBaseMove_WantControl.cpp"

LAB_TEST(0x00458820, 16, ZMovementBaseMove_WantControl) {
    typedef uint32_t(__thiscall * Fn)(void*, const float*, const float*, const float*);
    const Fn original = (Fn)0x00458820;
    alignas(16) uint8_t self[0x20];
    alignas(64) uint8_t actor[0x500];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(actor, sizeof actor);
    static const uint8_t k[] = {0x00, 0x01, 0x02, 0x20, 0x40, 0x80, 0x63, 0x9C, 0x9D, 0xFF, 0x03, 0x04, 0x08, 0x10};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, actor, sizeof actor);
        lab::putp(self, 4, actor);
        if (c.rng.below(3) != 0) actor[0x440] = k[c.rng.below(sizeof k)];
        const float* a = (const float*)(uintptr_t)c.rng.u32();
        const float* b = (const float*)(uintptr_t)c.rng.u32();
        const float* d = (const float*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, d); }, [&] { return h2::impl::ZMovementBaseMove_WantControl(self, nullptr, a, b, d); });
    }
}
