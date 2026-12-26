// Differential test: ZTRACKLNKHM2_vf430 (0x0050CA90) against the original code. Lab v2: the virtual callee (slot 144 of the object at g_pSysInterface+0x98+0xAD8) is a
// naked mock with two stack arguments that, on half of the cases, returns its ENTRY EAX unchanged (the callee-EAX case: the result's bits 8..31 pass through SETNZ)
// and otherwise a scripted full EAX. Global fixtures: g_pSysInterface (SysIf); the address 0x0068E298 is only passed as an argument (not accessed).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf430.cpp"

namespace {
// The stub's stack layout: __cdecl(self, eaxIn, id, a1, a2); self = ECX, eaxIn = EAX at the call, id = the slot, a1/a2 = the two stack arguments.
uint32_t __cdecl HTwo(void* self, uint32_t eaxIn, uint32_t id, uint32_t a1, uint32_t a2) {
    lab::rec(id, self, a1, a2);
    if (lab::ret32() & 1) return eaxIn;                               // returns WITHOUT writing EAX
    return lab::ret32();
}
__declspec(naked) void MTwo144() {                                    // __thiscall, 2 stack arguments, RET 8: HTwo(ecx, eax, 144, a1, a2)
    __asm {
        push dword ptr [esp + 8]                                      // a2 (pushed first: the rightmost parameter)
        push dword ptr [esp + 8]                                      // a1
        push 144
        push eax
        push ecx
        call HTwo
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x0050CA90, 38, ZTRACKLNKHM2_vf430) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0050CA90;
    lab::MockVT vtX;
    vtX.set(144, (void*)&MTwo144);
    alignas(16) uint8_t self[0x10];                                   // the function does not use ECX
    alignas(16) uint8_t objX[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objX, sizeof objX);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objX, sizeof objX);
        sys.fill(c.rng);
        lab::putp(objX, 0, vtX.slot);
        lab::putp(sys.engine, 0x0AD8, objX);                          // engine object (sysif+0x98) -> +0xAD8 -> the object with the virtual method
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZTRACKLNKHM2_vf430(self, nullptr); });
    }
}
