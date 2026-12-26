// Differential test: FUN_005de360 (0x005DE360, allocate n 0x1D-byte nodes, one stack argument, RET 4, ECX/EDX not read) against the original code. The tail jump into the allocator 0x005C9380
// (a `jmp` site, 0x005DE372) is mocked as a __stdcall function with one argument (RET 4, it never reads ECX): it logs the argument (= n * 0x1D, wrapping at 32 bits) and returns a scripted FULL EAX.
// The n == 0 path returns EAX = 0 without calling anything. ECX and EDX are random (the function must not care).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005de360.cpp"

namespace {
uint32_t __stdcall M5C9380(uint32_t size) {
    lab::rec(0x005C9380, nullptr, size);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005DE360, 23, FUN_005de360) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005DE360;
    lab::CallMocks cm;
    cm.mock(0x005C9380, (void*)&M5C9380);
    cm.sites({0x005DE372});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        uint32_t n;
        switch (c.rng.below(6)) {
            case 0: n = 0; break;
            case 1: n = 1; break;
            case 2: n = 0x08D3DCB1u + c.rng.below(5) - 2u; break;      // around the 32-bit wrap of n * 29
            case 3: n = c.rng.below(200); break;
            case 4: n = 0xFFFFFFFFu; break;
            default: n = c.rng.u32(); break;
        }
        void* ecxv = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecxv, n); }, [&] { return h2::impl::FUN_005de360(ecxv, nullptr, n); });
    }
}
