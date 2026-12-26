// Differential test: FUN_005f50d0 (0x005F50D0): ECX = key pointer, EDX = table pointer (both inputs), one stack argument `limit` popped by RET 4 (true register convention, called
// through a driver that sets ECX / EDX). The table is a block of random bytes with plenty of NUL terminators (a zero tail so the scan always ends); the callee 0x00619070 (call site
// 0x005F50FD, __cdecl, 2 arguments) is mocked: it returns 0 about a quarter of the time (key found), else a non-zero value. limit is <= 0, small or large (signed compare).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f50d0.cpp"

namespace {
uint32_t __cdecl N5f50d0_M(const char* a, const char* b) {
    lab::rec(0x00619070, nullptr, (uint32_t)(uintptr_t)a, (uint32_t)(uintptr_t)b, (uint8_t)b[0]);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (r | 1u);
}
__declspec(noinline) uint32_t N5f50d0_Drive(void* fn, void* ecxv, void* edxv, int limit) {
    uint32_t r;
    __asm {
        push ebx
        mov  ebx, fn
        push limit
        mov  ecx, ecxv
        mov  edx, edxv
        call ebx
        pop  ebx
        mov  r, eax
    }
    return r;
}
} // namespace

LAB_TEST(0x005F50D0, 93, FUN_005f50d0) {
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&N5f50d0_M);
    cm.sites({0x005F50FD});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t table[0x300];
    alignas(16) uint8_t key[0x10];
    lab::Scene sc;
    sc.add(table, sizeof table);
    sc.add(key, sizeof key);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, table, sizeof table);
        lab::fill(c.rng, key, sizeof key);
        for (int k = 0; k < 0x200; ++k) if (c.rng.below(6) == 0) table[k] = 0;      // plenty of terminators
        std::memset(table + 0x200, 0, 0x100);                                        // the scan always ends inside the block
        int limit;
        switch (c.rng.below(6)) {
            case 0: limit = 0; break;
            case 1: limit = -(int)c.rng.below(5) - 1; break;
            case 2: limit = 1; break;
            case 3: limit = (int)c.rng.below(0x20) + 1; break;
            default: limit = (int)c.rng.below(0x100) + 1; break;
        }
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed, [&] { return N5f50d0_Drive((void*)0x005F50D0, key, table, limit); },
                  [&] { return N5f50d0_Drive((void*)&h2::impl::FUN_005f50d0, key, table, limit); });
    }
}
