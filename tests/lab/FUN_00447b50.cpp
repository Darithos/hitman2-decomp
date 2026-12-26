// Differential test: FUN_00447b50 (0x00447B50) against the original code. __thiscall, 13 stack arguments (RET 0x34); no calls. The record at ECX is filled from the arguments (a2 and a11 are never
// read: they are random and must have no effect) and linked at the head of the global list: globals 0x006A8C70 (head pointer: null in some runs, else a mock record whose word at +0x1D is
// incremented, including the 0xFFFF wrap, and whose +0x14 receives `this`) and 0x006A8C6C (written with `this` only when the list was empty). EAX = this (compared in full). The record's fields
// are unaligned (+0x1F .. +0x47), so the whole 0x60-byte block is compared byte for byte.
#include "lab.h"
#include "../../src/engine/FUN_00447b50.cpp"

LAB_TEST(0x00447B50, 175, FUN_00447b50) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00447B50;
    alignas(16) uint8_t self[0x60], prev[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C6C, 4);
    sc.globalPtr(0x006A8C70, prev, sizeof prev);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, prev, sizeof prev);
        sc.randomizeGlobals(c.rng);
        if (c.rng.below(4) == 0) sc.globalPtr(0x006A8C70, nullptr, 0); else sc.globalPtr(0x006A8C70, prev, 0);
        if (c.rng.below(4) == 0) lab::put32(prev, 0x1D, 0xFFFFu | (c.rng.u32() & 0xFFFF0000u));      // word +0x1D wraps (the next two bytes are random)
        uint32_t a[13];
        for (auto& v : a) v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return (uint32_t)(uintptr_t)original(self, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11], a[12]); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_00447b50(self, nullptr, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11], a[12]); });
    }
}
