// Differential test: ZBaseGeom_Name (0x005BDED0) against the original: this+0x54 -> record, record+4 = the name pointer; a null record or null name gives the ADDRESS of the default
// string 0x00684A94 (`mov eax,0x684A94`: an address, not a memory access, so no global fixture is needed). Full EAX compared.
#include "lab.h"
#include "../../src/engine/ZBaseGeom_Name.cpp"

LAB_TEST(0x005BDED0, 20, ZBaseGeom_Name) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005BDED0;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t rec[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        lab::putp(self, 0x54, c.rng.below(4) == 0 ? nullptr : rec);
        if (c.rng.below(3) == 0) lab::put32(rec, 4, 0);                 // a record without a name
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZBaseGeom_Name(self, nullptr); });
    }
}
