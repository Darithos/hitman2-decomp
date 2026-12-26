// Differential test: FUN_005f4040 (0x005F4040, __thiscall, no stack argument, plain RET). Three member objects: this+0x1C (vf16 no argument, then vf1(1)), this+0x20 (vf0(1)) and this+0x14
// (COM-style Release through a naked EAX pass-through mock: ECX = vtable, one stack argument). The void slots are MockVoid (the original ignores their results); each pointer is null or an
// object about half of the time; the full EAX (Release result or 0) and the cleared fields are compared.
#include "lab.h"
#include "../../src/engine/FUN_005f4040.cpp"

namespace {
uint32_t __cdecl N4040_H(uint32_t eaxIn, uint32_t ecxIn, uint32_t a) {
    lab::rec(2, nullptr, ecxIn, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void N4040_Rel() { __asm { push dword ptr [esp + 4]
                                             push ecx
                                             push eax
                                             call N4040_H
                                             add  esp, 12
                                             ret  4 } }
} // namespace

LAB_TEST(0x005F4040, 70, FUN_005f4040) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F4040;
    lab::MockVT vt;
    vt.set(16, (void*)&lab::MockVoid<16>::fn);
    vt.set(1, (void*)&lab::MockVoid<1, uint32_t>::fn);
    vt.set(0, (void*)&lab::MockVoid<0, uint32_t>::fn);
    vt.set(2, (void*)&N4040_Rel);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t o1[0x40], o2[0x40], o3[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o1, sizeof o1);
    sc.add(o2, sizeof o2);
    sc.add(o3, sizeof o3);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o1, sizeof o1);
        lab::fill(c.rng, o2, sizeof o2);
        lab::fill(c.rng, o3, sizeof o3);
        lab::putp(o1, 0, vt.slot);
        lab::putp(o2, 0, vt.slot);
        lab::putp(o3, 0, vt.slot);
        lab::put32(self, 0x1C, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)o1);
        lab::put32(self, 0x20, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)o2);
        lab::put32(self, 0x14, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)o3);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f4040(self, nullptr); });
    }
}
