// Differential test: CBriefingMenu_Load2 (0x0052E7A0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface) -> a block whose +0x1704 holds the input-actions object;
// that object's slot 3 (RET 0xC, three stack arguments) is a NAKED mock that logs ECX and the three arguments and sometimes returns its ENTRY EAX unchanged (the preload check). The full
// EAX is compared.
#include "lab.h"
#include "../../src/game/CBriefingMenu_Load2.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H3(uint32_t id, void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(id, self, a1, a2, a3);
    return Leak(eaxIn);
}
__declspec(naked) void MSlot3() {                       // __thiscall, 3 stack arguments, RET 12
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        push 3
        call H3
        add  esp, 24
        ret  12
    }
}
} // namespace

LAB_TEST(0x0052E7A0, 29, CBriefingMenu_Load2) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x0052E7A0;
    lab::MockVT vt;
    vt.set(3, (void*)&MSlot3);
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::CBriefingMenu_Load2(nullptr, nullptr); });
    }
}
