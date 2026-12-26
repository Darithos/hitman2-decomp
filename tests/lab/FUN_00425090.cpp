// Differential test: FUN_00425090 (0x00425090) against the original code: three stack arguments (RET 0xC), ECX / EDX are NOT inputs; it loads ECX = a1, EDX = a2 and pushes a3 for 0x005C1830
// (a hash: RET 4, reads ECX and EDX). The callee is mocked (`__fastcall(ecx, edx, a3)`, pops the one stack argument): it logs ECX, EDX and a3 and returns a random full EAX. ECX and EDX are
// whatever the compiler leaves on entry of both functions (the original ignores them): a missing load shows up in the log. The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00425090.cpp"

namespace {
uint32_t __fastcall M5C1830(void* ecxv, void* edxv, void* a3) {
    lab::rec(0x005C1830, ecxv, edxv, a3);
    return lab::ret32();
}
}

LAB_TEST(0x00425090, 21, FUN_00425090) {
    typedef uint32_t(__stdcall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x00425090;
    lab::CallMocks cm;
    cm.mock(0x005C1830, (void*)&M5C1830);
    cm.sites({0x0042509D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[16];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        void* const a1 = (void*)(uintptr_t)c.rng.u32();
        void* const a2 = (void*)(uintptr_t)c.rng.u32();
        void* const a3 = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a1, a2, a3); }, [&] { return h2::impl::FUN_00425090(nullptr, nullptr, a1, a2, a3); });
    }
}
