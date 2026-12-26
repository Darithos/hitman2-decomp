// Differential test: FUN_00570170 (0x00570170): 0x00584AB0(this, other) (mocked at 0x0057017A, __thiscall RET 4); r = this.vf14() (slot 0x38, no stack argument); return other.vf0(r) (slot 0, one stack
// argument). Both virtual slots are NAKED EAX pass-through mocks: they log ECX, their entry EAX (the vtable pointer for vf14, r for vf0) and the stack argument, and return the entry EAX unchanged /
// with only AL replaced / zero / random, so a missing preload thunk or a wrongly pushed result shows up. EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00570170.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 6) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        case 3: return 0;
        case 4: return lab::ret32();
        default: return (eaxIn & 0xFFFFFF00u) | 1u;
    }
}
uint32_t __cdecl H0(uint32_t id, void* ecxv, uint32_t eaxIn) { lab::rec(id, ecxv, eaxIn); return Leak(eaxIn); }
uint32_t __cdecl H1(uint32_t id, void* ecxv, uint32_t eaxIn, uint32_t a) { lab::rec(id, ecxv, eaxIn, a); return Leak(eaxIn); }
__declspec(naked) void P14() { __asm { push eax
                                       push ecx
                                       push 14
                                       call H0
                                       add  esp, 12
                                       ret } }
__declspec(naked) void Q0() { __asm { push dword ptr [esp + 4]
                                      push eax
                                      push ecx
                                      push 0
                                      call H1
                                      add  esp, 16
                                      ret  4 } }
} // namespace

LAB_TEST(0x00570170, 35, FUN_00570170) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00570170;
    lab::CallMocks cm;
    cm.mock(0x00584AB0, (void*)&lab::MockU32<0x00584AB0, void*>::fn);   // __thiscall, RET 4
    cm.sites({0x0057017A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSelf, vtOther;
    vtSelf.set(14, (void*)&P14);
    vtOther.set(0, (void*)&Q0);
    alignas(16) uint8_t self[0x20], other[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(other, 0, vtOther.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, other); }, [&] { return h2::impl::FUN_00570170(self, nullptr, other); });
    }
}
