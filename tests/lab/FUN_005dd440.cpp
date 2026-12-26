// Differential test: FUN_005dd440 (0x005DD440, __thiscall, no stack argument, plain RET): EAX = [this+6 (byte)] & 0xF (`xor eax,eax ; mov al,[ecx+6] ; and eax,0xF`). Random bytes, with the
// neighbouring bytes random too (only the one byte may be read); the full EAX is compared and nothing may be written.
#include "lab.h"
#include "../../src/engine/FUN_005dd440.cpp"

LAB_TEST(0x005DD440, 9, FUN_005dd440) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005DD440;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005dd440(self, nullptr); });
    }
}
