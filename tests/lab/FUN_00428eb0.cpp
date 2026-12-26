// Differential test: FUN_00428eb0 (0x00428EB0, __thiscall(p), RET 4) against the original code, entered through lab::EaxThunk (the first return writes only AL, so bits 8..31 are the CALLER's
// EAX; the reimplementation gets the same value as `entryEax`). Table: this+0x40 -> records of 12 bytes (kind byte p[0x59] in 0..3, or a value making the record address 0), this+0x44 ->
// entries of 8 bytes (key, counter); the key global 0x006A844C is a Scene global. Virtual slot 6 (= [vtable+0x18] of THIS object, ONE stack argument) is a NAKED pass-through (returns the
// entry EAX = the entry pointer, or only AL replaced, or a random EAX); full EAX compared in all paths.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00428eb0.cpp"

namespace {
uint32_t __cdecl T8eb0H(uint32_t eaxIn, void* self, void* p) {
    lab::rec(6, self, p, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T8eb0M6() { __asm { push dword ptr [esp + 4]
                                           push ecx
                                           push eax
                                           call T8eb0H
                                           add  esp, 12
                                           ret  4 } }
} // namespace

LAB_TEST(0x00428EB0, 96, FUN_00428eb0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x00428EB0);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(6, (void*)&T8eb0M6);                                // [vtable+0x18] of `this` (the stored vtable address is not visible: receiver unknown)
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t recs[0x60];
    alignas(16) uint8_t ents[0x80];
    alignas(16) uint8_t p[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recs, sizeof recs);
    sc.add(ents, sizeof ents);
    sc.add(p, sizeof p);
    sc.global(0x006A844C, 4);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recs, sizeof recs);
        lab::fill(c.rng, ents, sizeof ents);
        lab::fill(c.rng, p, sizeof p);
        sc.randomizeGlobals(c.rng);
        const uint32_t key = c.rng.u32();
        sc.setG<uint32_t>(0x006A844C, key);
        lab::putp(self, 0, vt.slot);
        uint32_t kind = c.rng.below(5);                        // 0 = al == 0 path; 1..3 table kinds; 4 = record address 0
        uint8_t al = (kind == 4) ? static_cast<uint8_t>(1 + c.rng.below(255)) : static_cast<uint8_t>(kind);
        p[0x59] = al;
        uint32_t d = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(recs));
        if (kind == 4) d = 0xCu - static_cast<uint32_t>(al) * 12u;      // record address (d + al*12 - 12) = 0
        lab::put32(self, 0x40, d);
        lab::put32(self, 0x44, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(ents)));
        for (uint32_t r = 0; r < 4; ++r) {
            lab::put32(recs + 12 * r, 4, c.rng.below(4));      // [rec+4] first entry index
            lab::put32(recs + 12 * r, 8, c.rng.below(6));      // [rec+8] entry count (0..5)
        }
        for (uint32_t e = 0; e < 16; ++e) lab::put32(ents + 8 * e, 0, c.rng.below(3) == 0 ? key : c.rng.u32());
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p); }, [&] { return h2::impl::FUN_00428eb0(self, k, p); });
    }
}
