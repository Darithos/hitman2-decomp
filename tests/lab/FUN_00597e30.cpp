// Differential test: FUN_00597e30 (0x00597E30) against the original code. __thiscall, one stack argument (a float, passed through as a dword), RET 4. Direct callees: 0x00598560 (__thiscall, no
// stack argument, plain RET, result unused; mocked at 0x00597E52 and 0x00597E5D) and 0x005988B0 (__thiscall, 1 stack arg, RET 4; mocked at 0x00597E6A) as a NAKED EAX pass-through that logs ECX,
// the entry EAX (= a1) and its argument and returns the entry EAX / AL replaced / random: the function's EAX is that result in full. The four float constants stored at this+0x11.. are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00597e30.cpp"

namespace {
uint32_t __cdecl sri97e30_H(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(0x005988B0, ecxIn, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void sri97e30_M() { __asm { push dword ptr [esp + 4]
                                             push ecx
                                             push eax
                                             call sri97e30_H
                                             add  esp, 12
                                             ret  4 } }
} // namespace

LAB_TEST(0x00597E30, 67, FUN_00597e30) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00597E30;
    lab::CallMocks cm;
    cm.mock(0x00598560, (void*)&lab::MockVoid<0x00598560>::fn);
    cm.mock(0x005988B0, (void*)&sri97e30_M);
    cm.sites({0x00597E52, 0x00597E5D, 0x00597E6A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xC0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_00597e30(self, nullptr, a); });
    }
}
