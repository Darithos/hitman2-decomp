// Differential test: FUN_005ef940 (0x005EF940, __thiscall(this, idx, float v), RET 8): `obj = [this+0x4A00]; if (obj && idx != -1 && idx < [obj+0x11E9]) [[obj+0x11F9] + idx*0xA4 + 8] = v;`
// EAX = the caller's EAX (obj null), idx (the early exits), idx*0xA4 (the store). The original is entered through lab::EaxThunk with a chosen EAX, ours gets it as `entryEax`; the full EAX
// is compared. The count (an unaligned dword) is small so that idx*0xA4 stays inside the table block; idx is driven through -1, 0x80000000, count-1, count, count+1, a random in-range value and
// random bits. The float is a special pattern (zeros, signalling NaN, infinities, denormals...): the stored bits are compared in the table block (FLD/FSTP quiets a signalling NaN).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005ef940.cpp"

LAB_TEST(0x005EF940, 50, FUN_005ef940) {
    lab::EaxThunk th(0x005EF940);
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x4A10];
    alignas(16) uint8_t obj[0x1220];
    alignas(16) uint8_t tbl[0x4A4 * 2];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(tbl, sizeof tbl);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, tbl, sizeof tbl);
        lab::putp(self, 0x4A00, c.rng.below(5) == 0 ? nullptr : (void*)obj);
        const uint32_t count = c.rng.below(9);
        lab::put32(obj, 0x11E9, count);
        lab::putp(obj, 0x11F9, tbl);
        uint32_t idx;
        switch (c.rng.below(8)) {
            case 0: idx = 0xFFFFFFFFu; break;
            case 1: idx = 0x80000000u; break;
            case 2: idx = count ? count - 1 : 0; break;
            case 3: idx = count; break;
            case 4: idx = count + 1; break;
            case 5: idx = count ? c.rng.below(count) : 0; break;
            case 6: idx = c.rng.u32(); break;
            default: idx = count ? c.rng.below(count) : 3; break;
        }
        const uint32_t v = lab::specialF32(c.rng);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, idx, v); }, [&] { return h2::impl::FUN_005ef940(self, k, idx, v); });
    }
}
