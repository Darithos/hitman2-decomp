// Differential test: FUN_005f98e0 (0x005F98E0) against the original code (__thiscall, no stack argument, plain RET): allocates n*4 bytes through 0x005D4FD0 (__cdecl, one stack argument; mocked at its
// site 0x005F98EE: logs the size, returns a block), stores the pointer at this+0x803D, then n times calls this->vf15() (NAKED pass-through mock: logs ECX, EAX, EDX; returns its entry EAX (= the count),
// AL-patched or random) and stores the result at [this+0x803D][i]. The slot mock sometimes rewrites this+0x805D (the count: re-read by the original) and this+0x803D (the array pointer: re-read after
// the call). Counts include 0 and negative values (the loop is skipped; EAX = the count). Returns the last count read.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f98e0.cpp"

namespace {
alignas(16) uint8_t g_s98e0_self[0x8100];
alignas(16) uint8_t g_s98e0_arr[2][0x80];

uint32_t __cdecl S98E0_Alloc(uint32_t n) {
    lab::rec(0x005D4FD0, nullptr, n);
    return (uint32_t)(uintptr_t)g_s98e0_arr[0];
}
uint32_t __cdecl S98E0_H15(void* ecxv, uint32_t eaxIn, uint32_t edxIn) {
    lab::rec(15, ecxv, eaxIn, edxIn);
    const uint32_t m = lab::ret32();
    if ((m & 7) == 0) lab::put32(g_s98e0_self, 0x805D, 1u + (lab::ret32() % 6));     // the count changes under the loop
    if ((m & 7) == 1) lab::putp(g_s98e0_self, 0x803D, g_s98e0_arr[1]);               // the array pointer changes
    switch ((m >> 4) % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void S98E0_M15() {
    __asm {
        push edx
        push eax
        push ecx
        call S98E0_H15
        add  esp, 12
        ret
    }
}
} // namespace

LAB_TEST(0x005F98E0, 70, FUN_005f98e0) {
    typedef uint32_t(__fastcall * Fn)(void*);
    const Fn original = (Fn)0x005F98E0;
    lab::CallMocks cm;
    cm.mock(0x005D4FD0, (void*)&S98E0_Alloc);
    cm.sites({0x005F98EE});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(15, (void*)&S98E0_M15);
    lab::Scene sc;
    sc.add(g_s98e0_self, sizeof g_s98e0_self);
    for (auto& a : g_s98e0_arr) sc.add(a, sizeof a);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_s98e0_self, sizeof g_s98e0_self);
        for (auto& a : g_s98e0_arr) lab::fill(c.rng, a, sizeof a);
        lab::putp(g_s98e0_self, 0, vt.slot);
        const uint32_t pick = c.rng.below(8);
        lab::put32(g_s98e0_self, 0x805D, pick == 0 ? 0u : pick == 1 ? 0xFFFFFFFFu : pick == 2 ? 0x80000000u : 1u + c.rng.below(6));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_s98e0_self); }, [&] { return h2::impl::FUN_005f98e0(g_s98e0_self, nullptr); });
    }
}
