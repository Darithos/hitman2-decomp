// Differential test: FUN_005dcf10 (0x005DCF10, __thiscall, one stack argument, RET 4) against the original code: append a cell at [this] + 8*[this+8], bump the count FIRST, then read the cell's tag
// byte; tag 0 or 4 -> (tag 4: release the old object through its vf10) store a1->vf9() (the FULL EAX) as the payload and set the tag to 4; any other tag leaves the cell alone; EAX = the cell address.
// Both virtual calls (vf10 of the old object, vf9 of a1) take no argument and go to NAKED mocks that log ECX / EAX / EDX at entry and, like real callees, sometimes return without writing EAX,
// sometimes write only AL, sometimes all of EAX; the vf9 result is stored in the cell, so a missing or wrong EAX preload shows up in the post-state. `this` and the cells live in ONE arena; in
// some cases the cell overlaps this's header (the cell at this+4: its tag byte is the low byte of the new count; the cell at this+8: its payload is the count itself, used as the old object pointer).
#include "lab.h"
#include "../../src/engine/FUN_005dcf10.cpp"

namespace {
uint32_t __cdecl H(uint32_t slot, void* self, uint32_t eaxIn, uint32_t edxIn) {
    lab::rec(slot, self, eaxIn, edxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M9() { __asm { push edx
                                      push eax
                                      push ecx
                                      push 9
                                      call H
                                      add  esp, 16
                                      ret } }
__declspec(naked) void M10() { __asm { push edx
                                       push eax
                                       push ecx
                                       push 10
                                       call H
                                       add  esp, 16
                                       ret } }
}

LAB_TEST(0x005DCF10, 52, FUN_005dcf10) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005DCF10;
    lab::MockVT vt;
    vt.set(9, (void*)&M9);
    vt.set(10, (void*)&M10);
    alignas(16) uint8_t arena[0x100];
    alignas(16) uint8_t objs[4][0x10];                  // old objects (vf10) and the argument object (vf9)
    uint8_t* const self = arena + 0x40;
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    for (int k = 0; k < 4; ++k) sc.add(objs[k], sizeof objs[k]);
    const uint32_t A = (uint32_t)(uintptr_t)arena;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        for (int k = 0; k < 4; ++k) { lab::fill(c.rng, objs[k], sizeof objs[k]); lab::putp(objs[k], 0, vt.slot); }
        void* const a1 = objs[3];
        const uint32_t mode = c.rng.below(8);
        if (mode < 5) {                                  // ordinary: a cell in the cell area
            const uint32_t n = c.rng.below(8);
            const uint32_t cell = A + 0x80 + 8u * n;
            lab::put32(self, 0, cell - n * 8u);
            lab::put32(self, 8, n);
            const uint32_t r = c.rng.below(5);
            uint8_t tag = (r == 0) ? 0 : (r == 1 || r == 2) ? 4 : (uint8_t)(1 + c.rng.below(3));
            if (r == 4) tag = (uint8_t)c.rng.u32();
            arena[0x80 + 8 * n + 4] = tag;
            if (tag == 4) lab::putp(arena + 0x80 + 8 * n, 0, objs[c.rng.below(3)]);
        } else if (mode < 7) {                           // the cell at this+4: tag = low byte of the new count
            static const uint32_t ns[] = {0u, 3u, 255u, 0xFFFFFFFFu, 0x103u, 0x7u, 0x104u};
            const uint32_t n = ns[c.rng.below(sizeof ns / sizeof ns[0])];
            const uint32_t cell = (uint32_t)(uintptr_t)self + 4;
            lab::put32(self, 0, cell - n * 8u);
            lab::put32(self, 8, n);
            lab::putp(self, 4, objs[c.rng.below(3)]);   // the old object when the tag is 4
        } else {                                         // the cell at this+8: its payload is the count (n + 1 after the store), its tag byte is at this+0xC
            const uint32_t n = (uint32_t)(uintptr_t)objs[c.rng.below(3)] - 1u;   // count + 1 = a valid old-object pointer
            const uint32_t cell = (uint32_t)(uintptr_t)self + 8;
            lab::put32(self, 0, cell - n * 8u);
            lab::put32(self, 8, n);
            const uint32_t r = c.rng.below(3);
            self[0xC] = (r == 0) ? 0 : (r == 1) ? 4 : 2;
        }
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed, [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005dcf10(self, nullptr, a1); });
    }
}
