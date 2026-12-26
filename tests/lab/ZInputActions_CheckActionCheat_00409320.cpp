// Differential test: ZInputActions_CheckActionCheat_00409320 (0x00409320) against the original code. Global fixture: g_pSysInterface (0x006A8C64, lab::SysIf), the byte [sys+0x7B6]
// is driven to 0 and non-zero. Mock vtable slots 20 (0x50, __thiscall RET 4) and 11 (0x2C, __thiscall RET 8) are NAKED EAX pass-throughs; the FULL EAX is compared (path 1 returns the
// sysinterface pointer with its low byte cleared).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZInputActions_CheckActionCheat_00409320.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H1(uint32_t id, void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(id, self, a);
    return Leak(eaxIn);
}
uint32_t __cdecl H2(uint32_t id, void* self, uint32_t eaxIn, uint32_t a, uint32_t b) {
    lab::rec(id, self, a, b);
    return Leak(eaxIn);
}
__declspec(naked) void M20() {          // __thiscall, one stack argument, RET 4
    __asm {
        push edx
        push dword ptr [esp + 8]
        push eax
        push ecx
        push 20
        call H1
        add  esp, 16
        pop  edx
        ret  4
    }
}
__declspec(naked) void M11() {          // __thiscall, two stack arguments, RET 8
    __asm {
        push edx
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        push 11
        call H2
        add  esp, 20
        pop  edx
        ret  8
    }
}
} // namespace

LAB_TEST(0x00409320, 50, ZInputActions_CheckActionCheat_00409320) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, void*);
    const Fn original = (Fn)0x00409320;
    lab::MockVT vt;
    vt.set(20, (void*)&M20);
    vt.set(11, (void*)&M11);
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        sys.blk[0x7B6] = c.rng.below(3) == 0 ? 0 : (uint8_t)(c.rng.u32() | 1u);       // the cheat flag byte
        const void* name = (const void*)(uintptr_t)c.rng.u32();
        void* unused = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name, unused); }, [&] { return h2::impl::ZInputActions_CheckActionCheat_00409320(self, nullptr, name, unused); });
    }
}
