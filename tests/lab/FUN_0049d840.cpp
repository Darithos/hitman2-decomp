// Differential test: FUN_0049d840 (0x0049D840) against the original code (__thiscall, no stack argument, plain RET). The direct call 0x0049D8A0 (__thiscall, no stack argument) is a NAKED
// mock at its call site 0x0049D843 that, like the real callee, sometimes returns WITHOUT writing EAX; then this->0x78 (null or an object) gets vf0(1) (a naked mock, entered with
// EAX = the object's vtable pointer, one stack argument). The original is entered through lab::EaxThunk with a random EAX that is also passed as `entryEax`; the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0049d840.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }   // only AL written
        default: return lab::ret32();                                             // all of EAX
    }
}
uint32_t __cdecl H8A0(uint32_t eaxIn, void* self) {
    lab::rec(0x0049D8A0, self, eaxIn);
    return PartialEax(eaxIn);
}
uint32_t __cdecl H0(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(0, self, a, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M8A0() { __asm { push ecx
                                        push eax
                                        call H8A0
                                        add  esp, 8
                                        ret } }
__declspec(naked) void M0() { __asm { push dword ptr [esp + 4]
                                      push ecx
                                      push eax
                                      call H0
                                      add  esp, 12
                                      ret  4 } }
} // namespace

LAB_TEST(0x0049D840, 23, FUN_0049d840) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0049D840);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0049D8A0, (void*)&M8A0);
    cm.sites({0x0049D843});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(0, (void*)&M0);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0x78, c.rng.below(4) == 0 ? nullptr : (void*)obj);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0049d840(self, k); });
    }
}
