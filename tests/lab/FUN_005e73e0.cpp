// Differential test: FUN_005e73e0 (0x005E73E0, __thiscall(arg), RET 4). The member object at this+0xAC has a mock vtable whose slot 0 is a naked mock that pops 8
// (RET 8, from the original's frame), logs ECX, its entry EAX (the original: the member's vtable pointer), its entry EDX (the original: arg) and both stack dwords, and
// returns its entry EAX, a partial AL write over it or a random dword. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_005e73e0.cpp"

namespace {
uint32_t g_out_5e73e0 = 0;
void __cdecl H0_5e73e0(void* ecxIn, uint32_t eaxIn, uint32_t edxIn, uint32_t a1, uint32_t a2) {
    lab::rec(0, ecxIn, eaxIn, edxIn, a1, a2);
    switch (lab::ret32() % 3) {
        case 0: g_out_5e73e0 = eaxIn; break;
        case 1: g_out_5e73e0 = (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); break;
        default: g_out_5e73e0 = lab::ret32(); break;
    }
}
__declspec(naked) void M0_5e73e0() {   // __thiscall, two stack arguments, RET 8; EAX pass-through
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push edx
        push eax
        push ecx
        call H0_5e73e0
        add  esp, 20
        mov  eax, dword ptr [g_out_5e73e0]
        ret  8
    }
}
} // namespace

LAB_TEST(0x005E73E0, 24, FUN_005e73e0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005E73E0;
    alignas(16) uint8_t self[0xC0];
    lab::MockVT vt;
    vt.set(0, (void*)&M0_5e73e0);
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0xAC, vt.slot);
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_005e73e0(self, nullptr, arg); });
    }
}
