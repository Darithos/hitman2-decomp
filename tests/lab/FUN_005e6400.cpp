// Differential test: FUN_005e6400 (0x005E6400) against the original code (__thiscall, one argument a, RET 4): p = 0x005C9380(0x1D) ; 0x005E6440(ECX = p + 0xD, EDX = a) ; return p.
// 0x005C9380 is mocked as a __stdcall function (RET 4, ECX not read by the real callee) returning a random full value; 0x005E6440 is a REGISTER-convention callee (ECX and EDX are inputs,
// no stack argument, plain RET): a __fastcall(ecx, edx) mock that logs both registers. Full EAX (= p) compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e6400.cpp"

namespace {
uint32_t __stdcall M5C9380(uint32_t size) {
    lab::rec(0x005C9380, nullptr, size);
    return lab::ret32();
}
uint32_t __fastcall M5E6440(void* ecx, uint32_t edx) {
    lab::rec(0x005E6440, ecx, edx);
    return lab::ret32();
}
}

LAB_TEST(0x005E6400, 28, FUN_005e6400) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005E6400;
    lab::CallMocks cm;
    cm.mock(0x005C9380, (void*)&M5C9380);
    cm.mock(0x005E6440, (void*)&M5E6440);
    cm.sites({0x005E6403, 0x005E6411});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[16];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        const uint32_t a = c.rng.u32();
        void* const ecx = (void*)(uintptr_t)c.rng.u32();           // the original never reads ECX at entry: garbage on purpose
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecx, a); }, [&] { return h2::impl::FUN_005e6400(ecx, nullptr, a); });
    }
}
