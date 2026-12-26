// Differential test: LINKSORTREFTAB_PrintStatus (0x005AF900): `if (this) { this->vf18(&it); while (this->vf21(&it)) ; }` with a 12-byte local iterator `it` (sub esp,0xC). Slots 18 (0x48) and 21
// (0x54) take ONE stack argument (RET 4 in every vtable that holds the function: 0x005AE2A0/0x005AE350 and 0x005AF310/0x005AF350). Custom mocks: slot 18 fills the three iterator dwords with
// random values; slot 21 LOGS the three dwords it receives (the reimplementation must pass the same buffer, intact between calls), refills them, and returns 0 (about 1 in 4, ending the loop)
// or a non-zero value; some non-zero results have AL = 0 with non-zero upper bytes (the loop test is on the whole EAX). Slot 21 also swaps the object's vtable pointer between two mock tables
// (A and B log different ids), because the original re-reads the vtable pointer before every call: a reimplementation that cached it would log a different call. A null `this` is driven (the
// walk is skipped and the CALLER'S EAX comes back: lab::EaxThunk + `entryEax`); otherwise EAX = 0.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/LINKSORTREFTAB_PrintStatus.cpp"

namespace {
void* g_vtA = nullptr;
void* g_vtB = nullptr;
void __fastcall M18(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    for (int i = 0; i < 3; ++i) it[i] = lab::ret32();
}
uint32_t Body21(uint32_t id, void* self, uint32_t* it) {
    lab::rec(id, self, it[0], it[1], it[2]);
    for (int i = 0; i < 3; ++i) it[i] = lab::ret32();
    lab::putp(self, 0, (lab::ret32() & 1) ? g_vtA : g_vtB);       // the vtable pointer changes under the walk
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return 0u;
        case 1: return (lab::ret32() & 0xFFFFFF00u) | 0x100u;      // AL = 0, upper bytes non-zero
        default: return lab::ret32() | 1u;
    }
}
uint32_t __fastcall M21a(void* self, void*, uint32_t* it) { return Body21(21, self, it); }
uint32_t __fastcall M21b(void* self, void*, uint32_t* it) { return Body21(121, self, it); }
} // namespace

LAB_TEST(0x005AF900, 59, LINKSORTREFTAB_PrintStatus) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005AF900);
    const Fn original = th.as<Fn>();
    lab::MockVT vtA, vtB;
    vtA.set(18, (void*)&M18);
    vtA.set(21, (void*)&M21a);
    vtB.set(18, (void*)&M18);
    vtB.set(21, (void*)&M21b);
    g_vtA = vtA.slot;
    g_vtB = vtB.slot;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, (c.rng.u32() & 1) ? g_vtA : g_vtB);
        const bool isNull = c.rng.below(8) == 0;
        void* const s = isNull ? nullptr : (void*)self;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(s); }, [&] { return h2::impl::LINKSORTREFTAB_PrintStatus(s, k); });
    }
}
