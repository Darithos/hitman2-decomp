// Differential test: FUN_005eb280 (0x005EB280) against the original code (__thiscall, one argument, RET 4): r = this.vf135(a1); return r ? *(uint32_t*)r : 0.
// Slot 135 (`call [vt+0x21C]`, RET 4 in the real class: 0x005EC3F0) is a NAKED EAX pass-through mock: it logs ECX, a1 and the EAX it is entered with (the vtable pointer in the original) and returns
// the entry EAX unchanged (like the real slot target, which writes only AL), null, or a pointer to one of two test blocks. A reimplementation that calls the slot without loading EAX the way the
// original does fails in the call log or in the dereferenced value. The full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_005eb280.cpp"

namespace {
alignas(16) uint8_t g_blkA[0x20], g_blkB[0x20];
uint32_t __cdecl H135(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(135, self, a1, eaxIn);
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;                                   // the callee leaves EAX untouched: r = the vtable pointer (readable)
        case 1: return 0u;
        case 2: return (uint32_t)(uintptr_t)g_blkA;
        default: return (uint32_t)(uintptr_t)g_blkB;
    }
}
__declspec(naked) void M135() {                                 // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H135
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x005EB280, 27, FUN_005eb280) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005EB280;
    lab::MockVT vt;
    vt.set(135, (void*)&M135);
    vt.set(0, (void*)0x12345678);                               // the first vtable dword is what `[r]` reads when r = the vtable pointer: make it recognisable
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_blkA, sizeof g_blkA);
    sc.add(g_blkB, sizeof g_blkB);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_blkA, sizeof g_blkA);
        lab::fill(c.rng, g_blkB, sizeof g_blkB);
        lab::putp(self, 0, vt.slot);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005eb280(self, nullptr, a1); });
    }
}
