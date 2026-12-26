// Differential test: FUN_00424360 (0x00424360, __stdcall(arr, n), RET 8, no ECX) against the original code.
// g_pSysInterface (0x006A8C64) -> a 0x100-byte block whose +0x98 points at a 0x5D40-byte engine block; the dword at engine+0x5D1F is 0 in 1 of 5 cases.
// n = 0..12 (0 in about 1 of 7 cases); arr = 12 random dwords (only handed over as ECX). 0x005BF750 (site 0x0042438B, __thiscall RET 4, reads ECX) is a naked
// mock that logs ECX and its argument and returns its ENTRY EAX unchanged, with only AL replaced, or a random EAX (1/3 each), so a missing EAX preload fails.
// The full EAX is compared. ECX / EDX are junk on purpose (the original reads neither).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00424360.cpp"

namespace {
uint32_t __cdecl k4360_H(void* self, uint32_t a, uint32_t eaxIn) {
    lab::rec(0x005BF750u, self, a, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 3u) {
    case 0: return eaxIn;
    case 1: return (eaxIn & 0xFFFFFF00u) | (r >> 24);
    default: return lab::ret32();
    }
}
__declspec(naked) void k4360_M() {
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call k4360_H
        add  esp, 12
        ret  4
    }
}
alignas(16) uint8_t k4360_sys[0x100];
alignas(16) uint8_t k4360_eng[0x5D40];
alignas(16) uint32_t k4360_arr[12];
} // namespace

LAB_TEST(0x00424360, 59, FUN_00424360) {
    typedef uint32_t(__stdcall * Fn)(const uint32_t*, uint32_t);
    const Fn original = (Fn)0x00424360;
    lab::CallMocks cm;
    cm.mock(0x005BF750, (void*)&k4360_M);
    cm.sites({0x0042438B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(k4360_eng, sizeof k4360_eng);
    sc.add(k4360_arr, sizeof k4360_arr);
    sc.globalPtr(0x006A8C64, k4360_sys, sizeof k4360_sys);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, k4360_sys, sizeof k4360_sys);
        lab::fill(c.rng, k4360_eng + 0x5D00, 0x40);
        lab::fill(c.rng, k4360_arr, sizeof k4360_arr);
        lab::putp(k4360_sys, 0x98, k4360_eng);
        if (c.rng.below(5) == 0) lab::put32(k4360_eng, 0x5D1F, 0);
        const uint32_t n = (c.rng.below(7) == 0) ? 0u : 1u + c.rng.below(12);
        void* const junk = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(k4360_arr, n); },
                  [&] { return h2::impl::FUN_00424360(junk, nullptr, k4360_arr, n); });
    }
}
