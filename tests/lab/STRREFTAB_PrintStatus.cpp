// Differential test: STRREFTAB_PrintStatus (0x005AFFE0, __thiscall, no stack argument, plain RET) against the original code. `this` has a mock vtable: slot 18 (0x48, begin) and slot 20 (0x50,
// step) take one out-pointer argument (a 12-byte local of the caller: the mocks write ALL 12 bytes); the step mock writes it[0] = 0 about one time in four (the loop's end) and a random
// non-zero value otherwise. The mocks log `this` only (the out pointer is a stack address). this == 0 is driven (EAX = the caller's EAX through lab::EaxThunk / entryEax); every other
// path returns 0 in EAX.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/STRREFTAB_PrintStatus.cpp"

namespace {
uint32_t __fastcall M48(void* self, void*, uint32_t* out) {
    lab::rec(18, self);
    for (int i = 0; i < 3; ++i) out[i] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M50(void* self, void*, uint32_t* out) {
    lab::rec(20, self);
    const uint32_t r = lab::ret32();
    out[0] = (r % 4 == 0) ? 0u : (r | 1u);
    out[1] = lab::ret32();
    out[2] = lab::ret32();
    return lab::ret32();
}
}

LAB_TEST(0x005AFFE0, 73, STRREFTAB_PrintStatus) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005AFFE0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::MockVT vt;
    vt.set(18, (void*)&M48);
    vt.set(20, (void*)&M50);
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        void* p = (c.rng.below(8) == 0) ? nullptr : (void*)self;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(p); }, [&] { return h2::impl::STRREFTAB_PrintStatus(p, k); });
    }
}
