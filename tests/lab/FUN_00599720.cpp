// Differential test: FUN_00599720 (0x00599720, __thiscall, no stack argument, plain RET) against the original code. The direct call 0x004029D0 (operator delete: __cdecl, one stack argument
// popped by the caller) is a NAKED pass-through mock: it logs its argument and its entry EAX (= the pointer) and returns the entry EAX unchanged / with only AL replaced / random, as the real
// callee can. [this] is zero in about a quarter of the cases (EAX = 0, no call).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00599720.cpp"

namespace {
uint32_t __cdecl H4029D0(uint32_t eaxIn, uint32_t p) {
    lab::rec(0x004029D0, nullptr, p, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M4029D0() {                                  // __cdecl, one stack argument (at [esp+4]), plain RET
    __asm {
        push dword ptr [esp + 4]
        push eax
        call H4029D0
        add  esp, 8
        ret
    }
}
// ECX set, no stack argument, plain RET.
__declspec(noinline) uint32_t Drive(void* fn, void* ecxv) {
    uint32_t r;
    __asm {
        push ebx
        mov  ebx, fn
        mov  ecx, ecxv
        call ebx
        pop  ebx
        mov  r, eax
    }
    return r;
}
} // namespace

LAB_TEST(0x00599720, 14, FUN_00599720) {
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&M4029D0);
    cm.sites({0x00599727});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x20];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        if (c.rng.below(4) == 0) *reinterpret_cast<uint32_t*>(self) = 0;
        const uint32_t edxv = c.rng.u32();
        (void)edxv;
        lab::Both(c, sc, c.rng.u32(), [&] { return Drive((void*)0x00599720, self); },
                  [&] { return Drive((void*)&h2::impl::FUN_00599720, self); });
    }
}
