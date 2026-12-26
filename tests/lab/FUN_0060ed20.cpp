// Differential test: FUN_0060ed20 (0x0060ED20) against the original code. __thiscall, one stack argument (RET 4); g_pSysInterface (0x006A8C64) -> +0x18A0 -> +0x1C -> object with
// a mock vtable whose slot 33 (0x84) is a NAKED pass-through taking 8 stack arguments (RET 0x20): it logs ECX, its ENTRY EAX and all 8 arguments, and returns (scripted) either the entry
// EAX unchanged, only AL replaced, or a full value (callee-EAX rule: the original enters the callee with EAX = this).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_0060ed20.cpp"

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
uint32_t __cdecl H33(uint32_t eaxIn, void* self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8) {
    lab::rec(33, self, a1, a2, a3, a4, a5, a6, a7, a8, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M33() {
    __asm {
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push ecx
        push eax
        call H33
        add  esp, 40
        ret  32
    }
}
} // namespace

LAB_TEST(0x0060ED20, 60, FUN_0060ed20) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0060ED20;
    lab::MockVT vt;
    vt.set(33, (void*)&M33);
    alignas(16) uint8_t self[0x60], o1[0x40], o2[0x40];
    lab::Scene sc;
    lab::SysIf sys;
    sc.add(self, sizeof self);
    sc.add(o1, sizeof o1);
    sc.add(o2, sizeof o2);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o1, sizeof o1);
        lab::fill(c.rng, o2, sizeof o2);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x18A0, o1);
        lab::putp(o1, 0x1C, o2);
        lab::putp(o2, 0, vt.slot);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_0060ed20(self, nullptr, a1); });
    }
}
