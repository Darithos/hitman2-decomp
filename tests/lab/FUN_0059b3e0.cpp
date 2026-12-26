// Differential test: FUN_0059b3e0 (0x0059B3E0, 1272 bytes, timeslicing.h) against the original code. __thiscall with 13 stack arguments, RET 0x34; full EAX compared.
// this: +0x53 = a table of eight 22-byte node records (the 8 child words at +6..+0x15). cell: a test word (node index 0..7, 0 now and then).
// Callback objects (null or not), each with a mock vtable slot 0:
//   filter (pops 4): logs (this, cell value, the 3 + 3 box dwords) and returns a random EAX (only AL is tested);
//   node visitor (pops 5): NAKED pass-through mock: logs (its entry EAX = its vtable pointer, this, cell pointer and the cell word, both boxes, depth), may rewrite
//     the cell word (0 now and then: the re-read is driven), returns its entry EAX or a scripted value (zero a third of the time);
//   leaf visitor (pops 5): the same, its entry EAX is the address of the original's / our max box copy: it logs whether entry EAX == its 4th argument and, when it
//     passes the entry EAX through, the run's result is normalised by the lambda (a stack address differs between the two runs; the flag in the log is compared).
// Direct mocks (sites rewritten; our h2::callThis resolves to the same mocks): 0x0059B3E0 (8 recursive sites, thiscall RET 0x34: logs all 13 arguments with the
// child word behind its 6th argument (a frame address: contents only), writes a new child word, returns zero / a scripted EAX) and 0x0059B230 (site 0x0059B8C9,
// thiscall RET 0x34: logs all 13 arguments; the cell pointer is a test block, logged as is).
// Box arguments: full random dwords (sums wrap, negative halves) or small values. stop: low byte zero / non-zero with random upper bits. depth 0 a third of the time.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0059b3e0.cpp"

namespace {
uint32_t utc_b3e0_eaxIn = 0;
uint32_t utc_b3e0_lastMx = 0;

uint32_t __fastcall utc_b3e0_Filter(void* obj, void*, uint32_t th, uint32_t cell, const uint32_t* mn, const uint32_t* mx) {
    lab::rec(0x0F00u, obj, th, cell);
    lab::rec(0x0F01u, nullptr, mn[0], mn[1], mn[2], mx[0], mx[1], mx[2]);
    return lab::ret32();
}
uint32_t utc_b3e0_Visit(uint32_t tag, void* obj, uint32_t eaxIn, uint32_t eaxFlag, uint32_t th, uint16_t* cell, const uint32_t* mn, const uint32_t* mx,
                        uint32_t depth) {
    lab::rec(tag, obj, eaxFlag, th, (uint32_t)(uintptr_t)cell, (uint32_t)*cell, depth);
    lab::rec(tag + 1, nullptr, mn[0], mn[1], mn[2], mx[0], mx[1], mx[2]);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) *cell = (uint16_t)((r & 0x30) == 0 ? 0 : lab::ret32() % 8u);
    switch ((r >> 2) % 3u) {
        case 0: return eaxIn;
        case 1: return 0u;
        default: return lab::ret32();
    }
}
uint32_t __fastcall utc_b3e0_NodeH(void* obj, void*, uint32_t th, uint16_t* cell, const uint32_t* mn, const uint32_t* mx, uint32_t depth) {
    return utc_b3e0_Visit(0x0F10u, obj, utc_b3e0_eaxIn, utc_b3e0_eaxIn, th, cell, mn, mx, depth);
}
uint32_t __fastcall utc_b3e0_LeafH(void* obj, void*, uint32_t th, uint16_t* cell, const uint32_t* mn, const uint32_t* mx, uint32_t depth) {
    utc_b3e0_lastMx = (uint32_t)(uintptr_t)mx;
    return utc_b3e0_Visit(0x0F20u, obj, utc_b3e0_eaxIn, utc_b3e0_eaxIn == (uint32_t)(uintptr_t)mx ? 1u : 0u, th, cell, mn, mx, depth);
}
__declspec(naked) void utc_b3e0_Node() {
    __asm {
        mov  utc_b3e0_eaxIn, eax
        jmp  utc_b3e0_NodeH
    }
}
__declspec(naked) void utc_b3e0_Leaf() {
    __asm {
        mov  utc_b3e0_eaxIn, eax
        jmp  utc_b3e0_LeafH
    }
}
uint32_t __fastcall utc_b3e0_MSelf(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint16_t* a6, uint32_t a7, uint32_t a8,
                                   uint32_t a9, uint32_t a10, uint32_t a11, uint32_t a12, uint32_t a13) {
    lab::rec(0x0059B3E0, self, a1, a2, a3, a4, a5, (uint32_t)*a6, a7);
    lab::rec(0x0059B3E1, nullptr, a8, a9, a10, a11, a12, a13);
    const uint32_t r = lab::ret32();
    if ((r & 3) != 0) *a6 = (uint16_t)lab::ret32();
    return (r & 0x1C) == 0 ? lab::ret32() : ((r & 0x20) ? 0u : (r >> 8));
}
uint32_t __fastcall utc_b3e0_MB230(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8,
                                   uint32_t a9, uint32_t a10, uint32_t a11, uint32_t a12, uint32_t a13) {
    lab::rec(0x0059B230, self, a1, a2, a3, a4, a5, a6, a7);
    lab::rec(0x0059B231, nullptr, a8, a9, a10, a11, a12, a13);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0059B3E0, 1272, FUN_0059b3e0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*, void*, uint32_t, uint32_t, void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                                       uint32_t);
    const Fn original = (Fn)0x0059B3E0;
    lab::CallMocks cm;
    cm.mock(0x0059B3E0, (void*)&utc_b3e0_MSelf);
    cm.mock(0x0059B230, (void*)&utc_b3e0_MB230);
    cm.sites({0x0059B52D, 0x0059B59E, 0x0059B60D, 0x0059B67E, 0x0059B6ED, 0x0059B75E, 0x0059B7CD, 0x0059B83A, 0x0059B8C9});
    if (!cm.ok()) { c.fail("call mock setup failed"); return; }
    lab::MockVT fvt, nvt, lvt;
    fvt.set(0, (void*)&utc_b3e0_Filter);
    nvt.set(0, (void*)&utc_b3e0_Node);
    lvt.set(0, (void*)&utc_b3e0_Leaf);
    alignas(16) static uint8_t self[0x60], recs[8 * 0x16 + 2], cell[4], filt[0x10], nodeo[0x10], leafo[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recs, sizeof recs);
    sc.add(cell, sizeof cell);
    sc.add(filt, sizeof filt);
    sc.add(nodeo, sizeof nodeo);
    sc.add(leafo, sizeof leafo);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recs, sizeof recs);
        lab::fill(c.rng, cell, sizeof cell);
        lab::fill(c.rng, filt, sizeof filt);
        lab::fill(c.rng, nodeo, sizeof nodeo);
        lab::fill(c.rng, leafo, sizeof leafo);
        lab::putp(self, 0x53, recs);
        lab::putp(filt, 0, fvt.slot);
        lab::putp(nodeo, 0, nvt.slot);
        lab::putp(leafo, 0, lvt.slot);
        const uint16_t cv = (uint16_t)(c.rng.below(6) == 0 ? 0 : c.rng.below(8));
        memcpy(cell, &cv, 2);
        const uint32_t sel = c.rng.u32();
        void* f = (sel & 3) == 0 ? nullptr : (void*)filt;
        void* nd = (sel & 0xC) == 0 ? nullptr : (void*)nodeo;
        void* lf = (sel & 0x30) == 0 ? nullptr : (void*)leafo;
        const uint32_t stop = (sel & 0x40) ? (c.rng.u32() | 1u) : (c.rng.u32() & 0xFFFFFF00u);
        const uint32_t depth = (sel % 3u) == 0 ? 0u : ((sel & 0x80) ? c.rng.u32() | 1u : 1u + c.rng.below(5));
        uint32_t box[6];
        for (int k = 0; k < 6; ++k) box[k] = (sel & 0x100) ? c.rng.u32() : c.rng.below(0x400);
        const uint32_t a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(),
                  [&] {
                      utc_b3e0_lastMx = 0;
                      uint32_t r = original(self, f, nd, lf, a4, stop, cell, depth, box[0], box[1], box[2], box[3], box[4], box[5]);
                      if (utc_b3e0_lastMx != 0 && r == utc_b3e0_lastMx) r = 0x4D584D58u;      // the leaf visitor's pass-through of &mx (a stack address)
                      return r;
                  },
                  [&] {
                      utc_b3e0_lastMx = 0;
                      uint32_t r = h2::impl::FUN_0059b3e0(self, nullptr, f, nd, lf, a4, stop, cell, depth, box[0], box[1], box[2], box[3], box[4], box[5]);
                      if (utc_b3e0_lastMx != 0 && r == utc_b3e0_lastMx) r = 0x4D584D58u;
                      return r;
                  });
    }
}
