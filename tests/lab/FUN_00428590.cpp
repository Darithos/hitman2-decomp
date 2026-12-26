// Differential test: FUN_00428590 (0x00428590) against the original code (__thiscall, no argument, plain RET). Three releases in order, each field read after the previous call:
//   this->4  : 0x004029D0 (operator delete, __cdecl, one argument, `push eax; call; add esp,4`): NAKED EAX-pass-through mock (EAX at the call = the pointer): logs the argument and the entry EAX,
//              returns it unchanged / with AL replaced / random; it also sometimes changes this->0 / this->0x10 (re-read afterwards);
//   this->0  : slot 0 of the object (call [vt], one stack argument 1, EAX at the call = the vtable pointer): NAKED pass-through mock, same shapes; it sometimes changes this->0x10;
//   this->0x10: slot 0 of the object, EAX at the call = the running EAX (the result of the previous step, or this->4 when nothing was called before).
// Every field is null / non-null independently (all eight combinations). The full EAX is compared (the whole EAX chain is the point of this test).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00428590.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_alt[2] = {nullptr, nullptr};
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
void Perturb() {
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) lab::putp(g_self, 0, g_alt[0]);
    if ((r & 0x70) == 0) lab::putp(g_self, 0x10, g_alt[1]);
    if ((r & 0x700) == 0) lab::put32(g_self, 0x10, 0);
}
uint32_t __cdecl HDel(uint32_t eaxIn, void* p) { lab::rec(0x004029D0, nullptr, p, eaxIn); Perturb(); return Leak(eaxIn); }
__declspec(naked) void MDel() { __asm { push dword ptr [esp + 4]
                                        push eax
                                        call HDel
                                        add  esp, 8
                                        ret } }
uint32_t __cdecl H0(uint32_t eaxIn, void* self, uint32_t flag) { lab::rec(0, self, flag, eaxIn); Perturb(); return Leak(eaxIn); }
__declspec(naked) void M0() { __asm { push dword ptr [esp + 4]
                                      push ecx
                                      push eax
                                      call H0
                                      add  esp, 12
                                      ret  4 } }
}

LAB_TEST(0x00428590, 46, FUN_00428590) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00428590;
    lab::MockVT ovt;
    ovt.set(0, (void*)&M0);
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&MDel);
    cm.sites({0x0042859B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], o1[0x20], o2[0x20], a1[0x20], a2[0x20];
    g_self = self; g_alt[0] = a1; g_alt[1] = a2;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o1, sizeof o1);
    sc.add(o2, sizeof o2);
    sc.add(a1, sizeof a1);
    sc.add(a2, sizeof a2);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o1, sizeof o1);
        lab::fill(c.rng, o2, sizeof o2);
        lab::fill(c.rng, a1, sizeof a1);
        lab::fill(c.rng, a2, sizeof a2);
        lab::putp(o1, 0, ovt.slot);
        lab::putp(o2, 0, ovt.slot);
        lab::putp(a1, 0, ovt.slot);
        lab::putp(a2, 0, ovt.slot);
        const uint32_t m = c.rng.below(8);
        lab::put32(self, 4, (m & 1) ? c.rng.u32() | 1u : 0u);            // the buffer pointer: only passed on, never dereferenced
        lab::putp(self, 0, (m & 2) ? (void*)o1 : nullptr);
        lab::putp(self, 0x10, (m & 4) ? (void*)o2 : nullptr);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00428590(self, nullptr); });
    }
}
