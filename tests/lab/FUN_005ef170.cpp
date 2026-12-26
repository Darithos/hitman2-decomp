// Differential test: FUN_005ef170 (0x005EF170, __thiscall(this, a), RET 4): record resolver on [this+0x4A04]. No calls. The base dword is zero about a quarter of the time, `a` is null /
// a record whose tag dword is 1 / 2 / anything else, and the +8 field of a tag-2 record is zero half of the time. The full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_005ef170.cpp"

LAB_TEST(0x005EF170, 54, FUN_005ef170) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005EF170;
    alignas(16) uint8_t self[0x4A10];
    alignas(16) uint8_t rec[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        if (c.rng.below(4) == 0) lab::put32(self, 0x4A04, 0);
        switch (c.rng.below(5)) {
            case 0: lab::put32(rec, 0, 1); break;
            case 1: case 2: lab::put32(rec, 0, 2); break;
            case 3: lab::put32(rec, 0, c.rng.coin() ? 0u : c.rng.u32()); break;
            default: break;
        }
        if (c.rng.coin()) lab::put32(rec, 8, 0);
        void* const a = (c.rng.below(6) == 0) ? nullptr : (void*)rec;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005ef170(self, nullptr, a); });
    }
}
