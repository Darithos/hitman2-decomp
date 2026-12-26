// Differential test: FUN_005515d0 (0x005515D0, __thiscall, one argument, RET 4) against the original code. a1 = 0 / 1 / other (2, 0xFFFFFFFF, random). Virtual slots: this+0x84 (slot 33) is a
// naked mock returning one of two objects (logs ECX and its entry EAX: 0 resp. the vtable pointer); the objects' slots 185 and 183 are NAKED pass-throughs (return entry EAX / only AL replaced /
// random, log entry EAX = obj). EAX compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005515d0.cpp"

namespace {
alignas(16) uint8_t g_objA[0x40];
alignas(16) uint8_t g_objB[0x40];
uint32_t F5D0T_Partial(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl F5D0T_H33(uint32_t eaxIn, void* self) {
    lab::rec(33, self, eaxIn);
    return (uint32_t)(uintptr_t)((lab::ret32() & 1) ? g_objA : g_objB);
}
uint32_t __cdecl F5D0T_H185(uint32_t eaxIn, void* self) {
    lab::rec(185, self, eaxIn);
    return F5D0T_Partial(eaxIn);
}
uint32_t __cdecl F5D0T_H183(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(183, self, a, eaxIn);
    return F5D0T_Partial(eaxIn);
}
__declspec(naked) void F5D0T_S33() { __asm { push ecx
                                             push eax
                                             call F5D0T_H33
                                             add  esp, 8
                                             ret } }
__declspec(naked) void F5D0T_S185() { __asm { push ecx
                                              push eax
                                              call F5D0T_H185
                                              add  esp, 8
                                              ret } }
__declspec(naked) void F5D0T_S183() { __asm { push dword ptr [esp + 4]
                                              push ecx
                                              push eax
                                              call F5D0T_H183
                                              add  esp, 12
                                              ret  4 } }
} // namespace

LAB_TEST(0x005515D0, 72, FUN_005515d0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005515D0;
    lab::MockVT vtSelf, vtObj;
    vtSelf.set(33, (void*)&F5D0T_S33);
    vtObj.set(185, (void*)&F5D0T_S185);
    vtObj.set(183, (void*)&F5D0T_S183);
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_objA, sizeof g_objA);
    sc.add(g_objB, sizeof g_objB);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_objA, sizeof g_objA);
        lab::fill(c.rng, g_objB, sizeof g_objB);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(g_objA, 0, vtObj.slot);
        lab::putp(g_objB, 0, vtObj.slot);
        uint32_t a1;
        switch (c.rng.below(6)) {
            case 0: a1 = 0; break;
            case 1: a1 = 1; break;
            case 2: a1 = 2; break;
            case 3: a1 = 0xFFFFFFFFu; break;
            case 4: a1 = c.rng.u32(); break;
            default: a1 = c.rng.below(2); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005515d0(self, nullptr, a1); });
    }
}
