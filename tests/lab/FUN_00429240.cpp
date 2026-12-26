// Differential test: FUN_00429240 (0x00429240) against the original code. __thiscall, no stack argument, plain RET; ECX is tested for null first. Chain: this -> [this+0x54] (group record,
// may be null -> the constant 0x200002) -> [rec+0xC] (descriptor) -> the unaligned dword at +0x23, whose bit 0x100000 decides. EAX = exactly 0 or 1 (full register).
#include "lab.h"
#include "../../src/engine/FUN_00429240.cpp"

LAB_TEST(0x00429240, 40, FUN_00429240) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00429240;
    alignas(16) uint8_t geom[0x60];
    alignas(16) uint8_t rec[0x20];
    alignas(16) uint8_t desc[0x40];
    lab::Scene sc;
    sc.add(geom, sizeof geom);
    sc.add(rec, sizeof rec);
    sc.add(desc, sizeof desc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, geom, sizeof geom);
        lab::fill(c.rng, rec, sizeof rec);
        lab::fill(c.rng, desc, sizeof desc);
        lab::putp(geom, 0x54, rec);
        lab::putp(rec, 0xc, desc);
        switch (c.rng.below(4)) {
            case 0: lab::put32(desc, 0x23, lab::get32(desc, 0x23) | 0x100000u); break;
            case 1: lab::put32(desc, 0x23, lab::get32(desc, 0x23) & ~0x100000u); break;
            case 2: lab::put32(desc, 0x23, 0x100000u); break;                 // only that bit
            default: break;
        }
        const uint32_t pick = c.rng.below(8);
        if (pick == 0) lab::put32(geom, 0x54, 0);                              // no group record: 0x200002 (bit clear) -> 0
        void* self = (c.rng.below(10) == 0) ? nullptr : (void*)geom;           // null this -> 0
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00429240(self, nullptr); });
    }
}
