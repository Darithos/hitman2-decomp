// Differential test: ZItemWeapon_vf197 (0x00476FF0) against the original code, with mock vtables for the two virtual calls. The full EAX is compared (the original returns, and stores
// at this->+0xA7, the EAX the slot-206 call leaves).
// Both mocks are NAKED so they see the EAX they are entered with and log it (the original enters slot 203 with the vtable pointer and slot 206 with p, the slot-203 result):
//  * slot 203 (no stack arguments): returns a pointer from g_retPtrs (writes EAX completely: the result is dereferenced);
//  * slot 206 (one stack argument, RET 4): like the real methods 0x0047E180 / 0x00484B70 (a bare `ret`) it sometimes returns WITHOUT writing EAX (EAX = p), sometimes writes only AL,
//    sometimes all of EAX. A reimplementation that does not preload EAX = p returns / stores the wrong value.
#include "lab.h"
#include "../../src/weapons/ZItemWeapon_vf197.cpp"

namespace {
void* __cdecl H203(void* ecxv, uint32_t eaxIn) {
    lab::rec(203, ecxv, eaxIn);
    return lab::retPtr();
}
uint32_t __cdecl H206(void* ecxv, uint32_t eaxIn, uint32_t a1) {
    lab::rec(206, ecxv, a1, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0: return eaxIn;                                                      // returns without writing EAX
    case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // writes only AL
    default: return lab::ret32();                                              // writes all of EAX
    }
}
__declspec(naked) void M203() {             // __thiscall, no stack arguments, RET 0
    __asm {
        push eax
        push ecx
        call H203
        add  esp, 8
        ret
    }
}
__declspec(naked) void M206() {             // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H206
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x00476FF0, 36, ZItemWeapon_vf197) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00476FF0;
    lab::MockVT vtSelf, vtOther;
    vtSelf.set(203, (void*)&M203);
    vtOther.set(206, (void*)&M206);
    alignas(16) uint8_t self[0xB0], other[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    lab::g_retPtrs = {other, self};                                 // the second call may also land on this object (its slot 206 is then a trap: skipped by the log)
    lab::g_retPtrs = {other};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(other, 0, vtOther.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZItemWeapon_vf197(self, nullptr); });
    }
}
