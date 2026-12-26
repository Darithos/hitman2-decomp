// Differential test: FUN_005ca2b0 (0x005CA2B0) against the original code (__thiscall, no stack argument, plain RET): EAX = the first element of the tagged container c = [this+4].
// DRIVEN: h = [c+4] with the sign bit set and bit 30 set (indexed dword [c + [c+0x10]*4 + 0x14]) and with bit 30 clear ([c+0x10]).
// NOT DRIVEN: h >= 0. There the original executes `xor eax,eax ; mov eax,[eax]` (a read of address 0, an access violation) and page 0 cannot be mapped in the lab; the reimplementation
//   reproduces the same read (volatile, address 0). The three instructions at 0x005CA2D0..0x005CA2D4 stay uncovered (accepted).
#include "lab.h"
#include "../../src/engine/FUN_005ca2b0.cpp"

LAB_TEST(0x005CA2B0, 37, FUN_005ca2b0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005CA2B0;
    alignas(16) uint8_t self[0x20], cont[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(cont, sizeof cont);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, cont, sizeof cont);
        lab::putp(self, 4, cont);
        const bool idx = c.rng.below(2) != 0;
        uint32_t h = lab::get32(cont, 4) | 0x80000000u;
        h = idx ? (h | 0x40000000u) : (h & ~0x40000000u);
        lab::put32(cont, 4, h);
        if (idx) lab::put32(cont, 0x10, c.rng.below(0x30));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005ca2b0(self, nullptr); });
    }
}
