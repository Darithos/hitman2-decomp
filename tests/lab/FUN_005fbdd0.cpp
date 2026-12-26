// Differential test: FUN_005fbdd0 (0x005FBDD0, constructor) against the original code. The base constructor 0x005FBD10 (__thiscall, no stack argument, plain RET) is mocked with a NAKED mock
// that logs ECX and preserves ECX and EDX like the real callee (the original keeps `this` in ECX across that call). EAX = this (full) is compared; vtable and [this+8] are written.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005fbdd0.cpp"

namespace {
void __cdecl H(uint32_t id, void* self) { lab::rec(id, self); }
__declspec(naked) void M5FBD10() {                 // __thiscall, no stack argument, plain RET; EAX scrambled, ECX / EDX preserved
    __asm {
        push edx
        push ecx
        push ecx
        push 0x005FBD10
        call H
        add  esp, 8
        pop  ecx
        pop  edx
        mov  eax, 0x13572468
        ret
    }
}
} // namespace

LAB_TEST(0x005FBDD0, 21, FUN_005fbdd0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FBDD0;
    lab::CallMocks cm;
    cm.mock(0x005FBD10, (void*)&M5FBD10);
    cm.sites({0x005FBDD0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_005fbdd0(self, nullptr); });
    }
}
