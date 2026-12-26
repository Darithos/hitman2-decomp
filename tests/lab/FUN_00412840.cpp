// Differential test: FUN_00412840 (0x00412840) against the original (__thiscall, no stack argument, plain RET). this.vf4(), then Release + clear this+0x12 (re-read after vf4, whose mock may swap or clear the field); EAX = (Release or 0) & ~0xFF | 1.
// The device at this+0x12 is one of two mock objects (or null, one case in five) whose vtable has COM-style __stdcall mocks (the object is the ONLY stack argument, ECX = the
// vtable pointer is ignored) in the slots the function uses (this-vtable slot 4; Release = slot 2); each logs the object it was called with and returns a scripted HRESULT (the two retry codes
// 0x8007001E / 0x8007000C, 0, 1, a random value). The full EAX, this+0x11, this+0x12 and every call are compared.
#include "lab.h"
#include "../../src/engine/FUN_00412840.cpp"

namespace {
alignas(16) uint8_t g_self[0x80];
alignas(16) uint8_t g_objA[0x40];
alignas(16) uint8_t g_objB[0x40];

uint32_t Pick() {
    const uint32_t r = lab::ret32();
    switch (r % 7) {
    case 0: return 0x8007001Eu;
    case 1: return 0x8007000Cu;
    case 2: return 0u;
    case 3: return 1u;
    case 4: return 0x80070005u;
    default: return lab::ret32();
    }
}
// What a mock does to this+0x12 (the field is re-read by the original after the call): mode 1 = maybe swap to the other object, mode 2 = maybe swap or clear it.
void Mutate(void* obj, uint32_t r) {
    const int mode = 2;
    if (mode == 0) return;
    const uint32_t w = (r >> 4) & 3;
    void* other = (obj == (void*)g_objA) ? (void*)g_objB : (void*)g_objA;
    if (w == 0) lab::putp(g_self, 0x12, other);
    else if (w == 1 && mode == 2) lab::put32(g_self, 0x12, 0);
}
uint32_t __stdcall Slot2(void* obj) { lab::rec(2, obj); const uint32_t r = lab::ret32(); return r; }                              // Release
uint32_t __stdcall Slot7(void* obj) { lab::rec(7, obj); const uint32_t r = Pick(); Mutate(obj, lab::ret32()); return r; }       // Acquire
uint32_t __stdcall Slot8(void* obj) { lab::rec(8, obj); const uint32_t r = Pick(); Mutate(obj, lab::ret32()); return r; }       // Unacquire
uint32_t __fastcall Vf4(void* self, void*) { lab::rec(4, self); const uint32_t r = lab::ret32(); Mutate(g_objA, r); return r; }   // this.vf4() of FUN_00412840
}

LAB_TEST(0x00412840, 32, FUN_00412840) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00412840;
    lab::MockVT vtDev, vtSelf;
    vtDev.set(2, (void*)&Slot2);
    vtDev.set(7, (void*)&Slot7);
    vtDev.set(8, (void*)&Slot8);
    vtSelf.set(4, (void*)&Vf4);
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_objA, sizeof g_objA);
    sc.add(g_objB, sizeof g_objB);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_objA, sizeof g_objA);
        lab::fill(c.rng, g_objB, sizeof g_objB);
        lab::putp(g_self, 0, vtSelf.slot);
        lab::putp(g_objA, 0, vtDev.slot);
        lab::putp(g_objB, 0, vtDev.slot);
        const uint32_t sel = c.rng.below(5);
        if (sel == 0) lab::put32(g_self, 0x12, 0);
        else lab::putp(g_self, 0x12, (sel & 1) ? (void*)g_objA : (void*)g_objB);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self); }, [&] { return h2::impl::FUN_00412840(g_self, nullptr); });
    }
}
