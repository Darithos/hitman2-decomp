// Differential test: FUN_004a3470 (0x004A3470) against the original code (__thiscall, no stack argument, plain RET). this->0x6E is null (EAX stays the CALLER's EAX) or an object whose
// vf127 (slot 0x1FC, one stack argument) is a NAKED mock entered with EAX = the object's vtable pointer; it sometimes returns WITHOUT writing EAX, sometimes writes only AL, sometimes
// all of EAX. The original is entered through lab::EaxThunk with a random EAX that is also passed as `entryEax`; the full EAX is compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_004a3470.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }   // only AL written
        default: return lab::ret32();                                             // all of EAX
    }
}
uint32_t __cdecl H127(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(127, self, a, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M127() { __asm { push dword ptr [esp + 4]
                                        push ecx
                                        push eax
                                        call H127
                                        add  esp, 12
                                        ret  4 } }
} // namespace

LAB_TEST(0x004A3470, 18, FUN_004a3470) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004A3470);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(127, (void*)&M127);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0x6E, c.rng.below(4) == 0 ? nullptr : (void*)obj);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004a3470(self, k); });
    }
}
