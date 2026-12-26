// Differential test: FUN_00454420 (0x00454420) against the original code (__cdecl, one stack argument): EAX = [[sys+0x189C]+0xF4](p). The slot-61 mock is NAKED and, like a real callee,
// sometimes returns WITHOUT writing EAX (the entry EAX = p must come back), sometimes writes only AL, sometimes all of EAX; it logs ECX, the argument and the entry EAX.
// Global fixture: g_pSysInterface (0x006A8C64) -> sys block, with the pool object at sys+0x189C.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_00454420.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(slot, self, a, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M61() {                  // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        push 61
        call H
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x00454420, 25, FUN_00454420) {
    typedef uint32_t(__cdecl * Fn)(uint32_t);
    const Fn original = (Fn)0x00454420;
    alignas(16) uint8_t pool[0x40];
    lab::MockVT pvt;
    pvt.set(61, (void*)&M61);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(pool, sizeof pool);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, pool, sizeof pool);
        lab::putp(pool, 0, pvt.slot);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x189C, pool);
        const uint32_t p = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(p); }, [&] { return h2::impl::FUN_00454420(p); });
    }
}
