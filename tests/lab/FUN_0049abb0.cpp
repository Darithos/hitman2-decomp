// Differential test: FUN_0049abb0 (0x0049ABB0) against the original code (__thiscall, one unused stack argument, RET 4). Two virtual calls through this: vf9 (no stack argument, called with the
// CALLER's EAX) and vf32 (two stack arguments: this->0x6E re-read after the vf9 call, and the vf9 result). Both slots are NAKED mocks that sometimes return WITHOUT writing EAX, sometimes
// write only AL, sometimes all of EAX (the entry EAX is logged as well, so a missing preload in the reimplementation shows up in the call log). The vf9 mock sometimes rewrites this->0x6E
// (proves the re-read). The original is entered through lab::EaxThunk with a random EAX that is also passed as `entryEax`; the final EAX = (r32 & 0xFFFFFF00) | 1 is compared in full.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0049abb0.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }   // only AL written
        default: return lab::ret32();                                             // all of EAX
    }
}
uint32_t __cdecl H9(uint32_t eaxIn, void* self) {
    lab::rec(9, self, eaxIn);
    if (lab::ret32() & 1) lab::put32(self, 0x6E, lab::ret32());                   // the vf9 callee changes this->0x6E
    return PartialEax(eaxIn);
}
uint32_t __cdecl H32(uint32_t eaxIn, void* self, uint32_t a1, uint32_t a2) {
    lab::rec(32, self, a1, a2, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M9() { __asm { push ecx
                                      push eax
                                      call H9
                                      add  esp, 8
                                      ret } }
__declspec(naked) void M32() { __asm { push dword ptr [esp + 8]
                                       push dword ptr [esp + 8]
                                       push ecx
                                       push eax
                                       call H32
                                       add  esp, 16
                                       ret  8 } }
} // namespace

LAB_TEST(0x0049ABB0, 33, FUN_0049abb0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0049ABB0);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(9, (void*)&M9);
    vt.set(32, (void*)&M32);
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_0049abb0(self, k, a); });
    }
}
