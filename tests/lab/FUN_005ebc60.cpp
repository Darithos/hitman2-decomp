// Differential test: FUN_005ebc60 (0x005EBC60, __thiscall(a1), RET 4) against the original code. this (0x4A10 bytes) holds at +0x4A00 the pointer to the data object P (0x1210 bytes) whose dwords at +0x11E9 / +0x11ED /
// +0x11F1 / +0x11F5 are the counts A / B / C / D (0..8, zero included) and whose dwords at +0x11F9 / +0x11FD / +0x1201 / +0x1205 point at four source blocks (random bytes). 0x005D4FD0 (the allocator,
// __cdecl, ONE stack argument, call site 0x005EBCBC) is a mock that logs the requested size and returns a pointer into a 0x700-byte output block pre-filled with random bytes (so a wrong size, a wrong header
// or a wrong copy shows in the post-state of the block). a1 is a dword out-parameter (the total size). Full EAX (= the block pointer) compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005ebc60.cpp"

namespace {
uint8_t* g_out_5ebc60 = nullptr;
uint32_t __cdecl k5ebc60_M5D4FD0(uint32_t n) {
    lab::rec(0x005D4FD0, nullptr, n);
    return (uint32_t)(uintptr_t)g_out_5ebc60;
}
} // namespace

LAB_TEST(0x005EBC60, 294, FUN_005ebc60) {
    typedef void*(__thiscall * Fn)(void*, uint32_t*);
    const Fn original = (Fn)0x005EBC60;
    lab::CallMocks cm;
    cm.mock(0x005D4FD0, (void*)&k5ebc60_M5D4FD0);
    cm.sites({0x005EBCBC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x4A10];
    alignas(16) static uint8_t P[0x1210];
    alignas(16) static uint8_t s1[0x600];
    alignas(16) static uint8_t s2[0x80];
    alignas(16) static uint8_t s3[0x80];
    alignas(16) static uint8_t s4[0x80];
    alignas(16) static uint8_t out[0x700];
    alignas(16) uint8_t a1[0x10];
    g_out_5ebc60 = out;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(P, sizeof P);
    sc.add(s1, sizeof s1);
    sc.add(s2, sizeof s2);
    sc.add(s3, sizeof s3);
    sc.add(s4, sizeof s4);
    sc.add(out, sizeof out);
    sc.add(a1, sizeof a1);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, P, sizeof P);
        lab::fill(c.rng, s1, sizeof s1);
        lab::fill(c.rng, s2, sizeof s2);
        lab::fill(c.rng, s3, sizeof s3);
        lab::fill(c.rng, s4, sizeof s4);
        lab::fill(c.rng, out, sizeof out);
        lab::fill(c.rng, a1, sizeof a1);
        lab::putp(self, 0x4A00, P);
        lab::put32(P, 0x11E9, c.rng.below(9));
        lab::put32(P, 0x11ED, c.rng.below(9));
        lab::put32(P, 0x11F1, c.rng.below(9));
        lab::put32(P, 0x11F5, c.rng.below(9));
        lab::putp(P, 0x11F9, s1);
        lab::putp(P, 0x11FD, s2);
        lab::putp(P, 0x1201, s3);
        lab::putp(P, 0x1205, s4);
        lab::Both(c, sc, c.rng.u32(), [&] { return (uint32_t)(uintptr_t)original(self, (uint32_t*)a1); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_005ebc60(self, nullptr, (uint32_t*)a1); });
    }
    g_out_5ebc60 = nullptr;
}
