// Differential test: ZGEOM_vf043 (0x0043E5B0) against the original code. The only call (0x005C2C10) is a __fastcall-style function: ECX = a1, EDX = a2, two stack
// arguments (a3, a4), RET 8. The mock logs ECX, EDX and both stack arguments and returns a scripted EAX, which must come back unchanged (full 32 bits).
// The original's own ECX (this) and EDX at entry are ignored: ours is entered with different values.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf043.cpp"

namespace {
uint32_t __fastcall Callee5C2C10(void* ecx, void* edx, uint32_t a3, uint32_t a4) {
    lab::rec(0x005C2C10, ecx, edx, a3, a4);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0043E5B0, 26, ZGEOM_vf043) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0043E5B0;
    lab::CallMocks cm;
    cm.mock(0x005C2C10, (void*)&Callee5C2C10);
    cm.sites({0x0043E5C2});                                                       // the `call 0x005c2c10` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = lab::specialF32(c.rng);   // a4 is a float's raw bits (also NaNs: they must not be altered)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); },
                  [&] { return h2::impl::ZGEOM_vf043((void*)(uintptr_t)~a3, (void*)(uintptr_t)a4, (void*)(uintptr_t)a1, (void*)(uintptr_t)a2, (void*)(uintptr_t)a3, a4); });
    }
}
