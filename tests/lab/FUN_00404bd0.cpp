// Differential test: FUN_00404bd0 (0x00404BD0, __thiscall, no argument, plain RET). g_pSysInterface (0x006A8C64) points at a mock block whose dword +0x1704 points at an
// object with a mock vtable; its slot 0 is a naked mock that pops 4 (RET 4, from the original's frame) and logs ECX, its entry EAX (the original: the object pointer), its
// entry EDX (the original: the object's vtable) and the argument (this+0x84); it returns its entry EAX, a partial AL write over it or a random dword. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_00404bd0.cpp"

namespace {
uint32_t g_out_404bd0 = 0;
void __cdecl H0_404bd0(void* ecxIn, uint32_t eaxIn, uint32_t edxIn, uint32_t a1) {
    lab::rec(0, ecxIn, eaxIn, edxIn, a1);
    switch (lab::ret32() % 3) {
        case 0: g_out_404bd0 = eaxIn; break;
        case 1: g_out_404bd0 = (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); break;
        default: g_out_404bd0 = lab::ret32(); break;
    }
}
__declspec(naked) void M0_404bd0() {   // __thiscall, one stack argument, RET 4; EAX pass-through
    __asm {
        push dword ptr [esp + 4]
        push edx
        push eax
        push ecx
        call H0_404bd0
        add  esp, 16
        mov  eax, dword ptr [g_out_404bd0]
        ret  4
    }
}
alignas(16) uint8_t g_sys_404bd0[0x1800];
} // namespace

LAB_TEST(0x00404BD0, 25, FUN_00404bd0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00404BD0;
    alignas(16) uint8_t self[0xA0];
    alignas(16) uint8_t obj[0x40];
    lab::MockVT vt;
    vt.set(0, (void*)&M0_404bd0);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.globalPtr(0x006A8C64, g_sys_404bd0, sizeof g_sys_404bd0);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, g_sys_404bd0 + 0x1700, 0x10);
        lab::putp(obj, 0, vt.slot);
        lab::putp(g_sys_404bd0, 0x1704, obj);
        sc.randomizeGlobals(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00404bd0(self, nullptr); });
    }
}
