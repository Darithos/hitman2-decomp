// Differential test: FUN_004543c0 (0x004543C0) against the original code (__thiscall, one stack argument, RET 4): r = [[sys+0x189C]+0x108]([this+0x30], a1); [this+0x30] = r; [this+0x3C] |= 1; EAX = r.
// The slot-66 mock is NAKED and, like a real callee, sometimes returns WITHOUT writing EAX (the entry EAX = the first argument must come back), sometimes writes only AL, sometimes all of
// EAX; it logs ECX, both arguments and the entry EAX. Global fixture: g_pSysInterface (0x006A8C64) -> sys block, with the pool object at sys+0x189C.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_004543c0.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(slot, self, a, b, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M66() {                  // __thiscall, two stack arguments, RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        push 66
        call H
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x004543C0, 42, FUN_004543c0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004543C0;
    alignas(16) uint8_t self[0x50];
    alignas(16) uint8_t pool[0x40];
    lab::MockVT pvt;
    pvt.set(66, (void*)&M66);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pool, sizeof pool);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pool, sizeof pool);
        lab::putp(pool, 0, pvt.slot);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x189C, pool);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_004543c0(self, nullptr, a1); });
    }
}
