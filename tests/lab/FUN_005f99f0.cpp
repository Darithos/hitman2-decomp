// Differential test: FUN_005f99f0 (0x005F99F0) against the original code (__thiscall, no argument, plain RET). Three virtual calls through this's vtable, none with a stack argument: slot 3 (its AL
// decides), slot 0 (result dead) and slot 22 (its upper EAX bits reach the result). Slots 3 and 22 are NAKED mocks that log their entry EAX (= the vtable pointer in the original, so a missing
// preload shows up in the call log) and sometimes return it untouched, sometimes write only AL, sometimes all of EAX; slot 3 returns AL == 0 about a third of the time. The full EAX is compared,
// the "ready" byte this[0x801C] is part of the post-state.
#include "lab.h"
#include "../../src/engine/FUN_005f99f0.cpp"

namespace {
uint32_t Res3(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;                                                           // untouched EAX (AL = low byte of the vtable pointer)
        case 1: return (lab::ret32() & 0xFFFFFF00u);                                    // AL = 0, upper bits random
        case 2: return (eaxIn & 0xFFFFFF00u);                                           // AL = 0, upper bits = entry EAX
        default: return (eaxIn & 0xFFFFFF00u) | (1u + (lab::ret32() % 255u));            // only AL written, non-zero
    }
}
uint32_t Res22(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H3(uint32_t eaxIn, void* self) { lab::rec(3, self, eaxIn); return Res3(eaxIn); }
uint32_t __cdecl H22(uint32_t eaxIn, void* self) { lab::rec(22, self, eaxIn); return Res22(eaxIn); }
__declspec(naked) void M3() { __asm { push ecx
                                      push eax
                                      call H3
                                      add  esp, 8
                                      ret } }
__declspec(naked) void M22() { __asm { push ecx
                                       push eax
                                       call H22
                                       add  esp, 8
                                       ret } }
} // namespace

LAB_TEST(0x005F99F0, 37, FUN_005f99f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F99F0;
    lab::MockVT vt;
    vt.set(3, (void*)&M3);
    vt.set(0, (void*)&lab::MockU32<0>::fn);
    vt.set(22, (void*)&M22);
    static uint8_t self[0x8040];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, 0x40);
        lab::fill(c.rng, self + 0x8000, 0x40);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f99f0(self, nullptr); });
    }
}
