// Differential test: CMouseGroup_Load2 (0x004BE370, __thiscall, plain RET) against the original code. Virtual slot 9 (no stack argument) is a NAKED mock and the direct callee 0x004BE390
// (Setup, one stack argument, RET 4, mocked at the site 0x004BE37B) is a NAKED pass-through too: both log ECX, the entry EAX and the stack argument and sometimes return their entry EAX
// or write only AL, so a missing EAX preload shows in the log and in the full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CMouseGroup_Load2.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H9(void* ecxv, uint32_t eaxIn) {
    lab::rec(9, ecxv, eaxIn);
    return Leak(eaxIn);
}
uint32_t __cdecl H4BE390(void* ecxv, uint32_t eaxIn, uint32_t a) {
    lab::rec(0x004BE390, ecxv, a, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M9() {                   // virtual slot 9: __thiscall, no stack argument, RET 0
    __asm {
        push eax
        push ecx
        call H9
        add  esp, 8
        ret
    }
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

LAB_TEST(0x004BE370, 18, CMouseGroup_Load2) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004BE370;
    lab::CallMocks cm;
    cm.mock(0x004BE390, (void*)&M4BE390);
    cm.sites({0x004BE37B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(9, (void*)&M9);
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CMouseGroup_Load2(self, nullptr); });
    }
}
