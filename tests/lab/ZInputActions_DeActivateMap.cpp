// Differential test: ZInputActions_DeActivateMap (0x00407C60) against the original code. Slot 22 of `this` (the lookup, __thiscall RET 4, a plain scripted pointer or null: the original
// dereferences the result) and slot 11 of the returned map object (__thiscall, no stack argument, RET 0: a NAKED pass-through that often returns the EAX it was called with, like the
// real 0x00409CC0 which never writes EAX). The full EAX is compared: it is the map pointer on the call path, 0 otherwise.
#include "lab.h"
#include "../../src/engine/ZInputActions_DeActivateMap.cpp"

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
uint32_t __cdecl H0(uint32_t id, void* self, uint32_t eaxIn) {
    lab::rec(id, self);
    return Leak(eaxIn);
}
__declspec(naked) void MMapSlot11() {          // __thiscall, no stack argument, RET 0
    __asm {
        push edx
        push eax
        push ecx
        push 11
        call H0
        add  esp, 12
        pop  edx
        ret
    }
}
} // namespace

LAB_TEST(0x00407C60, 24, ZInputActions_DeActivateMap) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x00407C60;
    lab::MockVT vt, mapVt;
    vt.set(22, (void*)&lab::MockPtr<22, const void*>::fn);
    mapVt.set(11, (void*)&MMapSlot11);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t map[0x40];
    lab::g_retPtrs = {map, nullptr};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(map, sizeof map);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, map, sizeof map);
        lab::putp(self, 0, vt.slot);
        lab::putp(map, 0, mapVt.slot);
        const void* name = (const void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name); }, [&] { return h2::impl::ZInputActions_DeActivateMap(self, nullptr, name); });
    }
    lab::g_retPtrs.clear();
}
