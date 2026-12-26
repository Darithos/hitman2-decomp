// Differential test: FUN_00616370 (0x00616370) against the original code. The object at this+0x36 gets a mock vtable whose slot 164
// (+0x290, pops 1 dword) is a naked pass-through mock: it logs (ecx, arg) and, at random, returns WITHOUT changing EAX (entry EAX) or
// returns a scripted full EAX. The entry-EAX case is only right when the reimplementation enters the slot with the original's EAX
// (vtable pointer on even calls, previous result on odd calls). The 23 stored dwords and the full EAX are compared.
#include "lab.h"
#include "../../src/engine/FUN_00616370.cpp"

namespace {
uint32_t __cdecl FUN_00616370_H164(void* ecxv, uint32_t arg, uint32_t eaxIn) {
    lab::rec(164u, ecxv, arg);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;               // slot returned without writing EAX
    return lab::ret32();
}
__declspec(naked) void FUN_00616370_M164() {   // __thiscall(arg), RET 4
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call FUN_00616370_H164
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x00616370, 442, FUN_00616370) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00616370;
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t obj[0x40];
    lab::MockVT vt;
    vt.set(164, (void*)&FUN_00616370_M164);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0x36, obj);
        lab::putp(obj, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00616370(self, nullptr); });
    }
}
