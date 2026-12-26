// Differential test: FUN_005fa690 (0x005FA690): `mov eax,[ecx+0x49] ; test eax,eax ; setnz al ; ret 4`. EAX = ([this+0x49] & 0xFFFFFF00) | ([this+0x49] != 0), the whole 32 bits compared.
// The dword is driven through zero, values with only the low byte set (AL=1 but upper bits zero), only upper bits set, and random values. The stack argument is junk (ignored).
#include "lab.h"
#include "../../src/engine/FUN_005fa690.cpp"

LAB_TEST(0x005FA690, 11, FUN_005fa690) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005FA690;
    alignas(16) uint8_t self[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        switch (c.rng.below(5)) {
            case 0: lab::put32(self, 0x49, 0); break;
            case 1: lab::put32(self, 0x49, c.rng.u32() & 0xFFu); break;
            case 2: lab::put32(self, 0x49, c.rng.u32() & 0xFFFFFF00u); break;
            default: break;
        }
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_005fa690(self, nullptr, arg); });
    }
}
