// Differential test: FUN_004051d0 (0x004051D0, __thiscall(this, a), RET 4) against the original code.
// self (0x100 bytes): a MockVT at +0xC8 (slot 28) and another at +0xAC (slot 30), MockU32 with one stack argument each (log ECX = the member address and a).
// g_pSysInterface (0x006A8C64, lab::SysIf fixture): slot 22 is a naked mock (one stack argument, RET 4) that logs ECX, a and its ENTRY EAX and returns the entry
// EAX, the entry EAX with AL replaced, or a random EAX (1/3 each). The full EAX is compared.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_004051d0.cpp"

namespace {
uint32_t __cdecl k051d0_H(void* self, uint32_t a, uint32_t eaxIn) {
    lab::rec(22u, self, a, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 3u) {
    case 0: return eaxIn;
    case 1: return (eaxIn & 0xFFFFFF00u) | (r >> 24);
    default: return lab::ret32();
    }
}
__declspec(naked) void k051d0_M() {
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call k051d0_H
        add  esp, 12
        ret  4
    }
}
alignas(16) uint8_t k051d0_self[0x100];
lab::SysIf k051d0_sys;
} // namespace

LAB_TEST(0x004051D0, 57, FUN_004051d0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004051D0;
    lab::MockVT vtA, vtB;
    vtA.set(28, (void*)&lab::MockU32<28, uint32_t>::fn);
    vtB.set(30, (void*)&lab::MockU32<30, uint32_t>::fn);
    k051d0_sys.vt.set(22, (void*)&k051d0_M);
    lab::Scene sc;
    sc.add(k051d0_self, sizeof k051d0_self);
    k051d0_sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, k051d0_self, sizeof k051d0_self);
        k051d0_sys.fill(c.rng);
        lab::putp(k051d0_self, 0xC8, vtA.slot);
        lab::putp(k051d0_self, 0xAC, vtB.slot);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(k051d0_self, a); },
                  [&] { return h2::impl::FUN_004051d0(k051d0_self, nullptr, a); });
    }
}
