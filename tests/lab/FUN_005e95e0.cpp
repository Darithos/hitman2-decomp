// Differential test: FUN_005e95e0 (0x005E95E0, __thiscall, no argument, plain RET): `mov eax,[ecx] ; push eax ; call 0x005F4400 ; pop ecx ; ret`. 0x005F4400 (__cdecl, one stack argument,
// plain RET, ignores ECX) is mocked at its call site by a NAKED pass-through that logs the argument and its ENTRY EAX (= [this]) and returns that EAX unchanged / with AL replaced / random,
// like the real callee (which can return without writing EAX): the reimplementation must preload EAX = [this]. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e95e0.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H5F4400(uint32_t eaxIn, uint32_t p) {
    lab::rec(0x005F4400, nullptr, p, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M5F4400() {              // __cdecl, one stack argument, plain RET
    __asm {
        push dword ptr [esp + 4]
        push eax
        call H5F4400
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x005E95E0, 10, FUN_005e95e0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005E95E0;
    lab::CallMocks cm;
    cm.mock(0x005F4400, (void*)&M5F4400);
    cm.sites({0x005E95E3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005e95e0(self, nullptr); });
    }
}
