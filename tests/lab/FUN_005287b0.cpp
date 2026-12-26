// Differential test: FUN_005287b0 (0x005287B0): `mov eax,[ecx+0x10] ; test eax,eax ; setnz al ; ret`. EAX = (v & 0xFFFFFF00) | (v != 0) compared in full; v is driven through 0, values whose
// low byte is 0 but the dword is not (0x100, 0x80000000), 1, 0xFF, 0xFFFFFFFF and random values.
#include "lab.h"
#include "../../src/engine/FUN_005287b0.cpp"

LAB_TEST(0x005287B0, 9, FUN_005287b0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005287B0;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t special[] = {0u, 0x100u, 0x80000000u, 1u, 0xFFu, 0xFFFFFFFFu, 0xFFFFFF00u, 0x00FF0000u};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::put32(self, 0x10, (i % 2 == 0) ? special[(i / 2) % 8] : c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005287b0(self, nullptr); });
    }
}
