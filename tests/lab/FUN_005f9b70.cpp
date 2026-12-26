// Differential test: FUN_005f9b70 (0x005F9B70, __thiscall(a1, a2, a3), RET 0xC) against the original code. No calls. this (0x8080 bytes) holds the table pointer +0x803D -> an array of up to
// 7 entry pointers (count +0x805D = 1..7; 0 or less makes the original read page 0, not driven), each entry with an active byte +0x69, a key +0x2D (small values so ties and the a1 boundary
// happen) and a sub-record pointer +0x49 whose bit 31 of +8 is driven. +0x8029 is set to the active count in half of the cases (the `==` path), a2's bit 31 of +8 is driven, and the
// "exactly 4 flagged" mode is forced in a third of the cases. EAX (entry pointer or 0) compared in full; all blocks are Scene regions.
#include "lab.h"
#include "../../src/engine/FUN_005f9b70.cpp"

LAB_TEST(0x005F9B70, 331, FUN_005f9b70) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t, const void*, uint32_t);
    const Fn original = (Fn)0x005F9B70;
    alignas(16) static uint8_t self[0x8080];
    alignas(16) uint8_t arr[0x20], ent[7][0x70], sub[7][0x10], a2[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(arr, sizeof arr); sc.add(ent, sizeof ent); sc.add(sub, sizeof sub); sc.add(a2, sizeof a2);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, arr, sizeof arr); lab::fill(c.rng, ent, sizeof ent);
        lab::fill(c.rng, sub, sizeof sub); lab::fill(c.rng, a2, sizeof a2);
        const uint32_t n = 1 + c.rng.u32() % 7;
        const uint32_t mode = c.rng.u32() % 3;
        uint32_t active = 0, flagged = 0;
        for (uint32_t k = 0; k < 7; ++k) {
            lab::putp(arr, 4 * k, ent[k]);
            lab::putp(ent[k], 0x49, (void*)sub[k]);
            uint32_t on = (c.rng.u32() % 5) != 0 ? 1u : 0u;
            if (mode == 0 && k < n) on = 1;                       // all active: favours the 4-flagged mode
            ent[k][0x69] = on ? (uint8_t)(1 + c.rng.u32() % 255) : 0;
            lab::put32(ent[k], 0x2D, c.rng.u32() % 6);
            uint32_t s8 = lab::get32(sub[k], 8) & 0x7FFFFFFFu;
            bool fl = (c.rng.u32() & 1) != 0;
            if (mode == 0 && k < n) fl = k < 4;
            if (fl) s8 |= 0x80000000u;
            lab::put32(sub[k], 8, s8);
            if (k < n && on) { ++active; if (fl) ++flagged; }
        }
        (void)flagged;
        lab::putp(self, 0x803D, arr);
        lab::put32(self, 0x805D, n);
        if (c.rng.u32() & 1) lab::put32(self, 0x8029, active);
        uint32_t a28 = lab::get32(a2, 8) & 0x7FFFFFFFu;
        if (c.rng.u32() % 4 != 0) a28 |= 0x80000000u;
        lab::put32(a2, 8, a28);
        const uint32_t a1 = c.rng.u32() % 7, a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, a1, a2, a3); }, [&] { return h2::impl::FUN_005f9b70(self, nullptr, a1, a2, a3); });
    }
}
