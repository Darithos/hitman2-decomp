// Differential test: FUN_005eea90 (0x005EEA90, __thiscall, three stack arguments, RET 12). `entryEax` function: with count == 0 the original returns the caller's EAX (called through
// lab::EaxThunk with the same K passed as entryEax). Slot 114 is a NAKED pass-through mock (one stack argument; logs entry EAX = the vtable pointer, ECX and the argument; returns the
// entry EAX unchanged / only AL replaced / random) so the full EAX of the LAST call is compared. The offset table lives in its own block; this+0x4A04 is set so that base lands on it
// (the table's offset is subtracted), counts 0..9, unaligned a1 included.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005eea90.cpp"

namespace {
uint32_t __cdecl N5eea90_H(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(114, ecxIn, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void N5eea90_M() { __asm { push dword ptr [esp + 4]
                                             push ecx
                                             push eax
                                             call N5eea90_H
                                             add  esp, 12
                                             ret  4 } }
} // namespace

LAB_TEST(0x005EEA90, 66, FUN_005eea90) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    lab::EaxThunk th(0x005EEA90);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(114, (void*)&N5eea90_M);
    alignas(16) uint8_t self[0x4B00];
    alignas(16) uint8_t tbl[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tbl, sizeof tbl);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tbl, sizeof tbl);
        lab::putp(self, 0, vt.slot);
        const uint32_t a1 = c.rng.below(0x30);                       // unaligned too
        const uint32_t count = (c.rng.below(5) == 0) ? 0u : c.rng.below(9) + 1u;
        lab::put32(self, 0x4A04, (uint32_t)(uintptr_t)tbl - a1 + 0u);  // base = [this+0x4A04] + a1 = &tbl
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, count, a3); },
                  [&] { return h2::impl::FUN_005eea90(self, k, a1, count, a3); });
    }
}
