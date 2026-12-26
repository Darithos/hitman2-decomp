// Differential test: ZMovementBase_GetActiveAnim (0x004583E0, __thiscall, five stack arguments, RET 0x14) against the original code: `fld dword [ecx+0xC] ; ret 0x14` returns the float in ST0.
// No calls. The field takes zeros, +-1, denormals, huge values, quiet AND signalling NaNs, infinities and random bits; the lambdas compare the result as raw float bits (a signalling NaN comes back
// quieted by FLD in both). The x87 tag word after the call is compared by lab::Both (ST0 stays pushed in both). EAX is not written by either (not compared: a float function).
// Run at FNLAB_PC=24 and 53.
#include "lab.h"
#include "../../src/engine/ZMovementBase_GetActiveAnim.cpp"

LAB_TEST(0x004583E0, 6, ZMovementBase_GetActiveAnim) {
    typedef float(__thiscall * Fn)(void*, void*, const void*, const void*, const void*, const void*);
    const Fn original = (Fn)0x004583E0;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::put32(self, 0xC, lab::specialF32(c.rng));
        void* const a1 = (void*)(uintptr_t)c.rng.u32();
        const void* const a2 = (const void*)(uintptr_t)c.rng.u32();
        const void* const a3 = (const void*)(uintptr_t)c.rng.u32();
        const void* const a4 = (const void*)(uintptr_t)c.rng.u32();
        const void* const a5 = (const void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(),
                  [&] { const float f = original(self, a1, a2, a3, a4, a5); uint32_t u; memcpy(&u, &f, 4); return u; },
                  [&] { const float f = h2::impl::ZMovementBase_GetActiveAnim(self, nullptr, a1, a2, a3, a4, a5); uint32_t u; memcpy(&u, &f, 4); return u; });
    }
}
