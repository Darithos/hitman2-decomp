// Differential test: FUN_0058a060 (0x0058A060, __thiscall(this, a1..a5), RET 0x14) against the original.
// this+0x14 -> sub1 (mock vtable). Slot 33 (+0x84, RET 8: frame evidence): logs ECX and the distance of its two pointers (must be 0xC), fills 0xC bytes at
// the second pointer (loc+0) and 0x24 bytes at the first (loc+0xC .. the end of the original's 0x30-byte frame area) with scripted bytes, and in 1 case
// of 4 swaps this+0x14 to sub2 (the re-read shows in slot 214's ECX). Slot 214 (+0x358, RET 0x1C: frame evidence): logs ECX, a1..a5, the pointer
// distance and a hash of the 0x30 bytes the pointers cover; returns a random dword whose low byte is 0 in 1 case of 2. a1 is 0 in 1 case of 4.
// Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_0058a060.cpp"

namespace {
uint8_t* t58a060_self = nullptr;
uint8_t* t58a060_sub2 = nullptr;
uint32_t __fastcall t58a060_V33(void* self, void* /*edx*/, uint8_t* pc, uint8_t* p0) {
    lab::rec(33, self, (uint32_t)(pc - p0));
    for (int k = 0; k < 0xC; ++k) p0[k] = (uint8_t)lab::ret32();
    for (int k = 0; k < 0x24; ++k) pc[k] = (uint8_t)lab::ret32();
    if (lab::ret32() % 4u == 0u) lab::putp(t58a060_self, 0x14, t58a060_sub2);
    return lab::ret32();
}
uint32_t __fastcall t58a060_V214(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint8_t* pc, uint8_t* p0, uint32_t a4, uint32_t a5) {
    uint32_t h = 0;
    for (int k = 0; k < 0x30; ++k) h = (h * 31u) ^ p0[k];
    lab::rec(214, self, a1, a2, a3, (uint32_t)(pc - p0), h, a4, a5);
    const uint32_t r = lab::ret32();
    return (lab::ret32() & 1u) ? (r & 0xFFFFFF00u) : r;
}
} // namespace

LAB_TEST(0x0058A060, 99, FUN_0058a060) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0058A060;
    alignas(16) static uint8_t self[0x40];
    alignas(16) static uint8_t sub1[0x20];
    alignas(16) static uint8_t sub2[0x20];
    t58a060_self = self;
    t58a060_sub2 = sub2;
    static lab::MockVT vt;
    vt.set(33, (void*)&t58a060_V33);
    vt.set(214, (void*)&t58a060_V214);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sub1, sizeof sub1);
    sc.add(sub2, sizeof sub2);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sub1, sizeof sub1);
        lab::fill(c.rng, sub2, sizeof sub2);
        lab::putp(self, 0x14, sub1);
        lab::putp(sub1, 0, vt.slot);
        lab::putp(sub2, 0, vt.slot);
        uint32_t a[5];
        for (int k = 0; k < 5; ++k) a[k] = c.rng.u32();
        if (c.rng.below(4) == 0) a[0] = 0;
        void* const edxv = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, edxv, a[0], a[1], a[2], a[3], a[4]); },
                  [&] { return h2::impl::FUN_0058a060(self, edxv, a[0], a[1], a[2], a[3], a[4]); });
    }
}
