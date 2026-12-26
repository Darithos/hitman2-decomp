// Differential test: FUN_00526030 (0x00526030, __thiscall, no stack argument, plain RET) against the original code. Four virtual calls on the object at this+0x10 (slots 131 = +0x20C, 115 = +0x1CC with
// the argument 0x2003E9, 408 = +0x660, 9 = +0x24) are NAKED mocks that log ECX, the argument and the ENTRY EAX and sometimes return without writing EAX / write only AL / write all of EAX: the original's EAX
// chain (vtable -> r1 -> vf115 -> r2 -> ...) and its final EAX (r2 when AL == 0, else the vf9 result) are compared in full, and the log shows a missing preload. The AL of the vf115 result is driven both ways.
#include "lab.h"
#include "../../src/engine/FUN_00526030.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;                                                                 // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                         // only AL written (often 0)
        case 2: return lab::ret32() & 0xFFFFFF00u;                                             // AL = 0, upper bits random
        default: return lab::ret32();                                                          // all of EAX
    }
}
uint32_t __cdecl H0(uint32_t id, void* self, uint32_t eaxIn) { lab::rec(id, self, eaxIn); return Leak(eaxIn); }
uint32_t __cdecl H1(uint32_t id, void* self, uint32_t eaxIn, uint32_t a) { lab::rec(id, self, a, eaxIn); return Leak(eaxIn); }
__declspec(naked) void M131() { __asm { push eax
                                        push ecx
                                        push 131
                                        call H0
                                        add  esp, 12
                                        ret } }
__declspec(naked) void M115() { __asm { push dword ptr [esp + 4]
                                        push eax
                                        push ecx
                                        push 115
                                        call H1
                                        add  esp, 16
                                        ret  4 } }
__declspec(naked) void M408() { __asm { push eax
                                        push ecx
                                        push 408
                                        call H0
                                        add  esp, 12
                                        ret } }
__declspec(naked) void M9() { __asm { push eax
                                      push ecx
                                      push 9
                                      call H0
                                      add  esp, 12
                                      ret } }
} // namespace

LAB_TEST(0x00526030, 59, FUN_00526030) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00526030;
    lab::MockVT vt;
    vt.set(131, (void*)&M131);
    vt.set(115, (void*)&M115);
    vt.set(408, (void*)&M408);
    vt.set(9, (void*)&M9);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t hm[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(hm, sizeof hm);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, hm, sizeof hm);
        lab::putp(hm, 0, vt.slot);
        lab::putp(self, 0x10, hm);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00526030(self, nullptr); });
    }
}
