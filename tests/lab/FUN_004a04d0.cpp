// Differential test: FUN_004a04d0 (0x004A04D0, stdcall-like: ECX unused, three stack arguments list/a/b, RET 0xC) against the original code. No globals, no direct calls.
// The list object's vtable has slot 18 (one stack arg = the 12-byte iterator local: the mock logs only `this`, and writes the iterator with two values that never match (a, b),
// so the NAKED pass-through case below cannot produce a hit through the stack address) and slot 21 (NAKED pass-through: returns one of 4 record blocks scripted from the seeded
// stream, 0, or its entry EAX (= &it); it logs entry EAX - arg (0 when the preload is right, so a missing preload fails)). The records get (first, second) from {a, b, other}
// so every branch (first==a, first==b, neither, second ok / not ok) is hit, with duplicates and several steps before a hit. The null list is driven too.
#include "lab.h"
#include "../../src/engine/FUN_004a04d0.cpp"

namespace {
uint8_t* t_recs[4];
uint32_t t_a, t_b;
uint32_t __fastcall T_M18(void* self, void*, uint32_t it) {
    lab::rec(18, self);
    uint32_t x = lab::ret32() | 0x40000000u;
    while (x == t_a || x == t_b) ++x;
    uint32_t y = lab::ret32() | 0x40000000u;
    while (y == t_a || y == t_b) ++y;
    lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(it)), 0, x);
    lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(it)), 4, y);
    lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(it)), 8, lab::ret32());
    return 0;
}
uint32_t __cdecl T_H21(uint32_t eaxIn, void* self, uint32_t a1) {
    lab::rec(21, self, eaxIn - a1);
    const uint32_t x = lab::ret32() % 8;
    if (x == 0) return eaxIn;
    if (x <= 2) return 0u;
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(t_recs[lab::ret32() % 4]));
}
__declspec(naked) void T_M21() { __asm { push dword ptr [esp + 4]
                                         push ecx
                                         push eax
                                         call T_H21
                                         add  esp, 12
                                         ret  4 } }
} // namespace

LAB_TEST(0x004A04D0, 97, FUN_004a04d0) {
    typedef uint32_t(__stdcall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004A04D0;
    alignas(16) uint8_t list[0x40];
    alignas(16) uint8_t recs[4][0x20];
    for (int k = 0; k < 4; ++k) t_recs[k] = recs[k];
    lab::MockVT vt;
    vt.set(18, (void*)&T_M18);
    vt.set(21, (void*)&T_M21);
    lab::Scene sc;
    sc.add(list, sizeof list);
    for (int k = 0; k < 4; ++k) sc.add(recs[k], sizeof recs[k]);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, list, sizeof list);
        for (int k = 0; k < 4; ++k) lab::fill(c.rng, recs[k], sizeof recs[k]);
        lab::putp(list, 0, vt.slot);
        t_a = c.rng.u32();
        t_b = (c.rng.below(6) == 0) ? t_a : c.rng.u32();
        for (int k = 0; k < 4; ++k) {
            const uint32_t pf = c.rng.below(4), ps = c.rng.below(4);
            lab::put32(recs[k], 0, pf == 0 ? t_a : pf == 1 ? t_b : c.rng.u32());
            lab::put32(recs[k], 4, ps == 0 ? t_a : ps == 1 ? t_b : c.rng.u32());
        }
        void* const l = (c.rng.below(12) == 0) ? nullptr : static_cast<void*>(list);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(l, t_a, t_b); },
                  [&] { return h2::impl::FUN_004a04d0(nullptr, nullptr, l, t_a, t_b); });
    }
}
