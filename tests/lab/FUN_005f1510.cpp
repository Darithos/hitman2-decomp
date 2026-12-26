// Differential test: FUN_005f1510 (0x005F1510) against the original code. __thiscall, no stack argument, plain RET. The only call, 0x006294B0 (__cdecl, one argument, plain RET, reads no ECX), is
// mocked at its call site (0x005F151E) by a NAKED EAX pass-through that logs its argument and its entry EAX (= the pointer p) and sometimes returns the EAX it was entered with / only AL
// replaced / a random value: the original's EAX at the ret is that result (p == 0: EAX = 0), compared in full. [this+0xA274] is cleared in both paths.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f1510.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H(uint32_t eaxIn, uint32_t a) {
    lab::rec(0x006294B0, nullptr, a);
    lab::g_env.log.push_back(eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M6294B0() {              // __cdecl, one stack argument, plain RET
    __asm {
        push dword ptr [esp + 4]
        push eax
        call H
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x005F1510, 34, FUN_005f1510) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F1510;
    lab::CallMocks cm;
    cm.mock(0x006294B0, (void*)&M6294B0);
    cm.sites({0x005F151E});
    if (!cm.ok()) c.fail("call mock setup failed");
    static uint8_t self[0xA280];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 0xA274, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f1510(self, nullptr); });
    }
}
