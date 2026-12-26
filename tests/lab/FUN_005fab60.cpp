// Differential test: FUN_005fab60 (0x005FAB60) against the original code: __thiscall, one stack argument (RET 4). mode 1: clear one table slot [this+0x1A+4*[this+0x2F]] (index kept small so the store stays
// in the block), mode 2: clear [this+0x2B] slots with the bound re-read each pass, other modes: only the two flag bytes. EAX = index / pass count / the argument.
#include "lab.h"
#include "../../src/engine/FUN_005fab60.cpp"

LAB_TEST(0x005FAB60, 91, FUN_005fab60) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005FAB60;
    alignas(16) static uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t mode;
        switch (c.rng.below(5)) {
            case 0: mode = 1; break;
            case 1: case 2: mode = 2; break;
            case 3: mode = c.rng.u32(); break;
            default: mode = c.rng.below(4); break;
        }
        uint32_t n;
        switch (c.rng.below(6)) {
            case 0: n = 0; break;
            case 1: n = 1 + c.rng.below(9); break;
            case 2: n = 0x7FFFFFFFu; break;
            case 3: n = 0x80000000u | c.rng.u32(); break;
            case 4: n = 0xFFFFFFFFu; break;
            default: n = c.rng.u32() & 0x7FFFFFFFu; break;
        }
        lab::put32(self, 0x2B, n);
        // index for mode 1: the store lands at this+0x1A+4*idx; keep it inside the 0x100-byte block (sometimes a "negative" index that stays inside)
        lab::put32(self, 0x2F, (c.rng.below(8) == 0) ? 0xFFFFFFFFu - c.rng.below(3) : c.rng.below(0x3C));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, mode); }, [&] { return h2::impl::FUN_005fab60(self, nullptr, mode); });
    }
}
