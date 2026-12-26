// Differential test: FUN_0059b230 (0x0059B230) against the original code.
// this (+0x29 word plane stride, +0x47 level count n in -1..3, +0x59 record table of 4 x 12 bytes, +0x71 bit planes 0x100 bytes);
// filter and visitor objects null or not, each with a mock vtable slot 0: the filter (pops 4) logs (this, cell, both boxes' six dwords)
// and returns a random AL; the visitor (pops 7) logs (this, *v, idx, both boxes, a7-1, cell) and returns a full random EAX. The box and
// v pointers are frame / argument-slot addresses (different in the two runs): their CONTENTS are logged, not the pointers.
// stopAfterFirst nonzero a quarter of the time. Full EAX and all blocks compared.
#include "lab.h"
#include "../../src/engine/FUN_0059b230.cpp"

namespace {
uint32_t __fastcall FUN_0059b230_MFilter(void* self, void*, uint32_t th, uint32_t cell, uint32_t* mn, uint32_t* mx) {
    lab::rec(0x0F00u, self, th, cell);
    lab::rec(0x0F01u, nullptr, mn[0], mn[1], mn[2], mx[0], mx[1], mx[2]);
    return lab::ret32();
}
uint32_t __fastcall FUN_0059b230_MVisit(void* self, void*, uint32_t th, uint32_t* pv, uint32_t idx, uint32_t* mn, uint32_t* mx,
                                        uint32_t a7m1, uint32_t cell) {
    lab::rec(0x0F10u, self, th, *pv, idx, a7m1, cell);
    lab::rec(0x0F11u, nullptr, mn[0], mn[1], mn[2], mx[0], mx[1], mx[2]);
    *pv = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0059B230, 423, FUN_0059b230) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t, void*, uint32_t, const void*, uint32_t, uint32_t, uint32_t,
                                       uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0059B230;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t recs[4 * 12];
    alignas(16) uint8_t planes[0x100];
    alignas(16) uint8_t filt[0x10];
    alignas(16) uint8_t vis[0x10];
    alignas(16) uint8_t cell[4];
    lab::MockVT fvt;
    fvt.set(0, (void*)&FUN_0059b230_MFilter);
    lab::MockVT vvt;
    vvt.set(0, (void*)&FUN_0059b230_MVisit);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recs, sizeof recs);
    sc.add(planes, sizeof planes);
    sc.add(filt, sizeof filt);
    sc.add(vis, sizeof vis);
    sc.add(cell, sizeof cell);
    for (int i = 0; i < 1500; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recs, sizeof recs);
        lab::fill(c.rng, planes, sizeof planes);
        lab::fill(c.rng, filt, sizeof filt);
        lab::fill(c.rng, vis, sizeof vis);
        lab::fill(c.rng, cell, sizeof cell);
        const uint32_t sel = c.rng.u32();
        const uint16_t cv = static_cast<uint16_t>(sel & 3u);
        memcpy(cell, &cv, 2);
        for (int k = 0; k < 4; ++k) {
            const uint16_t w6 = static_cast<uint16_t>(c.rng.u32() & 3u);
            memcpy(recs + 12 * k + 6, &w6, 2);
        }
        const uint16_t w29 = static_cast<uint16_t>(c.rng.u32() & 3u);
        memcpy(self + 0x29, &w29, 2);
        lab::put32(self, 0x47, static_cast<uint32_t>(static_cast<int32_t>(c.rng.u32() % 5u) - 1));
        lab::putp(self, 0x59, recs);
        lab::putp(self, 0x71, planes + 0x40);
        lab::putp(filt, 0, fvt.slot);
        lab::putp(vis, 0, vvt.slot);
        void* f = (sel & 4) ? nullptr : (void*)filt;
        void* v = (sel & 8) ? nullptr : (void*)vis;
        const uint32_t stop = ((sel >> 4) & 3u) == 0 ? (c.rng.u32() | 1u) : (c.rng.u32() & 0xFFFFFF00u);
        uint32_t a[8];
        for (int k = 0; k < 8; ++k) a[k] = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self, f, a[0], a[1], v, stop, cell, a[2], a[3], a[4], a[5], a[6], a[7], a[0]); },
                  [&] { return h2::impl::FUN_0059b230(self, nullptr, f, a[0], a[1], v, stop, cell, a[2], a[3], a[4], a[5], a[6], a[7], a[0]); });
    }
}
