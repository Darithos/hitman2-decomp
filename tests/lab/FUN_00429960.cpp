// Differential test: FUN_00429960 (0x00429960, __thiscall(this, obj), RET 4; EDX random, unread) against the original.
// self: 0x60 bytes; [self+0x39] (unaligned) -> ptab (4 element pointers -> 4 element blocks of 0x70: dword +0x3C flag, +0x6C key);
// [self+0x1D] (unaligned) -> stab (8 slot pairs: head, flag); obj: 0x70 bytes, key [obj+0x6C] = 0..6 (slot pair key*4 .. key*4+8 inside stab).
// The head of the keyed slot is 0 (1 in 4) or a chain of 1..3 node blocks linked at +0xC (the last link 0).
// 0x00429AA0 (site 0x00429976; thiscall RET 8): __fastcall mock logging ECX and both arguments, returning (hi << 16) | lo with hi, lo in 0..2
// (n = hi + lo in 0..4, both halves counted; n = 0 in 1 case of 9; n is kept <= 4 because the loop indexes ptab).
// 0x00429A60 (site 0x004299A4; thiscall RET 8): __fastcall mock logging ECX and both arguments. 0x005C1C00 (site 0x004299D8; thiscall RET 4): __fastcall
// mock logging ECX (= this+4) and its argument (the node). EAX (the new [obj+0x3C]) compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00429960.cpp"

namespace {
uint32_t __fastcall t429960_Count(void* ecx, void*, uint32_t a, uint32_t b) {
    lab::rec(0x00429AA0u, ecx, a, b);
    const uint32_t hi = lab::ret32() % 3u, lo = lab::ret32() % 3u;
    return (hi << 16) | lo;
}
void __fastcall t429960_Each(void* ecx, void*, uint32_t a, uint32_t b) { lab::rec(0x00429A60u, ecx, a, b); }
void __fastcall t429960_Free(void* ecx, void*, uint32_t a) { lab::rec(0x005C1C00u, ecx, a); }
} // namespace

LAB_TEST(0x00429960, 153, FUN_00429960) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*);       // ECX = this, EDX random (unread); one stack dword
    const Fn original = (Fn)0x00429960;
    lab::CallMocks cm;
    cm.mock(0x00429AA0, (void*)&t429960_Count);
    cm.mock(0x00429A60, (void*)&t429960_Each);
    cm.mock(0x005C1C00, (void*)&t429960_Free);
    cm.sites({0x00429976, 0x004299A4, 0x004299D8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x60];
    alignas(16) static uint8_t obj[0x70];
    alignas(16) static uint8_t ptab[0x10];
    alignas(16) static uint8_t elems[4][0x70];
    alignas(16) static uint8_t stab[0x40];
    alignas(16) static uint8_t nodes[3][0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(ptab, sizeof ptab);
    sc.add(elems, sizeof elems);
    sc.add(stab, sizeof stab);
    sc.add(nodes, sizeof nodes);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, elems, sizeof elems);
        lab::fill(c.rng, stab, sizeof stab);
        lab::fill(c.rng, nodes, sizeof nodes);
        lab::putp(self, 0x39, ptab);
        lab::putp(self, 0x1D, stab);
        for (int k = 0; k < 4; ++k) lab::putp(ptab, k * 4, elems[k]);
        const uint32_t key = c.rng.below(7);
        lab::put32(obj, 0x6C, key);
        const uint32_t nn = (c.rng.below(4) == 0) ? 0u : 1u + c.rng.below(3);
        for (uint32_t k = 0; k < nn; ++k) lab::putp(nodes[k], 0xC, (k + 1 < nn) ? nodes[k + 1] : nullptr);
        lab::putp(stab, key * 4, nn ? nodes[0] : nullptr);
        void* const edxv = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, edxv, obj); }, [&] { return h2::impl::FUN_00429960(self, edxv, obj); });
    }
}
