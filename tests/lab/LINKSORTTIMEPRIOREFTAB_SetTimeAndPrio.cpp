// Differential test: LINKSORTTIMEPRIOREFTAB_SetTimeAndPrio (0x005AFB10, __thiscall(rec, time, prio), RET 12) against the original code. `this` has a mock vtable with slot 32 (0x80: three
// arguments rec[0], time, prio; returns the destination slot pointer) and slot 8 (0x20: one argument rec; its EAX is the function's result). BOTH are NAKED pass-through mocks that log
// their entry EAX (the vtable pointer: the callee-EAX preload) and return it unchanged / AL-patched / random (slot 8) resp. unchanged or a valid destination (slot 32, it is used as a
// pointer by `rep movs`: the vtable sits in the middle of a padded arena so that the "EAX untouched" case writes harmlessly). The payload size is [this+0x18]*4-0x10 bytes (stride 4..9:
// 0..20 bytes), copied from rec to (slot-4); the destination block, the record, the object and the arena are all compared after each run.
#include "lab.h"
#include "../../src/engine/LINKSORTTIMEPRIOREFTAB_SetTimeAndPrio.cpp"

namespace {
struct Arena { uint8_t pad1[0x80]; lab::MockVT vt; uint8_t pad2[0x80]; };
alignas(16) Arena g_arena;
alignas(16) uint8_t g_dst[0x80];
uint32_t __cdecl MH32(uint32_t eaxIn, void* ecxIn, uint32_t a, uint32_t b, uint32_t cc) {
    lab::rec(32, ecxIn, a, b, cc, eaxIn);
    switch (lab::ret32() % 2) {
        case 0: return eaxIn;
        default: return (uint32_t)(uintptr_t)(g_dst + 8 + 4 * (lab::ret32() % 4));
    }
}
__declspec(naked) void MockV32() { __asm { push dword ptr [esp + 12]
                                           push dword ptr [esp + 12]
                                           push dword ptr [esp + 12]
                                           push ecx
                                           push eax
                                           call MH32
                                           add  esp, 20
                                           ret  12 } }
uint32_t __cdecl MH8(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(8, ecxIn, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void MockV8() { __asm { push dword ptr [esp + 4]
                                          push ecx
                                          push eax
                                          call MH8
                                          add  esp, 12
                                          ret  4 } }
}

LAB_TEST(0x005AFB10, 80, LINKSORTTIMEPRIOREFTAB_SetTimeAndPrio) {
    typedef uint32_t(__thiscall * Fn)(void*, const uint32_t*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005AFB10;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t recb[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recb, sizeof recb);
    sc.add(&g_arena, sizeof g_arena);
    sc.add(g_dst, sizeof g_dst);
    for (int i = 0; i < 4000; ++i) {
        new (&g_arena.vt) lab::MockVT();
        g_arena.vt.set(32, (void*)&MockV32);
        g_arena.vt.set(8, (void*)&MockV8);
        lab::fill(c.rng, g_arena.pad1, sizeof g_arena.pad1);
        lab::fill(c.rng, g_arena.pad2, sizeof g_arena.pad2);
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recb, sizeof recb);
        lab::fill(c.rng, g_dst, sizeof g_dst);
        lab::putp(self, 0, g_arena.vt.slot);
        lab::put32(self, 0x18, 4u + c.rng.below(6));                     // stride 4..9 -> 0..20 payload bytes
        const uint32_t t = c.rng.u32(), p = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, (const uint32_t*)recb, t, p); },
                  [&] { return h2::impl::LINKSORTTIMEPRIOREFTAB_SetTimeAndPrio(self, nullptr, (const uint32_t*)recb, t, p); });
    }
}
