// Differential test: FUN_004094d0 (0x004094D0) against the original code (__stdcall, RET 4, one record pointer). Everything lives in ONE arena block: the record and the system-interface block that
// the pointer global 0x006A8C64 holds (so the aliasing case sys+0x14 == rec+0x35 can happen: the second copy is then skipped). Flags: bit 4 of rec+0x42 set / clear, rec+0x14 zero / non-zero.
// EAX is compared in full: (entry EAX & 0xFFFFFF00) | al on the two early exits (the original is called through lab::EaxThunk), rec+0x35 otherwise.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_004094d0.cpp"

LAB_TEST(0x004094D0, 59, FUN_004094d0) {
    typedef uint32_t(__stdcall * Fn)(void*);
    lab::EaxThunk th(0x004094D0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t arena[0x200];
    uint8_t* const rec = arena + 0x40;
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.globalPtr(0x006A8C64, arena + 0x100, 0);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        const uint32_t sel = c.rng.below(8);
        uint8_t* sys = arena + 0x100;
        if (sel == 0) sys = rec + 0x35 - 0x14;                         // alias: sys+0x14 == rec+0x35
        else if (sel == 1) sys = rec + 0x39 - 0x14;                    // overlaps the destination of the first copy
        sc.globalPtr(0x006A8C64, sys, 0);
        if (c.rng.below(3) == 0) rec[0x42] |= 0x10; else rec[0x42] &= ~0x10;
        if (c.rng.below(4) == 0) rec[0x14] = 0;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(rec); }, [&] { return h2::impl::FUN_004094d0(nullptr, k, rec); });
    }
}
