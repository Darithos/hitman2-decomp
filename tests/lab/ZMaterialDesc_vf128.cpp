// Differential test: ZMaterialDesc_vf128 (0x00445940) against the original code. Lab v2 + global fixture 0x006A8C64 (g_pSysInterface, lab::SysIf; its +0x98 is the engine object).
//   The list embedded at engine+0xAEC has a mock vtable; its slot 1 (the real 0x005ADEC0: __thiscall, RET 4, ONE stack argument = this of the ZMaterialDesc) is a NAKED pass-through that
//   half of the time returns its ENTRY EAX unchanged (= the list pointer `eng+0xAEC` in the original): the reimplementation only matches if it preloads EAX like the original.
//   The log shows ECX (the list address) and the stack argument. Two list vtables alternate. The full 32-bit EAX is compared.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZMaterialDesc_vf128.cpp"

namespace {
uint32_t __cdecl H(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(1u, self, a1);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x00445940, 29, ZMaterialDesc_vf128) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00445940;
    lab::MockVT vtA, vtB;
    vtA.set(1, (void*)&Mock);
    vtB.set(1, (void*)&Mock);
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(sys.engine, 0xAEC, (i & 1) ? vtA.slot : vtB.slot);       // the embedded list's vtable pointer (dword 0 of the list at engine+0xAEC)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZMaterialDesc_vf128(self, nullptr); });
    }
}
