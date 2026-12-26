// Differential test: FUN_005e6620 (0x005E6620) against the original code: scriptvm.cpp, __thiscall (this, a), RET 4; C++ (two reverse loops, virtual calls, preload thunks for the two callee-EAX chains; no SEH frame).
// Flag byte [this+0x9B] & 0x80: only [this+0xA] = a, EAX = a. Otherwise two arrays of 8-byte records {object pointer +0, tag byte +4} (base [this+0x36], count [this+0x3E] and base [this+0x2A],
// count [this+0x32]) are walked backwards: the count is decremented and stored FIRST, a record with tag 4 gets a virtual call (slot 10 = vtable offset 0x28, no stack argument; the original has
// no push there) on its object, the tag is cleared and the count re-read. Then [this+0x98] = 0 (word); when a != [this+0x5A] the function 0x005E85E0 (__thiscall on [this+0x84], four stack
// arguments (this, a, this+0x5A, this+0x1E), RET 0x10; mocked at 0x005E66B5) runs; 0x005E7880 (__thiscall on this, one stack argument a, RET 4; mocked at 0x005E66BD) is the last call and its
// EAX is stored at [this+0x94] and returned (NAKED pass-through mock). Padding lea ebx,[ebx] at 0x005E666A (6 bytes): executed by the original, skipped by the C++ version (no semantic effect).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e6620.cpp"

namespace {
alignas(16) uint8_t g_self[0x100];
alignas(16) uint8_t g_arr1[0x40];
alignas(16) uint8_t g_arr2[0x40];
alignas(16) uint8_t g_obj[4][0x20];
uint32_t s6620_res(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl s6620_H(uint32_t eaxIn, void* ecxIn, uint32_t a) { lab::rec(0x005E7880, ecxIn, a, eaxIn); return s6620_res(eaxIn); }
__declspec(naked) void s6620_M2() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call s6620_H
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl s6620_H1(uint32_t eaxIn, void* ecxIn, uint32_t a, uint32_t b, uint32_t c, uint32_t d) { lab::rec(0x005E85E0, ecxIn, a, b, c, d, eaxIn); return s6620_res(eaxIn); }
__declspec(naked) void s6620_M1() {
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push ecx
        push eax
        call s6620_H1
        add  esp, 24
        ret  16
    }
}
} // namespace

LAB_TEST(0x005E6620, 174, FUN_005e6620) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005E6620;
    lab::CallMocks cm;
    cm.mock(0x005E85E0, (void*)&s6620_M1);                     // NAKED pass-through (callee-EAX: its EAX reaches 0x005E7880's entry EAX)
    cm.mock(0x005E7880, (void*)&s6620_M2);
    cm.sites({0x005E66B5, 0x005E66BD});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(10, (void*)&lab::MockU32<10>::fn);                         // vtable offset 0x28
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_arr1, sizeof g_arr1);
    sc.add(g_arr2, sizeof g_arr2);
    sc.add(reinterpret_cast<uint8_t*>(g_obj), sizeof g_obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_arr1, sizeof g_arr1);
        lab::fill(c.rng, g_arr2, sizeof g_arr2);
        lab::fill(c.rng, reinterpret_cast<uint8_t*>(g_obj), sizeof g_obj);
        for (int k = 0; k < 4; ++k) lab::putp(g_obj[k], 0, vt.slot);
        uint8_t* const arrs[2] = {g_arr1, g_arr2};
        const uint32_t baseOff[2] = {0x36, 0x2A}, cntOff[2] = {0x3E, 0x32};
        for (int a = 0; a < 2; ++a) {
            const uint32_t n = c.rng.below(4);
            lab::put32(g_self, baseOff[a], (uint32_t)(uintptr_t)arrs[a]);
            lab::put32(g_self, cntOff[a], n);
            for (uint32_t k = 0; k < 4; ++k) {
                lab::putp(arrs[a], 8 * k, g_obj[k]);
                arrs[a][8 * k + 4] = (c.rng.below(2) == 0) ? 4 : (uint8_t)c.rng.below(8);
            }
        }
        if (c.rng.below(4) == 0) g_self[0x9B] |= 0x80; else g_self[0x9B] &= 0x7F;
        const uint32_t a = (c.rng.below(4) == 0) ? c.rng.u32() : 0u;
        if (c.rng.below(3) == 0) lab::put32(g_self, 0x5A, a);                 // equal: 0x005E85E0 is skipped
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, a); }, [&] { return h2::impl::FUN_005e6620(g_self, nullptr, a); });
    }
}
