// Differential test: FUN_00428e00 (0x00428E00, __thiscall, three stack arguments, RET 0xC) against the original code. this: record table [+0x40] (12-byte records: key, sub-table offset, count),
// record count [+0x48], sub-table [+0x44] (8-byte entries: key, refcount). Keys come from a small pool so the searches hit and miss; refcounts 0..3 (the zero case returns 0).
// Slot 3 (no argument; NAKED pass-through mock) returns one of two object blocks, or (1 in 4) its ENTRY EAX unchanged = the vtable pointer (the vtable array is a Scene block, so the byte the
// original then writes at [vt+0x59] is compared too); the entry EAX is logged as well, so a missing preload shows up.
// Slot 0 pops three arguments (a0, a2, object). The object byte +0x59 receives bl+1. EAX compared in full.
#include "lab.h"
#include "../../src/engine/FUN_00428e00.cpp"

namespace {
uint8_t g_e00obj[2][0x80];
uint32_t __cdecl E00H3(uint32_t eaxIn, void* self) {
    lab::rec(3, self, eaxIn);
    const uint32_t x = lab::ret32();
    if ((x & 3u) == 0u) return eaxIn;                                    // returns WITHOUT writing EAX: the vtable pointer, the original then writes [vt+0x59]
    return (uint32_t)(uintptr_t)g_e00obj[x & 1u];
}
__declspec(naked) void E00M3() { __asm { push ecx
                                         push eax
                                         call E00H3
                                         add  esp, 8
                                         ret } }
} // namespace

LAB_TEST(0x00428E00, 159, FUN_00428e00) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00428E00;
    lab::MockVT vt;
    vt.set(3, (void*)&E00M3);
    vt.set(0, (void*)&lab::MockVoid<0, uint32_t, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t recs[6 * 12];
    alignas(16) uint8_t ents[16 * 8];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recs, sizeof recs);
    sc.add(ents, sizeof ents);
    sc.add(vt.slot, sizeof vt.slot);
    sc.add(g_e00obj[0], sizeof g_e00obj[0]);
    sc.add(g_e00obj[1], sizeof g_e00obj[1]);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recs, sizeof recs);
        lab::fill(c.rng, ents, sizeof ents);
        lab::fill(c.rng, g_e00obj[0], sizeof g_e00obj[0]);
        lab::fill(c.rng, g_e00obj[1], sizeof g_e00obj[1]);
        lab::putp(self, 0, vt.slot);
        const uint32_t n = c.rng.below(8) == 0 ? 0u : 1u + c.rng.below(6);
        lab::put32(self, 0x48, n);
        lab::putp(self, 0x40, recs);
        lab::putp(self, 0x44, ents);
        for (uint32_t r = 0; r < 6; ++r) {
            lab::put32(recs, r * 12, c.rng.below(5));                   // key
            lab::put32(recs, r * 12 + 4, c.rng.below(8));               // entry offset (entries)
            lab::put32(recs, r * 12 + 8, c.rng.below(8) == 0 ? 0u : 1u + c.rng.below(5));   // entry count
        }
        for (uint32_t e = 0; e < 16; ++e) { lab::put32(ents, e * 8, c.rng.below(4)); lab::put32(ents, e * 8 + 4, c.rng.below(4)); }
        const uint32_t a0 = c.rng.u32(), a1 = c.rng.below(6), a2 = c.rng.below(5);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0, a1, a2); }, [&] { return h2::impl::FUN_00428e00(self, nullptr, a0, a1, a2); });
    }
}
