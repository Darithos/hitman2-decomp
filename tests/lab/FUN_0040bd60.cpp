// Differential test: FUN_0040bd60 (0x0040BD60) against the original code (no arguments, plain RET, ECX not read). EAX = the caller's EAX when [0x006A589C] is null,
// else 5: the original is called through lab::EaxThunk with a random entry EAX (also passed as entryEax), all 32 bits compared.
// Globals: pointer 0x006A589C -> object g (+4 -> the sub-object blk with five state bytes at +0x3BC), the bytes 0x0068344C (limits), the dword 0x00683454 (first-call flag, driven
// to 1 and to other values), the dword table 0x006A5860 (outputs) / 0x006A5874 (previous values), the byte tables 0x006A5888 (active) / 0x006A5894 (latched value).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0040bd60.cpp"

LAB_TEST(0x0040BD60, 213, FUN_0040bd60) {
    typedef uint32_t(__cdecl * Fn)();
    lab::EaxThunk th(0x0040BD60);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t gobj[0x20];
    alignas(16) uint8_t blk[0x400];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    sc.add(gobj, sizeof gobj);
    sc.global(0x0068344C, 5);
    sc.global(0x00683454, 4);
    sc.global(0x006A5860, 20);
    sc.global(0x006A5874, 20);
    sc.global(0x006A5888, 5);
    sc.global(0x006A5894, 5);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, gobj, sizeof gobj);
        lab::fill(c.rng, blk, sizeof blk);
        lab::putp(gobj, 4, blk);
        sc.randomizeGlobals(c.rng);
        const bool isNull = (c.rng.below(10) == 0);                    // null case drives the early return (EAX = entry EAX)
        sc.globalPtr(0x006A589C, isNull ? nullptr : (void*)gobj, 0);
        const uint32_t mode = c.rng.below(4);
        sc.setG<uint32_t>(0x00683454, mode == 0 ? 1u : mode == 1 ? 0u : c.rng.u32());
        for (uint32_t k = 0; k < 5; ++k) {
            const uint32_t b = blk[0x3BC + k];
            const uint32_t e = c.rng.below(3) == 0 ? c.rng.below(256) : c.rng.below(8);
            sc.setG<uint8_t>(0x0068344C + k, (uint8_t)e);
            const uint32_t pick = c.rng.below(8);
            const uint32_t delta = pick == 0 ? 0u : pick == 1 ? 1u : pick == 2 ? 0xFFFFFFFFu : pick == 3 ? 2u : pick == 4 ? 0xFFFFFFFEu : c.rng.u32();
            if (pick != 5 && pick != 6 && pick != 7) sc.setG<uint32_t>(0x006A5874 + 4 * k, b - e + delta);
            else if (pick == 6) sc.setG<uint32_t>(0x006A5874 + 4 * k, c.rng.below(300));
            const uint32_t act = c.rng.below(3);
            sc.setG<uint8_t>(0x006A5888 + k, act == 0 ? 0 : act == 1 ? 1 : (uint8_t)c.rng.u32());
            const uint32_t lp = c.rng.below(4);
            sc.setG<uint8_t>(0x006A5894 + k, lp == 0 ? (uint8_t)b : lp == 1 ? (uint8_t)(b + 1) : lp == 2 ? (uint8_t)(b - 1) : (uint8_t)c.rng.u32());
        }
        const uint32_t kEax = c.rng.u32();
        th.set(kEax);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_0040bd60(nullptr, kEax); });
    }
}
