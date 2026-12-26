// Differential test: FUN_005e31e0 (0x005E31E0, __thiscall-style (this unused, a), RET 4). 0x005C9380 (the allocator, __stdcall one argument = 0x1D, mocked at its call site; returns a scripted value) and
// 0x005E3250 (TRUE REGISTER CONVENTION: ECX = result + 0xD, EDX = a, no stack argument; the mock logs both registers). EAX = the allocator's result, compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e31e0.cpp"

namespace {
uint32_t __stdcall M9380(uint32_t n) {
    lab::rec(0x005C9380, nullptr, n);
    return lab::ret32();
}
uint32_t __fastcall M3250(void* ecxv, uint32_t edxv) {
    lab::rec(0x005E3250, ecxv, edxv);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005E31E0, 28, FUN_005e31e0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005E31E0;
    lab::CallMocks cm;
    cm.mock(0x005C9380, (void*)&M9380);
    cm.mock(0x005E3250, (void*)&M3250);
    cm.sites({0x005E31E3, 0x005E31F1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        const uint32_t a = c.rng.u32();
        void* const ecxv = (void*)(uintptr_t)c.rng.u32();            // the original ignores ECX
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecxv, a); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_005e31e0(ecxv, nullptr, a); });
    }
}
