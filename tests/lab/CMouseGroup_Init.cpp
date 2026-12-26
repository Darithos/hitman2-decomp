// Differential test: CMouseGroup_Init (0x004BE360, __thiscall, RET 8) against the original code. The only call, 0x004BE390 (Setup: __thiscall, one stack argument, RET 4), is mocked at the
// call site 0x004BE365 by a NAKED pass-through that logs ECX, the entry EAX and the stack argument and sometimes returns its entry EAX (the real callee's EAX is that of a virtual call
// and may be untouched). The full EAX is compared; a1 (ignored by the original) is random.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CMouseGroup_Init.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H4BE390(void* ecxv, uint32_t eaxIn, uint32_t a) {
    lab::rec(0x004BE390, ecxv, a, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M4BE390() {              // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H4BE390
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004BE360, 13, CMouseGroup_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004BE360;
    lab::CallMocks cm;
    cm.mock(0x004BE390, (void*)&M4BE390);
    cm.sites({0x004BE365});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::CMouseGroup_Init(self, nullptr, a1, a2); });
    }
}
