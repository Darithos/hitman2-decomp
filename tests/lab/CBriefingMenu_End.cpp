// Differential test: CBriefingMenu_End (0x0052E1A0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface) -> a block whose +0x1704 holds the input-actions object;
// that object's slot 5 (RET 4, one stack argument) is a NAKED mock that logs ECX, the argument and (through the log) lets the test see whether EAX was preloaded with the system-interface
// pointer: it sometimes returns its ENTRY EAX unchanged, like a real callee may. The full EAX is compared.
#include "lab.h"
#include "../../src/ui/CBriefingMenu_End.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H1(uint32_t id, void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(id, self, a1);
    return Leak(eaxIn);
}
__declspec(naked) void MSlot5() {                       // __thiscall, 1 stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        push 5
        call H1
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x0052E1A0, 22, CBriefingMenu_End) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x0052E1A0;
    lab::MockVT vt;
    vt.set(5, (void*)&MSlot5);
    alignas(16) uint8_t sys[0x2000];
    alignas(16) uint8_t input[0x40];
    lab::Scene sc;
    sc.add(input, sizeof input);
    sc.globalPtr(0x006A8C64, sys, sizeof sys);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, sys, sizeof sys);
        lab::fill(c.rng, input, sizeof input);
        lab::putp(sys, 0x1704, input);
        lab::putp(input, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::CBriefingMenu_End(nullptr, nullptr); });
    }
}
