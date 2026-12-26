// Differential test: FUN_0049b050 (0x0049B050) against the original code (__thiscall, no stack argument, plain RET). The byte this->0x7E is toggled with `setz al`, so only AL of the
// caller's EAX changes; the full EAX is then pushed to this->0x6E's vf46 (slot 0xB8, one stack argument) and the callee's result is returned. The vf46 mock is a NAKED mock that
// sometimes returns WITHOUT writing EAX, sometimes writes only AL, sometimes all of EAX; it logs its entry EAX (= the pushed value). The original is entered through lab::EaxThunk
// with a random EAX that is also passed as `entryEax`; the final EAX is compared in full.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0049b050.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }   // only AL written
        default: return lab::ret32();                                             // all of EAX
    }
}
uint32_t __cdecl H46(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(46, self, a, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M46() { __asm { push dword ptr [esp + 4]
                                       push ecx
                                       push eax
                                       call H46
                                       add  esp, 12
                                       ret  4 } }
} // namespace

LAB_TEST(0x0049B050, 24, FUN_0049b050) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0049B050);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(46, (void*)&M46);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0x6E, obj);
        if (c.rng.below(3) == 0) self[0x7E] = 0;                                  // the byte is zero: the flag becomes 1
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0049b050(self, k); });
    }
}
